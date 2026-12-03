#include "Asset/SoundData.h"
#include "Sound/WavFileReader.h"
#include <iostream>

#include "Core/Log.h"

namespace Spurv {
    
SoundData::SoundData(const std::string& path)
{
    wave_t* wave = new wave_t();
    
    if (!WavFileReader::loadWave(path, wave))
    {
        LOG(Sound, LogLevel::Error, "Failed to load wave: {}", path);
        delete wave;
        return;
    }
    
ALenum format = 0;
    
if (wave->bitsPerSample == 8)
    format = (wave->channels == 1) ? AL_FORMAT_MONO8 : AL_FORMAT_STEREO8;
    else if (wave->bitsPerSample == 16)
        format = (wave->channels == 1) ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;
    
    alGenBuffers(1, &mBuffer);
    alBufferData(mBuffer, format, wave->buffer, static_cast<ALsizei>(wave->dataSize), static_cast<ALsizei>(wave->sampleRate));
    
    delete[] wave->buffer;
    delete wave;
}

SoundData::~SoundData()
{
    if (mBuffer != 0) alDeleteBuffers(1, &mBuffer);
}

SoundData::SoundData(SoundData&& other) noexcept : mBuffer(other.mBuffer)
{
    other.mBuffer = 0; 
}

SoundData& SoundData::operator=(SoundData&& other) noexcept
{
    if (this != &other)
    {
        if (mBuffer != 0) alDeleteBuffers(1, &mBuffer);
        mBuffer = other.mBuffer;
        other.mBuffer = 0;
    }
    return *this;
}
}
