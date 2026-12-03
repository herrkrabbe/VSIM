//
// Created by marti on 05/11/2026.
//

#ifndef SPURV_EDITORUI_H
#define SPURV_EDITORUI_H

#include <Asset/AssetHandle.h>
#include <nlohmann_json/json.hpp>
#include <entt/entt.hpp>
#include <imgui.h>
#include <ImGuizmo.h>


namespace Spurv::Rendering
{
struct RendererSettings;
}

namespace Spurv
{
class AssetManager;
class Engine;


enum class EViewMode
{
      Engine
    , Game
    , GameCamera
    , Count
};
inline const char* GetViewModeName(EViewMode viewMode)
{
    switch (viewMode)
    {
        case EViewMode::Engine:
            return "Engine";
        case EViewMode::Game:
            return "Game";
        case EViewMode::GameCamera:
            return "GameCamera";
        case EViewMode::Count:
            break;
    }
    return "Unknown";
}



struct UISettings
{
    float mUISize = 125.0f;
    float mFontSize = 14.0f;

    glm::vec4 mMenuBarBackgroundColour = glm::vec4(0.1f, 0.1f, 0.13f, 1.0f);

    bool bShowProfilerWindow = false;
    bool bShowDisplayMode = false;
    bool bShowRegistryWindow = true;
    bool bShowOutlinerWindow = true;
    bool bShowInspectorWindow = true;

    bool operator==(const UISettings &) const = default;
};



class EditorUI
{

public:
    EditorUI();


    void InitializeUI(Engine& engine);
    void InitializeAssetsForUI(AssetManager& assetManager);


    void Draw(Engine& engine, Rendering::RendererSettings& rendererSettings);
    void EndUIFrame();

    void DrawToolbar(Engine& engine);
    void DrawMainMenuBar(Engine& engine);
    void DrawDockSpace();



    void DrawProfilerWindow(Engine& engine, Rendering::RendererSettings& rendererSettings);
    void DrawDisplayMode(Engine& engine, Rendering::RendererSettings& rendererSettings);

    void DrawLevelMenu(Engine& engine);

    void DrawRegistryWindow(Engine& engine);
    void DrawOutlinerWindow(Engine& engine);
    void DrawInspectorWindow(Engine& engine);
    void DrawViewportWindow(Engine& engine);



    void DrawSettingsWindow();
    void SetStyle();
    void ResetStyle();


    bool SaveStuffOnClose();
    bool HasUnsavedSettings() const { return mUISettings != mSavedUISettings; }
    void RevertSettings() { mUISettings = mSavedUISettings; SetStyle(); }
    bool DrawCloseQuestion();

    bool SaveUISettings();
    bool SaveUISettingsOnChange();
    std::optional<Spurv::UISettings> LoadUISettings();
    bool LoadUISettingsOnChange();
    bool SaveLoadOnChange();

private:
    TextureFilepathHandle mPlayButtonTextureFilepathHandle;
    TextureFilepathHandle mPauseButtonTextureFilepathHandle;
    TextureFilepathHandle mPlayPauseButtonTextureFilepathHandle;
    TextureFilepathHandle mStopButtonTextureFilepathHandle;

    UISettings mUISettings;
    UISettings mSavedUISettings;
    ImGuiStyle mStyle;

    ImGuiID mEditorDockSpace = 0;

    bool bShowSettingsWindow = false;
    bool bShowApplySettingsPopup = false;

    bool bResetLayout = false;
    bool bRenameLevel = false;

    nlohmann::json PlaySnapshot;

    entt::entity SelectedEntity = entt::null;
    ImGuizmo::OPERATION mGizmoOperation = ImGuizmo::OPERATION::TRANSLATE;


public:

    bool bAskBeforeClose = false;

    EViewMode eViewMode = EViewMode::Engine;
    bool bShowColliders = true;
};

} // Spurv

#endif //SPURV_EDITORUI_H
