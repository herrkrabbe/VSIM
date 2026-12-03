//
// Created by mhalden on 30/08/2026.
//

#ifndef SPURV_MATERIAL_H
#define SPURV_MATERIAL_H

#include <glm/glm.hpp>
#include <array>
#include <cstdint>
#include <vector>

#include <Asset/AssetHandle.h>

namespace Spurv::Rendering::Internal
{
class Shader;
class Texture;

enum class TextureType : uint8_t
{
      Albedo
    , Specular
    , Emissive
    , Normal
    , Count
};

inline const char* GetTextureTypeName(TextureType inTextureType)
{
    switch (inTextureType)
    {
        case TextureType::Albedo: return "Albedo";
        case TextureType::Specular: return "Specular";
        case TextureType::Emissive: return "Emissive";
        case TextureType::Normal: return "Normal";
        case TextureType::Count: break;
    }
    return "???";
}

inline int GetTextureTypeSamplerLocation(TextureType inTextureType)
{
    switch (inTextureType)
    {
    case TextureType::Albedo: return 7;
    case TextureType::Specular: return 8;
    case TextureType::Emissive: return 9;
    case TextureType::Normal: return 10;
    case TextureType::Count: break;
    }
    return -1;
}

inline std::array<unsigned char, 4> GetTextureTypeDefault(TextureType inTextureType)
{
    switch (inTextureType)
    {
    case TextureType::Albedo: return {255, 255, 255, 255};
    case TextureType::Specular: return {255, 255, 255, 255};
    case TextureType::Emissive: return {0, 0, 0, 255};
    case TextureType::Normal: return {128, 128, 255, 255};
    case TextureType::Count: break;
    }
    return {0, 0, 0, 255};
}


struct MaterialTextures
{
    Spurv::Rendering::Internal::TextureType WhichTextureType;
    TextureFilepathHandle WhichTextureFilepathHandle;

    bool operator==(const MaterialTextures& rhs) const = default;
};



class Material
{

private:
    int ShaderIndex = -1;
    TextureFilepathHandle AlbedoTextureFilepathHandle;
    glm::vec3 Colour = glm::vec3(1.0f);
    std::vector<MaterialTextures> NonAlbedoTextures;

    bool NeedsSaving = true;

public:
    Material() = default;
    Material(int inShaderIndex,
        TextureFilepathHandle inAlbedoTextureFilepathHandle,
        const glm::vec3& inColour = glm::vec3(1.0f),
        const std::vector<MaterialTextures>& inNonAlbedoTextures = {});


    glm::vec3 GetColour() const { return Colour; }
    void SetColour(const glm::vec3& newColour);

    int GetShaderIndex() const { return ShaderIndex; }
    void SetShaderIndex(int newShaderIndex);

    TextureFilepathHandle GetAlbedoTextureFilepathHandle() const { return AlbedoTextureFilepathHandle; }
    void SetAlbedoTextureFilepathHandle(TextureFilepathHandle newAlbedoTextureFilepathHandle);

    TextureFilepathHandle GetTexture(TextureType inTextureType) const;
    const std::vector<MaterialTextures>& GetNonAlbedoTextures() const { return NonAlbedoTextures; }
    void SetNonAlbedoTextures(const std::vector<MaterialTextures>& newNonAlbedoTextures);

    bool DoesMaterialNeedsSaving() const { return NeedsSaving; }
    void MarkSaved() {NeedsSaving = false; }

    //void SetTexture(TextureType inTextureType, TextureFilepathHandle inTextureFilepathHandle);
    //const std::vector<MaterialTextures>& GetMaterialTextures() const { return mNonAlbedoTextures; }
};

}
#endif //SPURV_MATERIAL_H
