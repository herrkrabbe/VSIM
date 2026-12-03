#include <cmath>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <Core/Log.h>
#include <Core/Engine.h>
#include <Level/LevelManager.h>
#include <ECS/ECS.h>
#include <Renderer/Renderer.h>
#include <Level/Level.h>
#include <Sound/SoundManager.h>


// Setting the GPU that has most performance as the GPU that the engine should use
#ifdef _WIN32
extern "C" 
{
    __declspec(dllexport)
    unsigned long NvOptimusEnablement = 0x00000001;
}
#endif


int main()
{
    LOG(Startup, Spurv::LogLevel::Info, "Spurv starting up");
    {
        Spurv::Engine engine;

        SoundManager::GetInstance().Init();

        if (engine.Initialize() != 0)
            return -1;

        engine.Run(Spurv::ERunningMode::Stop, Spurv::EPlayMode::Editor);
    }
    SoundManager::GetInstance().Shutdown();
    glfwTerminate();
    return 0;
};