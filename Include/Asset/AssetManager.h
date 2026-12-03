//
// Created by mhalden on 10/10/2026.
//

#ifndef SPURV_ASSETMANAGER_H
#define SPURV_ASSETMANAGER_H


#include <string>
#include <vector>
#include <unordered_map>
#include <optional>

#include <Renderer/Mesh.h>
#include <Renderer/Material.h>
#include <Renderer/Shader.h>
#include <Renderer/Texture.h>
#include <Asset/AssetHandle.h>
#include <Asset/SoundData.h>


namespace Spurv
{

class AssetManager
{
private:

    Internal::Pool<Rendering::Internal::Mesh> mMeshes;
    std::unordered_map<MeshFilepathHandle, MeshHandle> mMeshMap;
    Internal::Pool<std::string> mMeshFilepaths;
    std::unordered_map<std::string, MeshFilepathHandle> mMeshFilepathMap;

    Internal::Pool<Rendering::Internal::Material> mMaterials;
    std::unordered_map<MaterialFilepathHandle, MaterialHandle> mMaterialMap;
    Internal::Pool<std::string> mMaterialFilepaths;
    std::unordered_map<std::string, MaterialFilepathHandle> mMaterialFilepathMap;

    std::vector<Rendering::Internal::Shader> mShaders;
    std::unordered_map<std::string, int> mShaderMap;

    Internal::Pool<Rendering::Internal::Texture> mTextures;
    std::unordered_map<TextureFilepathHandle, TextureHandle> mTextureMap;
    Internal::Pool<std::string> mTextureFilepaths;
    std::unordered_map<std::string, TextureFilepathHandle> mTextureFilepathMap;

    Internal::Pool<SoundData> mSounds;
    std::unordered_map<SoundFilepathHandle, SoundHandle> mSoundMap;
    Internal::Pool<std::string> mSoundFilepaths;
    std::unordered_map<std::string, SoundFilepathHandle> mSoundFilepathMap;


    static constexpr MeshHandle mFallbackMesh = {0, 0};
    static constexpr MaterialHandle mFallbackMaterial = {0, 0};
    static constexpr TextureHandle mFallbackTexture = {0, 0};
    static constexpr TextureFilepathHandle mWhiteTextureFilepathHandle = {0, 0};
    static constexpr TextureHandle mFallbackSpecTexture = {1,0};
    static constexpr TextureHandle mFallbackEmissiveTexture = {2,0};
    static constexpr TextureHandle mFallbackNormalTexture = {3,0};


public:
    int Initialize();


    MeshFilepathHandle CreateMesh(const std::vector<Rendering::Internal::Vertex>& vertices, const std::vector<unsigned int>& indices, std::string meshName);
    MeshFilepathHandle CreateMesh(const std::optional<Rendering::Internal::MeshData>& meshData);

    /**
     * @param materialFilepath file path + material name + .material
     */
    MaterialFilepathHandle CreateMaterial(int shaderIndex, TextureFilepathHandle albedoTextureFilepathHandle,
        const std::string& materialFilepath, const glm::vec3& colour = glm::vec3(1.0f), const std::vector<Rendering::Internal::MaterialTextures>& nonAlbedoTextures = {});

    int CreateShader(const std::string& vertexFilepath, const std::string& fragmentFilepath);
    int CreateComputeShader(const std::string& computeShaderPath);

    TextureFilepathHandle CreateTexture(const std::string& textureFilepath);


    MeshFilepathHandle LoadMesh(const std::string& meshFilepath);
    TextureFilepathHandle LoadTexture(const std::string& textureFilepath);
    MaterialFilepathHandle LoadMaterial(const std::string& materialFilepath);
    SoundFilepathHandle LoadSound(const std::string& soundFilepath);
    

    /**
     * @param materialSavePath file path + material name + .material
     */
    std::string SaveMaterial(const MaterialFilepathHandle materialFilepathHandle, const std::string& materialSavePath);


    bool UnloadMesh(const MeshFilepathHandle meshFilepathHandle);
    bool UnloadTexture(const TextureFilepathHandle textureFilepathHandle);
    bool UnloadMaterial(const MaterialFilepathHandle materialFilepathHandle);
    bool UnloadSound(const SoundFilepathHandle soundFilepathHandle);

    bool DeleteMesh(const MeshFilepathHandle meshFilepathHandle);
    bool DeleteTexture(const TextureFilepathHandle textureFilepathHandle);
    bool DeleteMaterial(const MaterialFilepathHandle materialFilepathHandle);
    bool DeleteSound(const SoundFilepathHandle soundFilepathHandle);



    const Rendering::Internal::Mesh* GetMesh(MeshFilepathHandle meshFilepathHandle) const;
    const Rendering::Internal::Material* GetMaterial(MaterialFilepathHandle materialFilepathHandle) const;
    const Rendering::Internal::Texture* GetTexture(TextureFilepathHandle textureFilepathHandle) const;
    const Rendering::Internal::Shader* GetShader(int index) const;
    const SoundData* GetSound(SoundFilepathHandle soundFilepathHandle) const;
    const Rendering::Internal::Texture* GetTexture(TextureFilepathHandle, Rendering::Internal::TextureType) const;

    int GetShaderIndex(const std::string& shaderName) const;

    std::string GetMeshName(MeshFilepathHandle meshFilepathHandle) const;
    std::string GetMaterialName(MaterialFilepathHandle materialFilepathHandle) const;
    std::string GetShaderName(int index) const;
    std::string GetTextureName(TextureFilepathHandle textureFilepathHandle) const;
    std::string GetSoundName(SoundFilepathHandle soundFilepathHandle) const;


    const std::vector<Rendering::Internal::Shader>& GetShaders() const {return mShaders;};

private:
    Internal::Handle<std::string> RegisterFilepath(   const std::string& filepath,
                                                      Internal::Pool<std::string>& filepathPool,
                                                      std::unordered_map< std::string, Internal::Handle<std::string> >& filepathMap);
    bool UnregisterFilepath(Internal::Handle<std::string> filepathHandle,
                            Internal::Pool<std::string>& filepathPool,
                            std::unordered_map< std::string, Internal::Handle<std::string> >& filepathMap);

    void SetupFallbacks();
    void TextureFallback();
    void MeshFallback();
    void MaterialFallback();

};

}


#endif //SPURV_ASSETMANAGER_H
