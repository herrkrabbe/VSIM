//
// Created by marti on 18/09/2026.
//

#ifndef SPURV_RENDERER_H
#define SPURV_RENDERER_H


#include <memory>
#include <optional>
#include <vector>
#include <Renderer/Material.h>
#include <Renderer/Mesh.h>
#include <Renderer/PointCloud.h>
#include <Renderer/Shader.h>
#include <Renderer/Texture.h>
#include <GLFW/glfw3.h>
#include <Level/Level.h>
#include <entt/entt.hpp>
#include <Asset/AssetHandle.h>

#include "UI/EditorUI.h"


namespace Spurv::Rendering::Internal
{

struct DrawBatch
{
    Spurv::MeshFilepathHandle DrawBatchMeshFilepathHandle = {};
    Spurv::MaterialFilepathHandle DrawBatchMaterialFilepathHandle = {};
    std::vector<glm::mat4> Transforms;
};

}

namespace Spurv::Rendering::Internal
{
struct CameraView;
struct MeshData;
}

namespace Spurv
{
class AssetManager;
    
}

namespace Spurv::Rendering
{



struct DestroyglfwWin
{
    void operator()(GLFWwindow* ptr)
    {
        glfwDestroyWindow(ptr);
    }

};

enum class DisplayMode
{
      FinalResult
    , DepthBuffer
    , ClusterSlices
    , Count
};
inline const char* GetDisplayModeName(DisplayMode displayMode)
{
    switch (displayMode)
    {
        case DisplayMode::FinalResult:
            return "FinalResult";
        case DisplayMode::DepthBuffer:
            return "DepthBuffer";
        case DisplayMode::ClusterSlices:
            return "ClusterSlices";
        case DisplayMode::Count:
            break;
    }
    return "Unknown";
}


struct RendererSettings
{
    DisplayMode eDisplayMode = DisplayMode::FinalResult;

    // From 1 - 16
    int mMSAASamples = 8;

    bool bVSync = false;
};



class Renderer
{
private:
    std::unique_ptr<GLFWwindow, DestroyglfwWin> mWindow;

    unsigned int mLightBuffer = 0;
    unsigned int mLineVertexArray = 0;
    unsigned int mLineVertexBuffer = 0;
    unsigned int mEmptyVertexArray = 0;

    unsigned int mSceneFramebuffer = 0;
    unsigned int mSceneColourTexture = 0;
    unsigned int mSceneDepthTexture = 0;
    int mSceneWidth = 0;
    int mSceneHeight = 0;

    unsigned int mResolvedFramebuffer = 0;
    unsigned int mResolvedDepthTexture = 0;

    unsigned int mViewportFramebuffer = 0;
    unsigned int mViewportTexture = 0;
    int mViewportWidth = 0;
    int mViewportHeight = 0;

    static constexpr int mMaxLightsPerCluster = 1100;
    static constexpr int mClusterSizeX = 16;
    static constexpr int mClusterSizeY = 9;
    static constexpr int mClusterSizeZ = 24;
    unsigned int mClusterBuffer = 0;
    unsigned int mClusterLightCountBuffer = 0;
    unsigned int mClusterLightBuffer = 0;


    int mDrawnEntities = 0;


    // VisSim comp 1 stuff. Might be used for particles later
    std::vector<Rendering::Internal::PointCloud> mPointClouds;

    RendererSettings mRendererSettings;


public:
    Renderer();
    int Initialize();
    int EnableGLFeatures();
    int CreateBuffers();
    int CreateLineBuffer();
    int CreateFullscreenPass();

    ~Renderer();
    void DeleteBuffers();
    void DeleteFullscreenPass();

    void CreateSceneFramebuffer(int width, int height);
    void DeleteSceneFramebuffer();


    void Render(const Internal::CameraView& cameraView, entt::registry& registry, const AssetManager& assetManager);
    void Present();
    std::vector<Internal::DrawBatch> PrepareScene(const Internal::CameraView& cameraView, float aspect, entt::registry& registry, const AssetManager& assetManager);
    void DrawDepthPrePass(std::vector<Rendering::Internal::DrawBatch>& drawBatches, const AssetManager& assetManager);
    void DrawColourPass(std::vector<Rendering::Internal::DrawBatch>& drawBatches, const AssetManager& assetManager);
	void DrawLines(entt::registry& registry, const AssetManager& assetManager);


    void BuildOctree(entt::registry& registry);
    void UpdateOctree(entt::registry& registry, const AssetManager& assetManager);



    int CreatePointCloud(std::vector<glm::vec3>& points, int shaderIndex);
    const Rendering::Internal::PointCloud* GetPointCloud(int index);


    int GetDrawnEntities() const { return mDrawnEntities; }

    inline GLFWwindow & GetWindow() {return *mWindow;};

    unsigned int GetViewportTexture() const { return mViewportTexture; };
    void SetViewportSize(int viewportWidthToSet, int viewportHeightToSet);

    void SetRendererSettings(const RendererSettings& settings);

    RendererSettings &GetRendererSettings();


private:

    static void OnFramebufferResize(GLFWwindow* window, int width, int height);
    static void OnGlfwError(int code, const char* description);
};

}


#endif //SPURV_RENDERER_H
