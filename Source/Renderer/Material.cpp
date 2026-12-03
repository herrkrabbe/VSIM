//
// Created by mhalden on 30/08/2026.
//

#include <Renderer/Material.h>
#include <Renderer/Shader.h>
#include <Renderer/Texture.h>


Spurv::Rendering::Internal::Material::Material(int inShaderIndex, TextureFilepathHandle inAlbedoTextureFilepathHandle, const glm::vec3 &inColour, const std::vector<MaterialTextures>& inNonAlbedoTextures)
    : ShaderIndex(inShaderIndex), AlbedoTextureFilepathHandle(inAlbedoTextureFilepathHandle), Colour(inColour), NonAlbedoTextures(inNonAlbedoTextures)
{
}

void Spurv::Rendering::Internal::Material::SetColour(const glm::vec3 &newColour)
{
    Colour = newColour;
    NeedsSaving = true;
}

void Spurv::Rendering::Internal::Material::SetShaderIndex(int newShaderIndex)
{
    ShaderIndex = newShaderIndex;
    NeedsSaving = true;
}

void Spurv::Rendering::Internal::Material::SetAlbedoTextureFilepathHandle(TextureFilepathHandle newAlbedoTextureFilepathHandle)
{
    AlbedoTextureFilepathHandle = newAlbedoTextureFilepathHandle;
    NeedsSaving = true;
}

Spurv::TextureFilepathHandle Spurv::Rendering::Internal::Material::GetTexture(TextureType inTextureType) const
{
    if (inTextureType == TextureType::Albedo)
        return AlbedoTextureFilepathHandle;

    for (const MaterialTextures& material : NonAlbedoTextures)
    {
        if (material.WhichTextureType == inTextureType) return material.WhichTextureFilepathHandle;
    }
    return {};
}

void Spurv::Rendering::Internal::Material::SetNonAlbedoTextures(const std::vector<MaterialTextures>& newNonAlbedoTextures)
{
    NonAlbedoTextures = newNonAlbedoTextures;
    NeedsSaving = true;

}

/*void Spurv::Material::SetTexture(TextureType inTextureType, TextureFilepathHandle inTextureFilepathHandle)
{
    if (inTextureType == TextureType::Albedo)
    {
        SetAlbedoTextureFilepathHandle(inTextureFilepathHandle);
        return;
    }
    for (MaterialTextures& materialTexture : mNonAlbedoTextures)
    {
        if (materialTexture.mTextureType == inTextureType)
        {
            materialTexture.mTextureFilepathHandle = inTextureFilepathHandle;
            bNeedsSaving = true;
            return;
        }
    }
        mNonAlbedoTextures.push_back({inTextureType, inTextureFilepathHandle});
        bNeedsSaving = true;
    }
*/
