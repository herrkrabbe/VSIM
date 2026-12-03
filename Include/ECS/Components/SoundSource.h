#ifndef SOUNDSOURCE_H
#define SOUNDSOURCE_H

#include <glm/glm.hpp>
#include <AL/al.h>

namespace Spurv::Components
{
    
struct SoundSource
{
    explicit SoundSource(ALuint buffer, bool loop = false, float gain = 1.0)
    {
        alGenSources(1, &mSource);
        alSourcei(mSource, AL_BUFFER,static_cast<ALint>(buffer));
        alSourcef(mSource, AL_GAIN, gain);
        alSourcei(mSource, AL_LOOPING, loop ? AL_TRUE : AL_FALSE);
    }

    ~SoundSource()
    {
        Destroy();
    }
    
    SoundSource(const SoundSource&) = delete;
    SoundSource& operator=(const SoundSource&) = delete;

    SoundSource(SoundSource&& other) noexcept : mSource(other.mSource)
    {
        other.mSource = 0;
    }

    SoundSource& operator=(SoundSource&& other) noexcept
    {
        if (this != &other)
        {
            Destroy();
            mSource = other.mSource;
            other.mSource = 0;
        }
        return *this;
    }
    
    void Play()
    {
        if (mSource) alSourcePlay(mSource);
    }
    void Pause()
    {
        if (mSource) alSourcePause(mSource);
    }
    void Stop()
    {
        if (mSource) alSourceStop(mSource);
    }
    
    void SetPosition(const glm::vec3& p) { if (mSource) alSource3f(mSource, AL_POSITION, p.x, p.y, p.z); }
    void SetVelocity(const glm::vec3& v) { if (mSource) alSource3f(mSource, AL_VELOCITY, v.x, v.y, v.z); }
    void SetGain(float g) { if (mSource) alSourcef(mSource, AL_GAIN, g); }    
    
private:
    
    ALuint mSource= 0;
    
    void Destroy()
    {
        if (mSource == 0) return;
        alSourceStop(mSource);
        alSourcei(mSource, AL_BUFFER, 0);
        alDeleteSources(1, &mSource);
        mSource = 0;
    }
    
};
}

#endif //SOUNDSOURCE_H
