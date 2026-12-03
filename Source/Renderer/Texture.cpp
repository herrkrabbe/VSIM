//
// Created by mhalden on 30/08/2026.
//

#include <Renderer/Texture.h>

#include <glad/gl.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <filesystem>
#include <stb_image.h>
#include <Core/Log.h>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <Core/Timer.h>

#include "entt/entt.hpp"

Spurv::Rendering::Internal::Texture::Texture(const int width, const int height, unsigned char *data)
{
    Tools::Timer<double, std::ratio<1, 1000>> textureTimer;

    if (not data)
    {
        LOG(Texture, LogLevel::Warning, "Failed to upload texture based on data");
        return;
    }

    upload(width, height, data);
    const double timeToUploadTexture  = textureTimer.Tick().count();
    LOG(Texture, LogLevel::Info, "Loaded texture trough data: {} width, {} height, upload {:.4f}ms",
        width, height, timeToUploadTexture);
}


Spurv::Rendering::Internal::Texture::Texture(const std::string &path)
{
    Spurv::Tools::Timer<double, std::ratio<1, 1000>> textureTimer;

    stbi_set_flip_vertically_on_load(true);

    std::error_code textureError, CompressedTextureError;
    const auto lastTimeTexture = std::filesystem::last_write_time(path, textureError);
    const auto lastTimeCompressedTexture = std::filesystem::last_write_time(path + ".ltex", CompressedTextureError);

    // Checks if the texture has been recently changed or not
    if (not textureError and not CompressedTextureError and lastTimeTexture < lastTimeCompressedTexture)
    {
        std::ifstream inCompressedTexture(path + ".ltex", std::ios::binary);
        if (inCompressedTexture)   // Means there is a compressed texture
        {
            inCompressedTexture.seekg(0, std::ios::end);
            const std::streamoff totalBytesInFile = inCompressedTexture.tellg();
            inCompressedTexture.seekg(0, std::ios::beg);

            int compressedTextureHeader[4] = {};
            inCompressedTexture.read(reinterpret_cast<char*>(compressedTextureHeader), sizeof(compressedTextureHeader));

            std::vector<unsigned char> compressedTextureDataBytes(totalBytesInFile - sizeof(compressedTextureHeader));
            inCompressedTexture.read(reinterpret_cast<char*>(compressedTextureDataBytes.data()), compressedTextureDataBytes.size());
            const double timeToLoadTexture  = textureTimer.Tick().count();



            const float textureSize = upload(
                compressedTextureHeader[0],
                compressedTextureHeader[1],
                compressedTextureHeader[2],
                compressedTextureHeader[3],
                compressedTextureDataBytes);
            const double timeToUploadTexture  = textureTimer.Tick().count();



            LOG(Texture, LogLevel::Info, "Loaded texture {}: {} width, {} height, {:.2f} MB - load {:.4f}ms, upload {:.4f}ms",
        std::filesystem::path(path).filename().string(), compressedTextureHeader[0], compressedTextureHeader[1], textureSize, timeToLoadTexture, timeToUploadTexture);
            return;
        }
    }


    int width, height, channels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
    if (not data)
    {
        LoadedWrongFileLog(std::string_view("Texture"),path);
        return;
    }
    const double timeToLoadTexture  = textureTimer.Tick().count();

    const float textureSize = upload(width, height, data, path);
    const double timeToUploadTexture  = textureTimer.Tick().count();

    stbi_image_free(data);

    LOG(Texture, LogLevel::Info, "Loaded texture {}: {} width, {} height, {:.2f} MB - load {:.4f}ms, upload {:.4f}ms",
        std::filesystem::path(path).filename().string(), width, height, textureSize, timeToLoadTexture, timeToUploadTexture);
}

Spurv::Rendering::Internal::Texture::~Texture()
{
    glDeleteTextures(1, &id);
}

Spurv::Rendering::Internal::Texture::Texture(Texture &&other) noexcept
: id(other.id)
{
    other.id = 0;
}


Spurv::Rendering::Internal::Texture & Spurv::Rendering::Internal::Texture::operator=(Texture &&other) noexcept
{
    if (this != &other)
    {
        reset();
        id = other.id;
        other.id = 0;
    }
    return *this;
}

void Spurv::Rendering::Internal::Texture::bind(unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id);
}


void Spurv::Rendering::Internal::Texture::reset() noexcept
{
    glDeleteTextures(1, &id);
    id = 0;
}





float Spurv::Rendering::Internal::Texture::upload(const int width, const int height, const unsigned char *data, const std::string& path)
{
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    const int mipmapLevelCount = 1 + static_cast<int>(std::floor(std::log2(std::max(width, height))));
    glTexStorage2D(GL_TEXTURE_2D, mipmapLevelCount, GL_COMPRESSED_RGBA_BPTC_UNORM, width, height);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, data);

    glGenerateMipmap(GL_TEXTURE_2D);


    int actualTextureFormat = 0;
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_INTERNAL_FORMAT, &actualTextureFormat);
    LOG(Texture, LogLevel::Info, "Actual internal format for the texture: {:#x}", actualTextureFormat);


    float actualTextureSize = 0;
    std::vector<unsigned char> mipmapBlocks;

    for (int currentMipmapLevel = 0; currentMipmapLevel < mipmapLevelCount; ++currentMipmapLevel)
    {
        int mipmapSize = 0;
        glGetTexLevelParameteriv(GL_TEXTURE_2D, currentMipmapLevel, GL_TEXTURE_COMPRESSED_IMAGE_SIZE, &mipmapSize);

        const size_t offset = mipmapBlocks.size();
        mipmapBlocks.resize(offset + mipmapSize);
        glGetCompressedTexImage(GL_TEXTURE_2D, currentMipmapLevel, mipmapBlocks.data() + offset);

        actualTextureSize += mipmapSize;
    }
    actualTextureSize /= 1048576.0f;


    if (not path.empty())
    {
        std::ofstream compressedTextureOut(path + ".ltex", std::ios::binary);

        // Need a header so the loader can know whats what
        const int compressedTextureHeader[4] = {width, height, actualTextureFormat, mipmapLevelCount};
        compressedTextureOut.write(reinterpret_cast<const char*>(compressedTextureHeader), sizeof(compressedTextureHeader));

        compressedTextureOut.write(reinterpret_cast<const char*>(mipmapBlocks.data()), mipmapBlocks.size());
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    return actualTextureSize;
}




float Spurv::Rendering::Internal::Texture::upload(const int width, const int height, const int textureFormat, const int mipmapLevelCount, const std::vector<unsigned char>& compressedData)
{
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexStorage2D(GL_TEXTURE_2D, mipmapLevelCount, textureFormat, width, height);


    size_t offset = 0;
    for (int mipmapLevel = 0; mipmapLevel < mipmapLevelCount; mipmapLevel++)
    {
        int mipmapLevelBytes = 0;
        glGetTexLevelParameteriv(GL_TEXTURE_2D, mipmapLevel, GL_TEXTURE_COMPRESSED_IMAGE_SIZE, &mipmapLevelBytes);

        const int mipmapLevelWidth = std::max(1, width >> mipmapLevel);
        const int mipmapLevelHeight = std::max(1, height >> mipmapLevel);;

        glCompressedTexSubImage2D(GL_TEXTURE_2D, mipmapLevel, 0, 0,
            mipmapLevelWidth, mipmapLevelHeight, textureFormat,
            mipmapLevelBytes, compressedData.data() + offset);

        offset += mipmapLevelBytes;
    }

    glBindTexture(GL_TEXTURE_2D, 0);

    // Return the texture size in MB
    return static_cast<float>(offset) / 1048576.0f;
}