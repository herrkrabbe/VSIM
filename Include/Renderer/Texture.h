//
// Created by mhalden on 30/08/2026.
//

#ifndef SPURV_TEXTURE_H
#define SPURV_TEXTURE_H
#include <string>
#include <vector>

namespace Spurv::Rendering::Internal
{

class Texture
{
private:
    unsigned int id = 0;

public:
    explicit Texture(const int width, const int height, unsigned char* data);
    explicit Texture(const std::string& path);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void bind(unsigned int unit) const;
    bool isValid() const { return id != 0; }
    unsigned int GetId() const { return id; }

private:
    void reset() noexcept;

    float upload(const int width, const int height, const unsigned char* data, const std::string& path = "");
    float upload(const int width, const int height, const int textureFormat, const int mipmapLevelCount, const std::vector<unsigned char>& compressedData);
};

}
#endif //SPURV_TEXTURE_H
