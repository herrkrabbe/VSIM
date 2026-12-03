#pragma once
#include <AL/al.h>        
#include <string>

namespace Spurv
{

class SoundData
{
public:
    explicit SoundData(const std::string& path);
    ~SoundData();
    
    SoundData(const SoundData&) = delete;
    SoundData& operator=(const SoundData&) = delete;
    SoundData(SoundData&& other) noexcept;
    SoundData& operator=(SoundData&& other) noexcept;
    
    ALuint GetBuffer() const {return mBuffer;}
    bool IsValid() const {return mBuffer != 0;}
    
    private:
    ALuint mBuffer = 0;
};
}