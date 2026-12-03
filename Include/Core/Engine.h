#ifndef ENGINE_H
#define ENGINE_H

#include <memory>
#include <Core/Timer.h>
#include <Core/Profiler.h>
#include <imgui.h>
#include <GLFW/glfw3.h>
#include <Renderer/CameraView.h>
#include <Editor/EditorCamera.h>
#include <Input/InputManager.h>


namespace Spurv::Rendering
{
class Renderer;
}

namespace Spurv
{
class EditorUI;
class ECS;
class System;
class LevelManager;
class AssetManager;
class SystemScripts;

enum ERunningMode
{
    Pause
    , Running
    , Stop
    , Quit
};
enum EPlayMode
{
    Play
    , Editor
};

class Engine
{
public:
    Engine();
    ~Engine();

    int Initialize();

    void Run(ERunningMode runningMode, EPlayMode playMode);

    Spurv::ECS& GetECS();
    inline void SetDeltaTimeMultiplier(float mult) {mDeltaTimer.mTickMultiplier = mult;}



    bool SaveStuffOnClose();
    void AskAboutUnsavedSettings();


    inline Rendering::Renderer & GetRenderer() {return *mRenderer;};
    inline AssetManager& GetAssetManager() {return *mAssetManager;};
    inline LevelManager & GetLevelManager() {return *mLevelManager;};
    inline EditorUI & GetEditorUI() {return *mEditorUI;};
    inline Input::InputManager & GetInputManager() {return *mInputManager;};

    inline Rendering::Internal::CameraView & GetActiveCameraView() {return mActiveCameraView;};

    inline SystemScripts& GetSystemScripts() {return *mSystemScripts;};
    inline Tools::Profiler& GetProfiler() {return mProfiler;};


private:
    void UpdateActivatedCameraView();

    void SetupECSConnections();
    void DeleteECSConnections();


public:
    ERunningMode eRunningMode{Stop};
    EPlayMode ePlayMode{Play};


private:
    std::unique_ptr<Spurv::ECS> mECS;
    Tools::Timer<float, std::ratio<1>> mDeltaTimer;
    Tools::Profiler mProfiler;

    std::unique_ptr<Rendering::Renderer> mRenderer;
    std::unique_ptr<AssetManager> mAssetManager;
    std::unique_ptr<LevelManager> mLevelManager;
    std::unique_ptr<EditorUI> mEditorUI;
    std::unique_ptr<Input::InputManager> mInputManager;

    Rendering::Internal::CameraView mActiveCameraView;
    EditorCamera mEditorCamera;

    SystemScripts* mSystemScripts = nullptr;
};

extern Engine SpurvEngine;
}

#endif // ENGINE_H
