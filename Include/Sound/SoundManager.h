#pragma once
#include <AL/al.h>
#include <AL/alc.h>
#include <glm/glm.hpp> 

class SoundManager
{
    public:
        bool Init();
        void Shutdown();
    
    static SoundManager& GetInstance()
    {
        static SoundManager instance; 
        return instance;
    }
    
    SoundManager(const SoundManager&) = delete; //it's a singleton now
    SoundManager& operator=(const SoundManager&) = delete;

    void UpdateListener(const glm::vec3& pos, const glm::vec3& vel, const glm::vec3& fwd, const glm::vec3& up);

    private:
    SoundManager() = default;
    
        ALCdevice*  mDevice  = nullptr;
        ALCcontext* mContext = nullptr;
    };

