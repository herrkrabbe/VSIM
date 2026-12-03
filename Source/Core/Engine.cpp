#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <Core/Engine.h>
#include <ECS/ECS.h>
#include <ECS/System.h>
#include <Core/Profiler.h>
#include <Renderer/Renderer.h>
#include <ECS/EngineSystems/SystemVelocity.h>
#include <ECS/EngineSystems/SystemScripts.h>
#include <ECS/EngineSystems/SystemCheckForCollision.h>
#include <ECS/EngineSystems/SystemRollingBall.h>
#include <Core/Log.h>
#include <Renderer/CameraView.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <Level/Octree.h>
#include <Level/LevelManager.h>
#include <misc/cpp/imgui_stdlib.h>
#include <Asset/AssetManager.h>
#include <UI/EditorUI.h>
#include <ECS/Components/Tags/CDirtyOctreeTransformTag.h>
#include <ECS/EngineSystems/SystemNaiveBroadPhase.h>
#include <ECS/EngineSystems/SystemPhysicsBallCollideWithStatic.h>
#include <ECS/EngineSystems/SystemCleanupCollisions.h>
#include <ECS/EngineSystems/SystemRollingBallNew.h>
#include <Debug/DebugDraw.h>
#include <ECS/Serialization/CMeshSerializer.h>
#include <Tools/ComponentUtilities.h>

namespace
{
void MarkDirty(entt::registry& registry, entt::entity entity)
{
	using namespace Spurv::Components;
    std::vector<entt::entity> entityAndItsChildren = Spurv::Tools::GetSelfAndChildrenTree(registry, entity);
    for (auto& currentEntity : entityAndItsChildren)
    {
        registry.emplace_or_replace<CDirtyTag>(currentEntity);
		registry.emplace_or_replace<CDirtyOctreeTransformTag>(currentEntity);
    }
}
}


Spurv::Engine::Engine()
:
    mECS{std::make_unique<Spurv::ECS>()},
    mRenderer{std::make_unique<Spurv::Rendering::Renderer>()},
    mAssetManager{std::make_unique<Spurv::AssetManager>()},
    mLevelManager{std::make_unique<Spurv::LevelManager>()},
    mEditorUI(std::make_unique<Spurv::EditorUI>()),
    mInputManager(std::make_unique<Spurv::Input::InputManager>())
{
    SetupECSConnections();
    mECS->AddSystemPhysics(std::make_unique<SystemVelocity>());

    auto scripts = std::make_unique<SystemScripts>(mECS->registry);
    mSystemScripts = scripts.get();
    mECS->AddSystemPhysics(std::move(scripts));

	mECS->AddSystemCollisionDetection(std::make_unique<SystemNaiveBroadPhase>()); // has CheckForCollision system as a child system executed at the end of broad phase
    //mECS->AddSystemCollisionDetection(std::make_unique<SystemCheckForCollision>());
	mECS->AddSystemCollisionHandling(std::make_unique<SystemPhysicsBallCollideWithStatic>());

    //mECS->AddSystemPostPhysics(std::make_unique<SystemRollingBall>());
	mECS->AddSystemPostPhysics(std::make_unique<SystemRollingBallNew>());

	mECS->AddSystemCleanup(std::make_unique< SystemCleanupCollisions>());
}

Spurv::Engine::~Engine()
{
    DeleteECSConnections();
}



int Spurv::Engine::Initialize()
{
    LOG(Engine, Spurv::LogLevel::Info, "Engine starting up");


    if (GetRenderer().Initialize() != 0)
        return -1;

    if (GetAssetManager().Initialize() != 0)
        return -1;
    std::unique_ptr<AbstractComponentSerializer> meshSerializer = std::make_unique<CMeshSerializer>(GetAssetManager());
    GetECS().RegisterSerialization(meshSerializer);

	SetupECSConnections();

    GetInputManager().Initialize(&GetRenderer().GetWindow());
    mEditorCamera.BindInput(GetInputManager());

    GetEditorUI().InitializeUI(*this);
    GetEditorUI().InitializeAssetsForUI(GetAssetManager());

    mProfiler.mGpuTimer.Init();

    LOG(Engine, Spurv::LogLevel::Info, "Engine finished starting up");

    GetLevelManager().NewLevel();
    GetLevelManager().CreateTestLevel(GetECS().registry, GetAssetManager(), GetRenderer());
    GetLevelManager().ScanLevels("Assets/Levels");


    return 0;
}



void Spurv::Engine::Run(ERunningMode runningMode = ERunningMode::Running, EPlayMode playMode = EPlayMode::Play)
{
    eRunningMode = runningMode;
    ePlayMode = playMode;

    mRenderer->BuildOctree(GetECS().registry);
    LOG(Entities, LogLevel::Verbose, "{} entities are Dirty on creation", GetECS().registry.view<Components::CDirtyTag>().size());

    LOG(Engine, Spurv::LogLevel::Info, "Engine starting to run");

    auto dt = mDeltaTimer.Tick().count();
    mDeltaTimer.Reset();
    while (eRunningMode != ERunningMode::Quit and not glfwWindowShouldClose(&GetRenderer().GetWindow()))
    {
        mProfiler.mProfilerTimer.Reset();

        mLevelManager -> ApplyPendingLevel(GetRenderer(), GetECS());


        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();


        dt = mDeltaTimer.Tick().count();

        if(dt>0.05)
        {
            dt = 0.05;
        }

        mInputManager->ProcessInput(dt);

        switch (eRunningMode)
        {
        case ERunningMode::Running:
            mECS->UpdatePhysics(dt);
            mECS->UpdatePostPhysics(dt);
			mRenderer->UpdateOctree(GetECS().registry, GetAssetManager());
            mECS->UpdateCollisionDetection(dt);
            mECS->UpdateCollisionHandling(dt);
            break;
        default:
            break;
        }

		mECS->UpdateCleanup();
		mECS->UpdateDestroyEntities();

		mECS->UpdateDirtyTransform();
        mRenderer -> UpdateOctree(GetECS().registry, GetAssetManager());


		mECS->UpdatePreRender(dt);
        if (GetEditorUI().eViewMode == EViewMode::Engine and GetEditorUI().bShowColliders)
            Debug::DrawColliders(GetECS().registry);

        UpdateActivatedCameraView();

        mProfiler.mGpuTimer.Begin();
        mRenderer -> Render(GetActiveCameraView(), GetECS().registry, GetAssetManager());
        mProfiler.mGpuTimer.End();
        mProfiler.mCpuMilliseconds = mProfiler.mProfilerTimer.Tick().count();

        // Render UI in here
        GetEditorUI().Draw(*this, mRenderer->GetRendererSettings());
        mProfiler.mUiRenderingMilliseconds = mProfiler.mProfilerTimer.Tick().count();

        mRenderer -> Present();
        mProfiler.mSwapBufferMilliseconds = mProfiler.mProfilerTimer.Tick().count();

        mProfiler.UpdateProfiler(dt);
        
        //Draw Call here
    }

    SaveStuffOnClose();

    mProfiler.CloseProfiler();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

Spurv::ECS & Spurv::Engine::GetECS()
{
    return *mECS;
}


bool Spurv::Engine::SaveStuffOnClose()
{
    AskAboutUnsavedSettings();

    int didAllSavesCompleteCorrect = 0;
    didAllSavesCompleteCorrect += GetEditorUI().SaveStuffOnClose();

    if (didAllSavesCompleteCorrect == 0)
        return false;
    return true;
}

void Spurv::Engine::AskAboutUnsavedSettings()
{
    if (not GetEditorUI().HasUnsavedSettings())
        return;

    GLFWwindow* window = &GetRenderer().GetWindow();
    glfwSetWindowShouldClose(window, GLFW_FALSE);

    bool bAnswered = false;
    while (not bAnswered and not glfwWindowShouldClose(window))
    {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        bAnswered = GetEditorUI().DrawCloseQuestion();

        glClear(GL_COLOR_BUFFER_BIT);
        GetEditorUI().EndUIFrame();
        mRenderer->Present();
    }

    if (not bAnswered)
        GetEditorUI().RevertSettings();
}



void Spurv::Engine::UpdateActivatedCameraView()
{
    mActiveCameraView = mEditorCamera.GetCameraView();

    if (GetEditorUI().eViewMode == EViewMode::GameCamera)
    {
        auto activatedCamerasView = GetECS().registry.view<Components::CTransform const, Components::CActivatedCamera const>();
        for (auto &&[entity, transform, activatedCamera] : activatedCamerasView.each())
        {
            mActiveCameraView = Rendering::Internal::GetCameraView(Tools::GetWorldMatrix(GetECS().registry, entity), activatedCamera);
            return;
        }
    }
}



void Spurv::Engine::SetupECSConnections()
{
	
	mECS->registry.on_construct<Components::CTransform>().connect<&MarkDirty>();
	mECS->registry.on_update<Components::CTransform>().connect<&MarkDirty>();
	mECS->registry.on_construct<Components::CMesh>().connect<&MarkDirty>();
	mECS->registry.on_update<Components::CMesh>().connect<&MarkDirty>();
	mECS->registry.on_construct<Components::CChild>().connect<&MarkDirty>();
	mECS->registry.on_update<Components::CChild>().connect<&MarkDirty>();
	mECS->registry.on_construct<Components::CColliderType>().connect<&Components::CColliderType::OnConstruct>();
	mECS->registry.on_update<Components::CColliderType>().connect<&Components::CColliderType::OnUpdate>();
	mECS->registry.on_destroy<Components::CColliderType>().connect<&Components::CColliderType::OnDestroy>();
}
void Spurv::Engine::DeleteECSConnections()
{
	mECS->registry.on_construct<Components::CTransform>().disconnect<&MarkDirty>();
	mECS->registry.on_update<Components::CTransform>().disconnect<&MarkDirty>();
	mECS->registry.on_construct<Components::CMesh>().disconnect<&MarkDirty>();
	mECS->registry.on_update<Components::CMesh>().disconnect<&MarkDirty>();
	mECS->registry.on_construct<Components::CChild>().disconnect<&MarkDirty>();
	mECS->registry.on_update<Components::CChild>().disconnect<&MarkDirty>();
	mECS->registry.on_construct<Components::CColliderType>().disconnect<&Components::CColliderType::OnConstruct>();
	mECS->registry.on_update<Components::CColliderType>().disconnect<&Components::CColliderType::OnUpdate>();
	mECS->registry.on_destroy<Components::CColliderType>().disconnect<&Components::CColliderType::OnDestroy>();
}