//
// Created by marti on 05/11/2026.
//

#include <UI/EditorUI.h>

#include <Core/Engine.h>
#include <cstdio>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>
#include <ECS/ECS.h>
#include <ECS/Components/Tags/CDirtyTag.h>
#include <Renderer/Renderer.h>
#include <Level/Octree.h>
#include <Level/LevelManager.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <imgui_internal.h>
#include <Asset/AssetManager.h>
#include <filesystem>
#include <entt/entt.hpp>
#include <entt/davey.hpp>
#include <format>
#include <fstream>
#include <ECS/Components/CTransform.h>
#include <glm/gtc/type_ptr.hpp>
#include <UI/ComponentEditors.h>
#include <ImGuizmo.h>
#include <glm/gtx/euler_angles.hpp>
#include <ECS/Components/Hierarchy/CChild.h>

#include "Renderer/CameraView.h"


using namespace entt::literals;




Spurv::EditorUI::EditorUI()
{
}


void Spurv::EditorUI::InitializeUI(Engine& engine)
{
    SaveLoadOnChange();


    // initializing the UI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    io.ConfigWindowsMoveFromTitleBarOnly = true;

    ImGui::StyleColorsDark();
    mStyle = ImGui::GetStyle();
    SetStyle();


    ImGui_ImplGlfw_InitForOpenGL(&engine.GetRenderer().GetWindow(), true);
    ImGui_ImplOpenGL3_Init("#version 460");

    entt::meta_factory<Components::CTransform>{}.func<&DrawTransformEditor>("DrawEditor"_hs);
    entt::meta_factory<Components::CLight>{}.func<&DrawLightEditor>("DrawEditor"_hs);

}

void Spurv::EditorUI::InitializeAssetsForUI(AssetManager& assetManager)
{
    mPlayButtonTextureFilepathHandle = assetManager.LoadTexture("Assets/Editor Assets/Play.png");
    mPauseButtonTextureFilepathHandle = assetManager.LoadTexture("Assets/Editor Assets/Pause.png");
    mPlayPauseButtonTextureFilepathHandle = assetManager.LoadTexture("Assets/Editor Assets/PlayPause.png");
    mStopButtonTextureFilepathHandle = assetManager.LoadTexture("Assets/Editor Assets/Stop.png");
}


void Spurv::EditorUI::Draw(Engine &engine, Rendering::RendererSettings& rendererSettings)
{
    ImGuizmo::BeginFrame();

    DrawMainMenuBar(engine);
    DrawToolbar(engine);
    DrawDockSpace();
    DrawViewportWindow(engine);

    if (bShowSettingsWindow)
        DrawSettingsWindow();

    if (mUISettings.bShowProfilerWindow)
        DrawProfilerWindow(engine, rendererSettings);
    if (mUISettings.bShowDisplayMode)
        DrawDisplayMode(engine, rendererSettings);

    if (mUISettings.bShowOutlinerWindow)
        DrawOutlinerWindow(engine);
    if (mUISettings.bShowRegistryWindow)
        DrawRegistryWindow(engine);
    if (mUISettings.bShowInspectorWindow)
        DrawInspectorWindow(engine);

    EndUIFrame();
}

void Spurv::EditorUI::EndUIFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        GLFWwindow* backupContext = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backupContext);
    }
}



void Spurv::EditorUI::DrawToolbar(Engine &engine)
{
    auto& style = ImGui::GetStyle();

    constexpr float iconSize = 40.0f;
    constexpr float buttonPadding = 6.0f;
    constexpr float paddingBetweenTools = 4.0f;
    constexpr float bigPaddingBetweenTools = paddingBetweenTools * 2.0f;

    float toolbarHeight = iconSize + buttonPadding * 2.0f;
    const ImGuiWindowFlags toolbarFlags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(buttonPadding, buttonPadding));

    if (ImGui::BeginViewportSideBar("##Toolbar", ImGui::GetMainViewport(), ImGuiDir_Up, toolbarHeight, toolbarFlags))
    {
        const Rendering::Internal::Texture* playTexture = engine.GetAssetManager().GetTexture(mPlayButtonTextureFilepathHandle);
        const Rendering::Internal::Texture* pauseTexture = engine.GetAssetManager().GetTexture(mPauseButtonTextureFilepathHandle);
        const Rendering::Internal::Texture* playPauseTexture = engine.GetAssetManager().GetTexture(mPlayPauseButtonTextureFilepathHandle);
        const Rendering::Internal::Texture* stopTexture = engine.GetAssetManager().GetTexture(mStopButtonTextureFilepathHandle);

        const Rendering::Internal::Texture* playPauseButtonTexture = playTexture;
        switch (engine.eRunningMode)
        {
            case ERunningMode::Running:
                playPauseButtonTexture = pauseTexture;
                break;
            case ERunningMode::Pause:
                playPauseButtonTexture = playPauseTexture;
                break;
            default:
                break;
        }


        if (ImGui::ImageButton("PlayPause",
                            static_cast<ImTextureID>(playPauseButtonTexture->GetId()),
                            ImVec2(iconSize, iconSize),
                            ImVec2(0, 1),
                            ImVec2(1, 0)))
        {
            switch (engine.eRunningMode)
            {
                case ERunningMode::Stop:
                    PlaySnapshot = engine.GetECS().Serialize();
                    engine.eRunningMode = ERunningMode::Running;
                    eViewMode = EViewMode::Game;
                    break;
                case ERunningMode::Pause:
                    engine.eRunningMode = ERunningMode::Running;
                    break;
                case ERunningMode::Running:
                    engine.eRunningMode = ERunningMode::Pause;
                    break;
                default:
                    break;
            }

            LOG(UI, LogLevel::Info, "Clicked PlayPause");
        }


        ImGui::SameLine(0, paddingBetweenTools);

        if (ImGui::ImageButton("Stop",
                    static_cast<ImTextureID>(stopTexture->GetId()),
                    ImVec2(iconSize, iconSize),
                    ImVec2(0, 1),
                    ImVec2(1, 0)))
        {
            switch (engine.eRunningMode)
            {
                case ERunningMode::Running:
                    engine.GetECS().registry.clear();
                    engine.GetECS().registry.ctx().erase<Octree>();
                    engine.GetECS().Deserialize(PlaySnapshot);
                    engine.GetRenderer().BuildOctree(engine.GetECS().registry);
                    engine.eRunningMode = ERunningMode::Stop;
                    eViewMode = EViewMode::Engine;
                    break;
                case ERunningMode::Pause:
                    engine.GetECS().registry.clear();
                    engine.GetECS().registry.ctx().erase<Octree>();
                    engine.GetECS().Deserialize(PlaySnapshot);
                    engine.GetRenderer().BuildOctree(engine.GetECS().registry);
                    engine.eRunningMode = ERunningMode::Stop;
                    eViewMode = EViewMode::Engine;
                    break;

                default:
                    break;
            }

            LOG(UI, LogLevel::Info, "Clicked Stop");
        }

        ImGui::SameLine(0, bigPaddingBetweenTools);

        ImGui::SetNextItemWidth(150.0f);
        if (ImGui::BeginCombo("##ViewMode", GetViewModeName(eViewMode)))
        {
            ImGui::SeparatorText("Change View Mode");
            for (int viewModeNumber = 0; viewModeNumber < static_cast<int>(EViewMode::Count); viewModeNumber++)
            {
                auto viewModeLookingAt = static_cast<EViewMode>(viewModeNumber);

                if (ImGui::Selectable(GetViewModeName(viewModeLookingAt), viewModeLookingAt == eViewMode))
                {
                    eViewMode = viewModeLookingAt;
                }
            }
            ImGui::Separator();
            switch (eViewMode)
            {
                case EViewMode::Engine:
                    ImGui::Checkbox("Colliders", &bShowColliders);
                default:
                    break;

            }

            ImGui::EndCombo();
        }


    }
    ImGui::PopStyleVar(2);
    ImGui::End();
}



void Spurv::EditorUI::DrawMainMenuBar(Engine &engine)
{
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f, 8.0f));
    const bool bMenuBarOpen = ImGui::BeginMainMenuBar();
    ImGui::PopStyleVar(1);

    if (bMenuBarOpen)
    {
        if (ImGui::BeginMenu("Engine"))
        {
            ImGui::MenuItem("Settings", nullptr, &bShowSettingsWindow);
            ImGui::EndMenu();
        }


        if (ImGui::BeginMenu("Profiler"))
        {
            ImGui::MenuItem("Profiler", nullptr, &mUISettings.bShowProfilerWindow);
            ImGui::MenuItem("Display Mode", nullptr, &mUISettings.bShowDisplayMode);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Level"))
        {
            DrawLevelMenu(engine);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Windows"))
        {
            ImGui::SeparatorText("Click to toggle visibility");
            ImGui::MenuItem("Registry", nullptr, &mUISettings.bShowRegistryWindow);
            ImGui::MenuItem("Outliner", nullptr, &mUISettings.bShowOutlinerWindow);
            ImGui::MenuItem("Inspector", nullptr, &mUISettings.bShowInspectorWindow);
            if (ImGui::Button("Reset Layout"))
                bResetLayout = true;
            ImGui::EndMenu();
        }



        ImGui::EndMainMenuBar();
    }
}



void Spurv::EditorUI::DrawDockSpace()
{
    ImGuiViewport *viewport = ImGui::GetMainViewport();
    ImVec2 workSize = viewport->WorkSize;
    mEditorDockSpace = ImGui::GetID("EditorDockSpace");
    ImGuiID middleDockSpace = ImGui::GetID(0);


    if (bResetLayout or ImGui::DockBuilderGetNode(mEditorDockSpace) == nullptr)
    {
        ImGui::DockBuilderRemoveNode(mEditorDockSpace);

        ImGui::DockBuilderAddNode(mEditorDockSpace, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(mEditorDockSpace, workSize);
        ImGuiID leftStrip = ImGui::DockBuilderSplitNode(mEditorDockSpace,
            ImGuiDir_Left,
            0.20f,
            nullptr,
            &middleDockSpace);
        ImGuiID rightStrip = ImGui::DockBuilderSplitNode(middleDockSpace,
            ImGuiDir_Right,
            0.25f,
            nullptr,
            &middleDockSpace);

        ImGui::DockBuilderDockWindow("Outliner", leftStrip);
        ImGui::DockBuilderDockWindow("Registry", leftStrip);
        ImGui::DockBuilderDockWindow("Inspector", rightStrip);
        ImGui::DockBuilderDockWindow("Viewport", middleDockSpace);

        ImGui::DockBuilderFinish(mEditorDockSpace);

        bResetLayout = false;
    }

    ImGui::DockSpaceOverViewport(mEditorDockSpace, viewport, ImGuiDockNodeFlags_PassthruCentralNode);
}



void Spurv::EditorUI::DrawProfilerWindow(Engine &engine, Rendering::RendererSettings& rendererSettings)
{
    ImGui::Begin("Profiler", &mUISettings.bShowProfilerWindow);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);


    // Total CPU Frametime with graph
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.05f, 0.35f, 0.5f, 0.05f));
    ImGui::PushStyleColor(ImGuiCol_PlotLines, ImVec4(0.15f, 0.85f, 1.0f, 1.0f));
    char cpuTextOverlay[64];
    snprintf(cpuTextOverlay, sizeof(cpuTextOverlay), "CPU     %.3f ms    (max %.3f)     (%.0f fps))",
                    engine.GetProfiler().mCpuAverage.Average(),
                    engine.GetProfiler().mCpuAverage.Max(),
                    1000.0 / engine.GetProfiler().mCpuAverage.Average());
    ImGui::PlotLines("##cpu",
                    engine.GetProfiler().ProfilerSamplerGetter,
                    &engine.GetProfiler().mCpuAverage,
                    engine.GetProfiler().mCpuAverage.Count,
                    engine.GetProfiler().mCpuAverage.Next,
                    cpuTextOverlay, 0.0f, 12.f, ImVec2(ImGui::GetContentRegionAvail().x, 80.0f));
    ImGui::PopStyleColor(2);

    // UI ms usage
    ImGui::Text("UI     %.5f ms    (max %.5f)", engine.GetProfiler().mUiRenderingAverage.Average(), engine.GetProfiler().mUiRenderingAverage.Max());


    // Total GPU Frametime with graph
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.3f, 0.05f, 0.45f, 0.05f));
    ImGui::PushStyleColor(ImGuiCol_PlotLines, ImVec4(0.7f, 0.15f, 0.95f, 1.0f));
    char gpuTextOverlay[64];
    snprintf(gpuTextOverlay, sizeof(gpuTextOverlay), "GPU     %.3f ms    (max %.3f)     (%.0f fps)",
                    engine.GetProfiler().mGpuAverage.Average(),
                    engine.GetProfiler().mGpuAverage.Max(),
                    1000.0 / engine.GetProfiler().mGpuAverage.Average());
    ImGui::PlotLines("##gpu",
                    engine.GetProfiler().ProfilerSamplerGetter,
                    &engine.GetProfiler().mGpuAverage,
                    engine.GetProfiler().mGpuAverage.Count,
                    engine.GetProfiler().mGpuAverage.Next,
                    gpuTextOverlay, 0.0f, 12.f, ImVec2(ImGui::GetContentRegionAvail().x, 80.0f));
    ImGui::PopStyleColor(2);

    // Amount of actors drawn + octree data
    Octree& octree = engine.GetECS().registry.ctx().get<Octree>();
    ImGui::Text("Entities Drawn     %d  |  Octree nodes visited     %d  |  Octree spheres visited     %d",  engine.GetRenderer().GetDrawnEntities(), octree.GetNodesVisited(), octree.GetSpheresVisited());
    ImGui::Text("Entities marked dirty %d", static_cast<int>(engine.GetECS().registry.view<Components::CDirtyTag>().size()));


    // Swapbuffer ms usage
    ImGui::Text("SwapBuffers     %.5f ms    (max %.5f)",
                        engine.GetProfiler().mSwapBufferAverage.Average(),
                        engine.GetProfiler().mSwapBufferAverage.Max());


    // Total Frametime with graph
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.05f, 0.45f, 0.05f, 0.05f));
    ImGui::PushStyleColor(ImGuiCol_PlotLines, ImVec4(0.05f, 0.9f, 0.15f, 1.0f));
    char framTextOverlay[64];
    snprintf(framTextOverlay, sizeof(framTextOverlay), "Frametime     %.3f ms    (max %.3f)     (%.0f fps)",
                            engine.GetProfiler().mFrameAverage.Average(),
                            engine.GetProfiler().mFrameAverage.Max(),
                            1000.0 / engine.GetProfiler().mFrameAverage.Average());
    ImGui::PlotLines(   "##frametime",
                            engine.GetProfiler().ProfilerSamplerGetter,
                            &engine.GetProfiler().mFrameAverage,
                            engine.GetProfiler().mFrameAverage.Count,
                            engine.GetProfiler().mFrameAverage.Next,
                            framTextOverlay, 0.0f, 12.f, ImVec2(ImGui::GetContentRegionAvail().x, 80.0f));
    ImGui::PopStyleColor(2);

    ImGui::PopStyleVar(2);


    if (ImGui::Button("Reset read"))
    {
        engine.GetProfiler().mCpuAverage.Reset();
        engine.GetProfiler().mUiRenderingAverage.Reset();
        engine.GetProfiler().mSwapBufferAverage.Reset();
        engine.GetProfiler().mGpuAverage.Reset();
        engine.GetProfiler().mFrameAverage.Reset();
    }

    // 1 = enable V-sync, 0 = disable V-sync
    if (ImGui::Checkbox("Vsync", &rendererSettings.bVSync))
    {
        if (rendererSettings.bVSync)
            glfwSwapInterval(1);
        else
            glfwSwapInterval(0);
    }
    ImGui::End();
}

void Spurv::EditorUI::DrawDisplayMode(Engine &engine, Rendering::RendererSettings& rendererSettings)
{
    ImGui::Begin("Display Mode", &mUISettings.bShowDisplayMode);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);

    for (int displayModeNumber = 0; displayModeNumber < static_cast<int>(Rendering::DisplayMode::Count); displayModeNumber++)
    {
        auto displayModeLookingAt = static_cast<Rendering::DisplayMode>(displayModeNumber);

        if (ImGui::MenuItem(Rendering::GetDisplayModeName(displayModeLookingAt), nullptr, displayModeLookingAt == rendererSettings.eDisplayMode))
        {
            rendererSettings.eDisplayMode = displayModeLookingAt;
        }
    }



    ImGui::PopStyleVar(2);
    ImGui::End();
}


void Spurv::EditorUI::DrawLevelMenu(Engine &engine)
{
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);

    ImGui::SeparatorText("Load");

    if (ImGui::BeginMenu("All levels"))
    {
        if (ImGui::Button("Rename Levels"))
            bRenameLevel = not bRenameLevel;

        for (const std::string& levelPath : engine.GetLevelManager().GetLevelPaths())
        {
            ImGui::PushID(levelPath.c_str());
            ImGui::SetNextItemAllowOverlap();

            if (bRenameLevel)
            {
                std::string newLevelName = std::filesystem::path(levelPath).stem().string();
                if (ImGui::InputText("##rename", &newLevelName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AllowTabInput))
                {
                    engine.GetLevelManager().RenameFile(levelPath, newLevelName);
                    engine.eRunningMode = ERunningMode::Stop;
                }
            }
            else
            {
                if (ImGui::MenuItem(levelPath.c_str(), nullptr, levelPath == engine.GetLevelManager().GetCurrentLevelPath()))
                {
                    engine.GetLevelManager().RequestLevel(levelPath);
                    engine.eRunningMode = ERunningMode::Stop;
                }
            }

            ImGui::SameLine();

            if (ImGui::Button("Overwrite"))
            {
                std::string levelname = std::filesystem::path(levelPath).stem().string();
                engine.GetLevelManager().SaveLevelAs(levelname, engine.GetECS());
                engine.eRunningMode = ERunningMode::Stop;
            }

            ImGui::SameLine();

            if (ImGui::SmallButton("X"))
            {
                engine.GetLevelManager().DeleteLevel(levelPath);
                engine.eRunningMode = ERunningMode::Stop;
            }

            ImGui::PopID();
        }
        ImGui::EndMenu();

        engine.GetLevelManager().ScanLevels(engine.GetLevelManager().GetLevelFolder());

    }

    ImGui::Separator();
    ImGui::SeparatorText("Save");

    if (ImGui::Button("Save Current Level"))
    {
        engine.GetLevelManager().SaveCurrentLevel(engine.GetECS());
    }

    std::string levelName = "LevelUwU";
    ImGui::Text("Level Name: ");
    ImGui::SameLine();
    if (ImGui::InputText("##LeveName", &levelName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AllowTabInput))
    {
        engine.GetLevelManager().SaveLevelAs(levelName, engine.GetECS());
    }


    ImGui::PopStyleVar(2);
}



void Spurv::EditorUI::DrawRegistryWindow(Engine &engine)
{
    if (ImGui::Begin("Registry", &mUISettings.bShowRegistryWindow))
    {
        entt::davey(engine.GetECS().registry);
    }
    ImGui::End();
}

void Spurv::EditorUI::DrawOutlinerWindow(Engine &engine)
{
    if (ImGui::Begin("Outliner", &mUISettings.bShowOutlinerWindow))
    {
        auto& entities = engine.GetECS().registry.storage<entt::entity>();
        ImGuiListClipper clipper;
        clipper.Begin(static_cast<int>(entities.free_list()));

        while (clipper.Step())
        {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
            {
                entt::entity entity = entities[i];
                std::string label = std::format("Entity {}", entt::to_entity(entity));
                if (ImGui::Selectable(label.c_str(), entity == SelectedEntity))
                {
                    SelectedEntity = entity;
                }
            }
        }
    }
    ImGui::End();
}

void Spurv::EditorUI::DrawInspectorWindow(Engine &engine)
{
    if (ImGui::Begin("Inspector", &mUISettings.bShowInspectorWindow))
    {
        if (SelectedEntity == entt::null)
        {
            ImGui::Text("No entity selected");
            ImGui::End();
            return;
        }

        for (auto&& [id, list] : engine.GetECS().registry.storage())
        {
            if (list.contains(SelectedEntity) == false)
                continue;

            entt::meta_type type = entt::resolve(list.info());
            if (not type)
                continue;

            entt::meta_func draw = type.func("DrawEditor"_hs);
            if (not draw)
                continue;

            ImGui::SeparatorText(std::string(type.name()).c_str());
            draw.invoke({}, entt::forward_as_meta(engine.GetECS().registry), SelectedEntity);
        }
    }
    ImGui::End();
}



void Spurv::EditorUI::DrawViewportWindow(Engine &engine)
{
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));

    if (ImGui::DockBuilderGetCentralNode(mEditorDockSpace))
        ImGui::SetNextWindowDockID(mEditorDockSpace, ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Viewport"))
    {
        ImVec2 viewportSize = ImGui::GetContentRegionAvail();
        engine.GetRenderer().SetViewportSize(viewportSize.x, viewportSize.y);
        ImGui::Image(engine.GetRenderer().GetViewportTexture(), viewportSize, ImVec2(0, 1), ImVec2(1, 0));

        engine.GetInputManager().bViewPortHovered = ImGui::IsWindowHovered();

        if (engine.GetInputManager().bViewPortHovered and not ImGui::IsMouseDown(ImGuiMouseButton_Right) and not ImGui::GetIO().WantTextInput)
        {
            if (ImGui::IsKeyPressed(ImGuiKey_W))
                mGizmoOperation = ImGuizmo::OPERATION::TRANSLATE;
            if (ImGui::IsKeyPressed(ImGuiKey_E))
                mGizmoOperation = ImGuizmo::OPERATION::ROTATE;
            if (ImGui::IsKeyPressed(ImGuiKey_R))
                mGizmoOperation = ImGuizmo::OPERATION::SCALE;
        }

        if (SelectedEntity != entt::null)
        {
            auto* entityTransform = engine.GetECS().registry.try_get<Components::CTransform>(SelectedEntity);
            if (entityTransform)
            {
                ImGuizmo::SetDrawlist();
                ImGuizmo::SetRect(ImGui::GetItemRectMin().x, ImGui::GetItemRectMin().y, viewportSize.x ,viewportSize.y);

                const float aspect = viewportSize.x / viewportSize.y;
                const glm::mat4 cameraViewportViewMatrix = engine.GetActiveCameraView().View;
                const glm::mat4 cameraViewportProjectionMatrix = GetProjectionMatrix(engine.GetActiveCameraView(), aspect);
                glm::mat4 entityMatrix = entityTransform->GetPreviousTransform();

                if (ImGuizmo::Manipulate(       glm::value_ptr(cameraViewportViewMatrix),
                                        glm::value_ptr(cameraViewportProjectionMatrix) ,
                                        mGizmoOperation, ImGuizmo::WORLD,
                                        glm::value_ptr(entityMatrix)))
                {
                    if (auto childComponent = engine.GetECS().registry.try_get<Components::CChild>(SelectedEntity))
                    {
                        if (auto parentTransform = engine.GetECS().registry.try_get<Components::CTransform>(childComponent->mParent))
                        {
                            entityMatrix = glm::inverse(parentTransform->GetPreviousTransform()) * entityMatrix;
                        }
                    }
                    entityTransform->mTranslate = glm::vec3(entityMatrix[3]);

                    glm::vec3 entityScale = glm::vec3(glm::length(entityMatrix[0]), glm::length(entityMatrix[1]), glm::length(entityMatrix[2]));
                    entityTransform->mScale = entityScale;

                    glm::mat4 entityRotation = glm::mat4(1.0f);
                    entityRotation[0] = entityMatrix[0] / entityScale.x;
                    entityRotation[1] = entityMatrix[1] / entityScale.y;
                    entityRotation[2] = entityMatrix[2] / entityScale.z;
                    float entityPitch, entityYaw, entityRoll;
                    glm::extractEulerAngleXYZ(entityRotation, entityPitch, entityYaw, entityRoll);
                    glm::vec3 entityPitchYawRoll = glm::vec3(glm::degrees(entityPitch), glm::degrees(entityYaw), glm::degrees(entityRoll));
                    entityTransform->mPitchYawRoll = entityPitchYawRoll;

                    engine.GetECS().registry.patch<Components::CTransform>(SelectedEntity);
                }
            }
        }
    }
    ImGui::PopStyleVar(1);
    ImGui::End();
}



void Spurv::EditorUI::DrawSettingsWindow()
{
    if (ImGui::Begin("Settings", &bShowSettingsWindow, ImGuiWindowFlags_MenuBar))
    {
        ImGui::SeparatorText("UI Settings");
        if (ImGui::DragFloat("UI Size", &mUISettings.mUISize, 1.0f, 1.0f, 1000.0f))
        {
            SetStyle();
        }
        if (ImGui::DragFloat("Font Size", &mUISettings.mFontSize, 1.0f, 1.0f, 100.0f))
        {
            SetStyle();
        }
        if (ImGui::ColorEdit4("Menu Bar Background Colour", glm::value_ptr(mUISettings.mMenuBarBackgroundColour)))
        {
            SetStyle();
        }
        if (ImGui::Button("Reset UI Settings"))
        {
            ResetStyle();
        }

        if (ImGui::BeginMenuBar())
        {
            if (ImGui::MenuItem("Apply Settings"))
            {
                bShowApplySettingsPopup = true;
            }
            ImGui::EndMenuBar();
        }

        if (bShowApplySettingsPopup)
        {
            if (mUISettings != mSavedUISettings)
            {
                ImGui::OpenPopup("Apply Settings?");
                if (ImGui::BeginPopupModal("Apply Settings?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
                {
                    ImGui::Text("Are you sure you want to apply settings?");

                    if (ImGui::Button("Confirm"))
                    {
                        SaveUISettings();
                        bShowApplySettingsPopup = false;
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Deny"))
                    {
                        RevertSettings();
                        SetStyle();
                        bShowApplySettingsPopup = false;
                        ImGui::CloseCurrentPopup();
                    }

                    ImGui::EndPopup();
                }
            }
        }
    }
    if (not bShowSettingsWindow and HasUnsavedSettings())
    {
        bShowSettingsWindow = true;
        bShowApplySettingsPopup = true;
    }
    ImGui::End();
}

void Spurv::EditorUI::SetStyle()
{
    auto& style = ImGui::GetStyle();
    style = mStyle;
    style.ScaleAllSizes(mUISettings.mUISize / 100.0f);
    style.FontScaleMain = mUISettings.mFontSize / 13.0f;

    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(  mUISettings.mMenuBarBackgroundColour.x,
                                                mUISettings.mMenuBarBackgroundColour.y,
                                                mUISettings.mMenuBarBackgroundColour.z,
                                                mUISettings.mMenuBarBackgroundColour.w);
}

void Spurv::EditorUI::ResetStyle()
{
    mUISettings.mUISize = 125.0f;
    mUISettings.mFontSize = 14.0f;
    mUISettings.mMenuBarBackgroundColour = glm::vec4(0.1f, 0.1f, 0.13f, 1.0f);

    SetStyle();
}

bool Spurv::EditorUI::SaveStuffOnClose()
{
    return SaveUISettings();
}

bool Spurv::EditorUI::DrawCloseQuestion()
{
    if (not ImGui::IsPopupOpen("Save changes?"))
        ImGui::OpenPopup("Save changes?");

    bool bAnswered = false;
    if (ImGui::BeginPopupModal("Save changes?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("You have unsaved settings. Save them before closing?");

        if (ImGui::Button("Save"))
            bAnswered = true;

        ImGui::SameLine();
        if (ImGui::Button("Don't save"))
        {
            RevertSettings();
            bAnswered = true;
        }

        ImGui::EndPopup();
    }
    return bAnswered;
}




bool Spurv::EditorUI::SaveUISettings()
{
    nlohmann::json jsonContent;

    mSavedUISettings = mUISettings;

    jsonContent["UISize"] = mUISettings.mUISize;
    jsonContent["FontSize"] = mUISettings.mFontSize;

    jsonContent["MenuBarBackgroundColour"] = mUISettings.mMenuBarBackgroundColour;

    jsonContent["ShowProfilerWindow"] = mUISettings.bShowProfilerWindow;
    jsonContent["ShowDisplayMode"] = mUISettings.bShowDisplayMode;
    jsonContent["ShowRegistryWindow"] = mUISettings.bShowRegistryWindow;
    jsonContent["ShowOutlinerWindow"] = mUISettings.bShowOutlinerWindow;
    jsonContent["ShowInspectorWindow"] = mUISettings.bShowInspectorWindow;


    std::ofstream file(SPURV_SOURCE_DIR "/Saved/UiSettings.json");
    if (not file.is_open())
        return false;
    file << jsonContent.dump(jsonContent.size());

    return true;
}

bool Spurv::EditorUI::SaveUISettingsOnChange()
{
    std::optional<UISettings> loadedUISettingsOptional = LoadUISettings();
    if (not loadedUISettingsOptional.has_value())
        return SaveUISettings();

    UISettings loadedUISettings = loadedUISettingsOptional.value();
    if (loadedUISettings != mUISettings)
        return SaveUISettings();
    return false;
}



std::optional<Spurv::UISettings> Spurv::EditorUI::LoadUISettings()
{
    std::ifstream file(SPURV_SOURCE_DIR "/Saved/UiSettings.json");
    if (not file.is_open())
        return std::nullopt;

    nlohmann::json jsonContent = nlohmann::json::parse(file, nullptr, false);
    if (jsonContent.is_discarded())
        return std::nullopt;

    if (not jsonContent.is_object())
        return std::nullopt;

    UISettings loadedUISettings;
    loadedUISettings.mUISize = jsonContent.value("UISize", 125.0f);
    loadedUISettings.mFontSize = jsonContent.value("FontSize", 14.0f);

    loadedUISettings.mMenuBarBackgroundColour = jsonContent.value("MenuBarBackgroundColour", glm::vec4(0.1f, 0.1f, 0.13f, 1.0f));

    loadedUISettings.bShowProfilerWindow = jsonContent.value("ShowProfilerWindow", false);
    loadedUISettings.bShowDisplayMode = jsonContent.value("ShowDisplayMode", false);
    loadedUISettings.bShowRegistryWindow = jsonContent.value("ShowRegistryWindow", true);
    loadedUISettings.bShowOutlinerWindow = jsonContent.value("ShowOutlinerWindow", true);
    loadedUISettings.bShowInspectorWindow = jsonContent.value("ShowInspectorWindow", true);

    return loadedUISettings;
}

bool Spurv::EditorUI::LoadUISettingsOnChange()
{
    std::optional<UISettings> loadedUISettingsOptional = LoadUISettings();
    if (not loadedUISettingsOptional.has_value())
        return false;

    UISettings loadedUISettings = loadedUISettingsOptional.value();
    if (loadedUISettings == mUISettings)
        return false;

    mUISettings = loadedUISettings;
    mSavedUISettings = mUISettings;
    return true;
}

bool Spurv::EditorUI::SaveLoadOnChange()
{
    std::optional<UISettings> loadedUISettingsOptional = LoadUISettings();
    if (not loadedUISettingsOptional.has_value())
        return SaveUISettings();

    UISettings loadedUISettings = loadedUISettingsOptional.value();
    if (loadedUISettings == mUISettings)
        return SaveUISettings();

    mUISettings = loadedUISettings;
    mSavedUISettings = mUISettings;
    return true;
}