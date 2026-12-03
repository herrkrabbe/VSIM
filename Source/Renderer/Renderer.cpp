//
// Created by marti on 18/09/2026.
//

#include <algorithm>
#include <glad/gl.h>

#include <Renderer/Renderer.h>

#include <filesystem>
#include <iostream>
#include <Core/Log.h>
#include <Asset/MeshData.h>
#include <Renderer/CameraView.h>
#include <Renderer/GLDebug.h>
#include <stb_image.h>
#include <Asset/PointCloudLoader.h>
#include <Level/Frustum.h>
#include <glm/ext/scalar_common.hpp>
#include <glm/gtc/constants.hpp>
#include <ECS/Components/Rendering/CMesh.h>
#include <ECS/Components/Tags/CDirtyTag.h>
#include <Tools/ComponentUtilities.h>
#include <Level/Octree.h>
#include <Asset/AssetManager.h>
#include <Asset/AssetHandle.h>
#include <Tools/ComponentUtilities.h>
#include <ECS/Components/Tags/CDirtyOctreeTransformTag.h>

#include <ECS/Components/Rendering/CLight.h>
#include <ECS/Components/Rendering/CLine.h>

#include <Debug/DebugDraw.h>

#include "Core/Engine.h"
#include "UI/EditorUI.h"


struct GPULight
{
    GPULight(const Spurv::Components::CLight* light, const Spurv::Components::CTransform* transform)
		: PositionAndRadius{glm::vec4(transform->mTranslate, light->mRadius)},
		ColourAndAmbient{ glm::vec4(light->mColour, light->mAmbientStrength) },
		Specular{ glm::vec4(light->mSpecularStrength, 0.0f, 0.0f, 0.0f) }
    {
    }

	glm::vec4 PositionAndRadius{glm::zero<glm::vec4>()};
	glm::vec4 ColourAndAmbient{glm::zero<glm::vec4>()};
	glm::vec4 Specular{glm::zero<glm::vec4>()};
};

struct GPULineVertex
{
    glm::vec3 Position;
    glm::vec3 Colour;
};



Spurv::Rendering::Renderer::Renderer()
{
}



int Spurv::Rendering::Renderer::Initialize()
{
    LOG(Startup, Spurv::LogLevel::Info, "Renderer starting up");

    glfwSetErrorCallback(OnGlfwError);

    if (not glfwInit())
    {
        LOG(GLFW, Spurv::LogLevel::Fatal, "Failed to initialize GLFW");
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_CONTEXT_DEBUG, GLFW_TRUE);


    glfwWindowHintString(GLFW_WAYLAND_APP_ID, "Spurv");
    mWindow.reset(glfwCreateWindow(800, 600, "Spurv", nullptr, nullptr));
    if (not mWindow)
    {
        glfwTerminate();
        return -1;
    }

    // Sets Spurv's icon
    GLFWimage icon;
    icon.pixels = stbi_load("Assets/Spurv V2.png", &icon.width, &icon.height, nullptr, 4);
    if (icon.pixels)
    {
        if (glfwGetPlatform() != GLFW_PLATFORM_WAYLAND)
            glfwSetWindowIcon(&GetWindow(), 1, &icon);
        stbi_image_free(icon.pixels);
    }
    else
    {
        LOG(Startup, Spurv::LogLevel::Error, "Failed to use Spurv icon");
    }


    glfwMakeContextCurrent(&GetWindow());
    glfwSwapInterval(mRendererSettings.bVSync);

    int version = gladLoadGL(glfwGetProcAddress);
    if (version == 0)
    {
        LOG(OpenGL, Spurv::LogLevel::Fatal, "Failed to load OpenGL");
        glfwTerminate();
        return -1;
    }

    LOG(Startup, Spurv::LogLevel::Info, "OpenGL {}.{}", GLAD_VERSION_MAJOR(version), GLAD_VERSION_MINOR(version));
    LOG(Startup, Spurv::LogLevel::Info, "{}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

    InstallGLDebugOutput();


    int fbWidth, fbHeight;
    glfwGetFramebufferSize(&GetWindow(), &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);
    glfwSetFramebufferSizeCallback(&GetWindow(), OnFramebufferResize);

    LOG(Startup, Spurv::LogLevel::Info, "Enabling OpenGL features");

    int errorCheck = 0;

    errorCheck += EnableGLFeatures();
    errorCheck += CreateBuffers();
    errorCheck += CreateFullscreenPass();


    LOG(Startup, Spurv::LogLevel::Info, "Renderer finished opening");

    if (errorCheck != 0)
        errorCheck = -1;
    return errorCheck;
}


int Spurv::Rendering::Renderer::EnableGLFeatures()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_MULTISAMPLE);
    glCullFace(GL_BACK);

    return 0;
}


int Spurv::Rendering::Renderer::CreateBuffers()
{
    glCreateBuffers(1, &mLightBuffer);
    CreateLineBuffer();
    glCreateBuffers(1, &mClusterBuffer);
    glNamedBufferStorage(mClusterBuffer, (mClusterSizeX * mClusterSizeY * mClusterSizeZ) * 2 * sizeof(glm::vec4), nullptr, 0);
    glCreateBuffers(1, &mClusterLightCountBuffer);
    glNamedBufferStorage(mClusterLightCountBuffer, (mClusterSizeX * mClusterSizeY * mClusterSizeZ) * sizeof(unsigned int), nullptr, 0);
    glCreateBuffers(1, &mClusterLightBuffer);
    glNamedBufferStorage(mClusterLightBuffer, (mClusterSizeX * mClusterSizeY * mClusterSizeZ) * mMaxLightsPerCluster * sizeof(unsigned int), nullptr, 0);

    return 0;
}

int Spurv::Rendering::Renderer::CreateLineBuffer()
{
    glGenVertexArrays(1, &mLineVertexArray);
    glGenBuffers(1, &mLineVertexBuffer);

    glBindVertexArray(mLineVertexArray);

    glBindBuffer(GL_ARRAY_BUFFER, mLineVertexBuffer);



    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GPULineVertex), nullptr);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GPULineVertex), reinterpret_cast<void*>(offsetof(GPULineVertex, Colour)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    return 0;
}


int Spurv::Rendering::Renderer::CreateFullscreenPass()
{
    glCreateVertexArrays(1, &mEmptyVertexArray);

    return 0;
}


Spurv::Rendering::Renderer::~Renderer()
{
    DeleteBuffers();
    DeleteSceneFramebuffer();
    DeleteFullscreenPass();
}

void Spurv::Rendering::Renderer::DeleteBuffers()
{
    if (mLightBuffer != 0)
        glDeleteBuffers(1, &mLightBuffer);
    if (mLineVertexBuffer != 0)
        glDeleteBuffers(1, &mLineVertexBuffer);
    if (mLineVertexArray != 0)
        glDeleteVertexArrays(1, &mLineVertexArray);
    if (mClusterBuffer != 0)
        glDeleteBuffers(1, &mClusterBuffer);
    if (mClusterLightCountBuffer != 0)
        glDeleteBuffers(1, &mClusterLightCountBuffer);
    if (mClusterLightBuffer != 0)
        glDeleteBuffers(1, &mClusterLightBuffer);
}

void Spurv::Rendering::Renderer::DeleteFullscreenPass()
{
    if (mEmptyVertexArray != 0)
        glDeleteVertexArrays(1, &mEmptyVertexArray);

}


void Spurv::Rendering::Renderer::CreateSceneFramebuffer(int width, int height)
{
    mSceneWidth = width;
    mSceneHeight = height;

    glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &mSceneColourTexture);
    glTextureStorage2DMultisample(mSceneColourTexture, mRendererSettings.mMSAASamples, GL_RGBA8, mSceneWidth, mSceneHeight, GL_TRUE);

    glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &mSceneDepthTexture);
    glTextureStorage2DMultisample(mSceneDepthTexture, mRendererSettings.mMSAASamples, GL_DEPTH_COMPONENT32F, mSceneWidth, mSceneHeight, GL_TRUE);


    glCreateFramebuffers(1, &mSceneFramebuffer);
    glNamedFramebufferTexture(mSceneFramebuffer, GL_COLOR_ATTACHMENT0, mSceneColourTexture, 0);
    glNamedFramebufferTexture(mSceneFramebuffer, GL_DEPTH_ATTACHMENT, mSceneDepthTexture, 0);


    if (glCheckNamedFramebufferStatus(mSceneFramebuffer, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        LOG(OpenGL, Spurv::LogLevel::Error, "Scene framebuffer is not complete");




    glCreateTextures(GL_TEXTURE_2D, 1, &mResolvedDepthTexture);
    glTextureStorage2D(mResolvedDepthTexture, 1, GL_DEPTH_COMPONENT32F, mSceneWidth, mSceneHeight);

    glCreateFramebuffers(1, &mResolvedFramebuffer);
    glNamedFramebufferTexture(mResolvedFramebuffer, GL_DEPTH_ATTACHMENT, mResolvedDepthTexture, 0);
    glNamedFramebufferDrawBuffer(mResolvedFramebuffer, GL_NONE);
    glNamedFramebufferReadBuffer(mResolvedFramebuffer, GL_NONE);

    if (glCheckNamedFramebufferStatus(mResolvedFramebuffer, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        LOG(OpenGL, Spurv::LogLevel::Error, "Resolved scene framebuffer is not complete");


    glCreateTextures(GL_TEXTURE_2D, 1, &mViewportTexture);
    glTextureStorage2D(mViewportTexture, 1, GL_RGBA8, mSceneWidth, mSceneHeight);

    glCreateFramebuffers(1, &mViewportFramebuffer);
    glNamedFramebufferTexture(mViewportFramebuffer, GL_COLOR_ATTACHMENT0, mViewportTexture, 0);

    if (glCheckNamedFramebufferStatus(mViewportFramebuffer, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        LOG(OpenGL, Spurv::LogLevel::Error, "Viewport framebuffer is not complete");


}



void Spurv::Rendering::Renderer::DeleteSceneFramebuffer()
{
    if (mSceneFramebuffer != 0)
        glDeleteFramebuffers(1, &mSceneFramebuffer);

    if (mSceneColourTexture != 0)
        glDeleteTextures(1, &mSceneColourTexture);
    if (mSceneDepthTexture != 0)
        glDeleteTextures(1, &mSceneDepthTexture);

    if (mResolvedFramebuffer != 0)
        glDeleteFramebuffers(1, &mResolvedFramebuffer);

    if (mResolvedDepthTexture != 0)
        glDeleteTextures(1, &mResolvedDepthTexture);

    if (mViewportFramebuffer != 0)
        glDeleteFramebuffers(1, &mViewportFramebuffer);
    if (mViewportTexture != 0)
        glDeleteTextures(1, &mViewportTexture);
}



void Spurv::Rendering::Renderer::Render(const Internal::CameraView& cameraView, entt::registry& registry, const AssetManager& assetManager)
{
    if (mViewportHeight <= 0 or mViewportWidth <= 0)
        return;

    if (mViewportHeight != mSceneHeight or mViewportWidth != mSceneWidth)
    {
        DeleteSceneFramebuffer();
        CreateSceneFramebuffer(mViewportWidth, mViewportHeight);
    }
    glViewport(0, 0, mViewportWidth, mViewportHeight);

    glBindFramebuffer(GL_FRAMEBUFFER, mSceneFramebuffer);

    glClearColor(0.03f, 0.03f, 0.065, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    const float aspect = static_cast<float>(mViewportWidth) / static_cast<float>(mViewportHeight);




    std::vector<Rendering::Internal::DrawBatch> drawBatches = PrepareScene(cameraView, aspect, registry, assetManager);

    DrawDepthPrePass(drawBatches, assetManager);
    glBlitNamedFramebuffer(mSceneFramebuffer,
    mResolvedFramebuffer,
    0, 0, mViewportWidth, mViewportHeight,
    0, 0, mViewportWidth, mViewportHeight,
    GL_DEPTH_BUFFER_BIT, GL_NEAREST);

    assetManager.GetShader(assetManager.GetShaderIndex("ClusterBuild"))->use();
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, mClusterBuffer);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 4, mClusterLightCountBuffer);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 5, mClusterLightBuffer);
    glDispatchCompute(1, 1, 24);
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);



    DrawColourPass(drawBatches, assetManager);
    DrawLines(registry, assetManager);



    glBlitNamedFramebuffer(mSceneFramebuffer,
        mViewportFramebuffer,
        0, 0,mViewportWidth, mViewportHeight,
        0, 0,mViewportWidth, mViewportHeight,
        GL_COLOR_BUFFER_BIT, GL_NEAREST);


    glBindFramebuffer(GL_FRAMEBUFFER, mViewportFramebuffer);

    if (mRendererSettings.eDisplayMode == DisplayMode::DepthBuffer)
    {
        glDisable(GL_DEPTH_TEST);
        assetManager.GetShader(assetManager.GetShaderIndex("DepthView"))->use();

        glBindTextureUnit(0, mResolvedDepthTexture);
        glBindVertexArray(mEmptyVertexArray);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glEnable(GL_DEPTH_TEST);
    }
    if (mRendererSettings.eDisplayMode == DisplayMode::ClusterSlices)
    {
        glDisable(GL_DEPTH_TEST);
        assetManager.GetShader(assetManager.GetShaderIndex("ClusterSlices"))->use();

        glBindTextureUnit(0, mResolvedDepthTexture);
        glBindVertexArray(mEmptyVertexArray);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glEnable(GL_DEPTH_TEST);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glClear(GL_COLOR_BUFFER_BIT);
}



void Spurv::Rendering::Renderer::Present()
{
    glfwSwapBuffers(&GetWindow());
    glfwPollEvents();
}




std::vector<Spurv::Rendering::Internal::DrawBatch> Spurv::Rendering::Renderer::PrepareScene(const Spurv::Rendering::Internal::CameraView& cameraView, float aspect,
    entt::registry &registry, const AssetManager &assetManager)
{
    const glm::mat4 projectionMatrix = Rendering::Internal::GetProjectionMatrix(cameraView, aspect);
    const glm::mat4 viewMatrix = cameraView.View;
    const glm::vec3 cameraPos = cameraView.Position;
    const Spurv::Internal::Frustum frustum(projectionMatrix * viewMatrix);
    mDrawnEntities = 0;



	std::vector<GPULight> gpuLights{};
    auto lightEntitiesView = registry.group<Components::CLight const>(entt::get<Components::CTransform const>);
	gpuLights.reserve(lightEntitiesView.size());
    for (auto entity : lightEntitiesView)
    {
        gpuLights.emplace_back(&lightEntitiesView.get<Components::CLight const>(entity), &lightEntitiesView.get<Components::CTransform const>(entity));
    }

    glNamedBufferData(mLightBuffer, gpuLights.size() * sizeof(GPULight), gpuLights.data(), GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, mLightBuffer);


    for (const Rendering::Internal::Shader& shader : assetManager.GetShaders())
    {
        shader.setMat4(1, projectionMatrix);
        shader.setMat4(2, viewMatrix);
        shader.setVec3(4, cameraPos.x, cameraPos.y, cameraPos.z);

        for (size_t i = 0; i < static_cast<size_t>(Internal::TextureType::Count);++i)
        {
            shader.setSampler2D(Internal::GetTextureTypeSamplerLocation(static_cast<Internal::TextureType>(i)), static_cast<int>(i));
        }
    }

    /*
 * Sorting all the actors so all with the same mesh are next to each other
 * Without this, we cant do instancing. Well, we can, but we would need sorting other places
 */
    std::vector<Rendering::Internal::DrawBatch> batches;

    Octree& octree = registry.ctx().get<Octree>();
    std::vector<entt::entity> visibleEntities;
    octree.QueryFrustum(frustum, visibleEntities);

    for (auto &&visibleEntity : visibleEntities)
    {
        if (not registry.valid(visibleEntity))
            continue;

        auto& mesh = registry.get<Components::CMesh>(visibleEntity);

        const MeshFilepathHandle meshFilepathHandle = mesh.mMeshFilepathHandle;
        const MaterialFilepathHandle materialFilepathHandle = mesh.mMaterialFilepathHandle;

        const glm::mat4 entityModelMatrix = Tools::GetWorldMatrix(registry, visibleEntity);

        mDrawnEntities++;


        Internal::DrawBatch* batch = nullptr;
        for (Internal::DrawBatch& candidate : batches)
        {
            if (candidate.DrawBatchMeshFilepathHandle == meshFilepathHandle and candidate.DrawBatchMaterialFilepathHandle == materialFilepathHandle)
            {
                batch = &candidate;
                break;
            }
        }

        if (batch == nullptr)
        {
            batches.push_back({meshFilepathHandle, materialFilepathHandle, {}});
            batch = &batches.back();
        }

        batch -> Transforms.push_back(entityModelMatrix);
    }

    return batches;
}




void Spurv::Rendering::Renderer::DrawDepthPrePass(std::vector<Internal::DrawBatch> &drawBatches, const AssetManager &assetManager)
{
    for (const Internal::PointCloud& pointcloud : mPointClouds)
    {
        if (not pointcloud.isValid())
            continue;

        const int pointCloudCount = pointcloud.GetPointCount();
        if (pointCloudCount <= 0)
            continue;

        const int shaderIndex = pointcloud.GetShaderIndex();
        if (shaderIndex < 0 )
            continue;

        assetManager.GetShader(shaderIndex)->use();

        pointcloud.bind();
        pointcloud.draw();
    }




    assetManager.GetShader(assetManager.GetShaderIndex("Depth"))->use();
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    for (const Internal::DrawBatch& batch : drawBatches)
    {
        const Internal::Material* material = assetManager.GetMaterial(batch.DrawBatchMaterialFilepathHandle);
        const int shaderIndex = material->GetShaderIndex();

        if (shaderIndex < 0)
            continue;

        const Internal::Mesh* mesh = assetManager.GetMesh(batch.DrawBatchMeshFilepathHandle);
        mesh->bind();
        mesh->uploadInstances(batch.Transforms);
        mesh->drawInstanced(static_cast<int>(batch.Transforms.size()));
    }
}




void Spurv::Rendering::Renderer::DrawColourPass(std::vector<Spurv::Rendering::Internal::DrawBatch> &drawBatches, const AssetManager &assetManager)
{
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_EQUAL);

    if (mRendererSettings.eDisplayMode == DisplayMode::FinalResult)
    {
        // Drawing in batches. The actual instancing
        for (const Internal::DrawBatch& batch : drawBatches)
        {

            const Internal::Material* material = assetManager.GetMaterial(batch.DrawBatchMaterialFilepathHandle);
            const int shaderIndex = material->GetShaderIndex();

            if (shaderIndex < 0)
                continue;

            const Internal::Shader* shader = assetManager.GetShader(shaderIndex);
            shader->use();

            const glm::vec3 colour = material->GetColour();
            shader->setVec3(3, colour.x, colour.y, colour.z);

            for (size_t i = 0; i < static_cast<size_t>(Internal::TextureType::Count); ++i)
            {
                const Internal::TextureType textureType = static_cast<Internal::TextureType>(i);
                const TextureFilepathHandle textureFilepathHandle = material->GetTexture(textureType);
                const Internal::Texture* textureReference = assetManager.GetTexture(textureFilepathHandle, textureType);
                if (textureReference and textureReference->isValid())
                    textureReference->bind(static_cast<unsigned int>(i));
            }

            const Internal::Mesh* mesh = assetManager.GetMesh(batch.DrawBatchMeshFilepathHandle);
            mesh->bind();
            mesh->uploadInstances(batch.Transforms);
            mesh->drawInstanced(static_cast<int>(batch.Transforms.size()));
        }
    }
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
}



void Spurv::Rendering::Renderer::DrawLines(entt::registry& registry, const AssetManager& assetManager)
{
    std::vector<GPULineVertex> lines;
    auto lineView = registry.view<Components::CTransform const, Components::CLine const>();
    for (auto &&[entity, transform, line] : lineView.each())
    {
        glm::mat4 entityWorldMatrix = Tools::GetWorldMatrix(registry, entity);

        for (auto& lineVertexPoint : line.mPoints)
        {
            glm::vec3 worldPosition = glm::vec3(entityWorldMatrix * glm::vec4(lineVertexPoint, 1.0f));
            lines.emplace_back(worldPosition, line.mColor);
        }
    }


    auto debugLines = registry.ctx().find<std::vector<Debug::Internal::DebugLine>>();
    if (debugLines)
    {
        double currentTime = glfwGetTime();
        std::vector<Debug::Internal::DebugLine> aliveDebugLines;
        for (Debug::Internal::DebugLine& debugLine : *debugLines)
        {
            lines.emplace_back(debugLine.From, debugLine.Color);
            lines.emplace_back(debugLine.To, debugLine.Color);
            if (debugLine.ExpireTime >= currentTime)
            {
                aliveDebugLines.emplace_back(debugLine);
            }

        }
        
        *debugLines = aliveDebugLines;
    }



    if (lines.empty())
        return;


    const int shaderIndex = assetManager.GetShaderIndex("Lines");
    if (shaderIndex < 0)
        return;
    assetManager.GetShader(shaderIndex)->use();

    glBindBuffer(GL_ARRAY_BUFFER, mLineVertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, lines.size() * sizeof(GPULineVertex), lines.data(), GL_DYNAMIC_DRAW);

    glBindVertexArray(mLineVertexArray);
    glDrawArrays(GL_LINES, 0, static_cast<int>(lines.size()));

    glBindVertexArray(0);
}



void Spurv::Rendering::Renderer::BuildOctree(entt::registry& registry)
{
    registry.ctx().emplace<Spurv::Octree>(glm::vec3(0.0f), 128.f, 4);
}

void Spurv::Rendering::Renderer::UpdateOctree(entt::registry &registry, const AssetManager &assetManager)
{
    Octree& octree = registry.ctx().get<Octree>();
    auto octreeUpdateView = registry.view<Components::CDirtyOctreeTransformTag const, Components::CTransform const, Components::CMesh const>();
    for (auto &&[entity, transform, mesh] : octreeUpdateView.each())
    {
        octree.RemoveEntity(entity);

        const MeshFilepathHandle meshFilepathHandle = mesh.mMeshFilepathHandle;

        const Internal::Mesh* meshReference = assetManager.GetMesh(meshFilepathHandle);
        if (not meshReference or not meshReference->isValid())
            continue;


        const glm::mat4 entityModelMatrix = Tools::GetWorldMatrix(registry, entity);

        const float maxScale = glm::max(    glm::length(glm::vec3(entityModelMatrix[0])),
                                            glm::length(glm::vec3(entityModelMatrix[1])),
                                            glm::length(glm::vec3(entityModelMatrix[2])));

        const float worldSpaceActorSphereRadius = meshReference->GetBoundingSphereRadius() * maxScale ;

        const glm::vec3 worldSpaceActorSphereCenter = glm::vec3(entityModelMatrix * glm::vec4(meshReference->GetBoundingSphereCenter(), 1));

        octree.Insert(entity, worldSpaceActorSphereCenter, worldSpaceActorSphereRadius);
    }
	registry.clear<Components::CDirtyOctreeTransformTag>();
}


int Spurv::Rendering::Renderer::CreatePointCloud(std::vector<glm::vec3> &points, int shaderIndex)
{
    mPointClouds.emplace_back(points, shaderIndex);
    return static_cast<int>(mPointClouds.size()) - 1;
}



const Spurv::Rendering::Internal::PointCloud * Spurv::Rendering::Renderer::GetPointCloud(int index)
{
    if (index < 0 or index >= static_cast<int>(mPointClouds.size()))
        return nullptr;

    return &mPointClouds[index];
}


void Spurv::Rendering::Renderer::SetViewportSize(int viewportWidthToSet, int viewportHeightToSet)
{
    mViewportWidth = viewportWidthToSet;
    mViewportHeight = viewportHeightToSet;
}

void Spurv::Rendering::Renderer::SetRendererSettings(const RendererSettings &settings)
{
    mRendererSettings = settings;
}

Spurv::Rendering::RendererSettings &Spurv::Rendering::Renderer::GetRendererSettings()
{
    return mRendererSettings;
}


void Spurv::Rendering::Renderer::OnFramebufferResize(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void Spurv::Rendering::Renderer::OnGlfwError(int code, const char* description)
{
    std::cerr << "GLFW error " << code << ": " << description << "\n";
}