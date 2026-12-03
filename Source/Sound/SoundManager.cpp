#include "Sound/SoundManager.h"
#include <Core/Log.h>


bool SoundManager::Init() {
    mDevice = alcOpenDevice(nullptr);          // nullptr = default device
    if (!mDevice)
    {
        LOG(Sound, Spurv::LogLevel::Error, "Failed to open audio device");
        return false;
    }

    mContext = alcCreateContext(mDevice, nullptr);
    if (!mContext)
    {
        LOG(Sound, Spurv::LogLevel::Error, "Failed to create context, shutting down audio device");
        alcCloseDevice(mDevice);
        mDevice = nullptr;
        return false;
    }
    
    alcMakeContextCurrent(mContext);
    return true;
}


void SoundManager::UpdateListener(const glm::vec3& pos, const glm::vec3& vel,
                                  const glm::vec3& fwd, const glm::vec3& up)
{
    alListener3f(AL_POSITION, pos.x, pos.y, pos.z);
    alListener3f(AL_VELOCITY, vel.x, vel.y, vel.z);   
    ALfloat orientation[6] = { fwd.x, fwd.y, fwd.z, up.x,  up.y,  up.z };  
    alListenerfv(AL_ORIENTATION, orientation);      
}

void SoundManager::Shutdown() {
    alcMakeContextCurrent(nullptr);
    if (mContext) alcDestroyContext(mContext);
    if (mDevice) alcCloseDevice(mDevice);
    mContext = nullptr;
    mDevice = nullptr;
}