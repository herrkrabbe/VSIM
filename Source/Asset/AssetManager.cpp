//
// Created by mhalden on 10/10/2026.
//

#include <Asset/AssetManager.h>


#include <Renderer/Material.h>
#include <Asset/MeshData.h>
#include <Core/Log.h>
#include <filesystem>

#include "Asset/MaterialData.h"


int Spurv::AssetManager::Initialize()
{
    LOG(Startup, Spurv::LogLevel::Info, "Loading all shaders");
    std::vector<int> shaderIndices;
    shaderIndices.push_back(CreateShader("Shaders/Scene/Basic.vert", "Shaders/Scene/Basic.frag"));
    shaderIndices.push_back(CreateShader("Shaders/Scene/Phong.vert", "Shaders/Scene/Phong.frag"));
    shaderIndices.push_back(CreateShader("Shaders/Scene/Lines.vert", "Shaders/Scene/Lines.frag"));
    shaderIndices.push_back(CreateShader("Shaders/Scene/Points.vert", "Shaders/Scene/Points.frag"));

    shaderIndices.push_back(CreateShader("Shaders/Passes/Depth.vert", "Shaders/Passes/Depth.frag"));
    shaderIndices.push_back(CreateComputeShader("Shaders/Passes/ClusterBuild.comp"));

    shaderIndices.push_back(CreateShader("Shaders/DisplayMode/DepthView.vert", "Shaders/DisplayMode/DepthView.frag"));
    shaderIndices.push_back(CreateShader("Shaders/DisplayMode/ClusterSlices.vert", "Shaders/DisplayMode/ClusterSlices.frag"));



    for (int shaderIndex: shaderIndices)
    {
        if (shaderIndex < 0)
            return -1;
    }


    SetupFallbacks();

    return 0;
}

Spurv::MeshFilepathHandle Spurv::AssetManager::CreateMesh(const std::vector<Rendering::Internal::Vertex> &vertices, const std::vector<unsigned int> &indices, std::string meshName)
{
    if (meshName.empty())
    {
        LOG(Mesh, LogLevel::Warning, "Missing name for mesh");
        meshName = "Unnamed";
    }

    MeshFilepathHandle meshFilepathHandle = RegisterFilepath(meshName, mMeshFilepaths, mMeshFilepathMap);
    if (mMeshMap.contains(meshFilepathHandle))
        return meshFilepathHandle;

    if (vertices.empty() or indices.empty())
    {
        LOG(Mesh, LogLevel::Warning, "Missing mesh - using the fallback mesh (cube)");
        return meshFilepathHandle;
    }


    MeshHandle meshHandle = mMeshes.Add(Rendering::Internal::Mesh(vertices, indices));
    mMeshMap.emplace(meshFilepathHandle, meshHandle);

    return meshFilepathHandle;
}

Spurv::MeshFilepathHandle Spurv::AssetManager::CreateMesh(const std::optional<Rendering::Internal::MeshData> &meshData)
{
    if (not meshData.has_value())
    {
        LOG(Mesh, LogLevel::Warning, "Missing mesh-data");
        return {};
    }

    MeshFilepathHandle meshFilepathHandle = CreateMesh(meshData->Vertices, meshData->Indices, meshData->Name);

    return meshFilepathHandle;
}


Spurv::MaterialFilepathHandle Spurv::AssetManager::CreateMaterial(int shaderIndex, TextureFilepathHandle albedoTextureFilepathHandle,
    const std::string& materialFilepath, const glm::vec3 &colour, const std::vector<Rendering::Internal::MaterialTextures> &nonAlbedoTextures)
{
    if (materialFilepath.empty())
    {
        LOG(Material, LogLevel::Warning, "Missing file path for material");
        return {};
    }

    MaterialFilepathHandle materialFilepathHandle = RegisterFilepath(materialFilepath, mMaterialFilepaths, mMaterialFilepathMap);
    if (mMaterialMap.contains(materialFilepathHandle))
        return materialFilepathHandle;

    if (not mTextureFilepaths.IsValid(albedoTextureFilepathHandle))
        albedoTextureFilepathHandle = mWhiteTextureFilepathHandle;


    std::vector<Rendering::Internal::MaterialTextures> validNonAlbedoTextures;
    for (const Rendering::Internal::MaterialTextures& nonAlbedoTexture : nonAlbedoTextures)
    {
        if (mTextureFilepaths.IsValid(nonAlbedoTexture.WhichTextureFilepathHandle))
            validNonAlbedoTextures.push_back(nonAlbedoTexture);
    }

    if (std::filesystem::exists(SPURV_SOURCE_DIR "/" + materialFilepath))
    {
        MaterialFilepathHandle loadedMaterialFilepathHandle =  LoadMaterial(materialFilepath);
        if (mMaterialMap.contains(loadedMaterialFilepathHandle))
        {
            MaterialHandle loadedMaterialHandle = mMaterialMap[loadedMaterialFilepathHandle];
            Rendering::Internal::Material* loadedMaterial = mMaterials.Get(loadedMaterialHandle);

            const bool bNonAlbedoTexturesDiffer = not validNonAlbedoTextures.empty() and loadedMaterial->GetNonAlbedoTextures() != validNonAlbedoTextures;

            if (    loadedMaterial->GetShaderIndex() != shaderIndex
                or  loadedMaterial->GetAlbedoTextureFilepathHandle() != albedoTextureFilepathHandle
                or  loadedMaterial->GetColour() != colour
                or bNonAlbedoTexturesDiffer)
            {
                loadedMaterial->SetShaderIndex(shaderIndex);
                loadedMaterial->SetAlbedoTextureFilepathHandle(albedoTextureFilepathHandle);
                loadedMaterial->SetColour(colour);

                if (not validNonAlbedoTextures.empty()) loadedMaterial->SetNonAlbedoTextures(validNonAlbedoTextures);
            }
            return materialFilepathHandle;
        }
    }


    MaterialHandle materialHandle = mMaterials.Add(Rendering::Internal::Material(shaderIndex, albedoTextureFilepathHandle, colour, validNonAlbedoTextures));
    mMaterialMap.emplace(materialFilepathHandle, materialHandle);



    return materialFilepathHandle;
}

int Spurv::AssetManager::CreateShader(const std::string &vertexFilepath, const std::string &fragmentFilepath)
{
    mShaders.emplace_back(vertexFilepath, fragmentFilepath);
    if (not mShaders.back().isValid())
    {
        mShaders.pop_back();
        LOG(Shader, LogLevel::Fatal, "Missing shader: {} - {}", vertexFilepath, fragmentFilepath);
        return -1;
    }

    const int shaderIndex = static_cast<int>(mShaders.size()) - 1;
    mShaderMap.emplace(std::filesystem::path(vertexFilepath).stem().string(), shaderIndex);
    return shaderIndex;
}

int Spurv::AssetManager::CreateComputeShader(const std::string &computeShaderPath)
{
    mShaders.emplace_back(computeShaderPath);
    if (not mShaders.back().isValid())
    {
        mShaders.pop_back();
        LOG(Shader, LogLevel::Fatal, "Missing compute shader: {}", computeShaderPath);
        return -1;
    }

    const int shaderIndex = static_cast<int>(mShaders.size()) - 1;
    mShaderMap.emplace(std::filesystem::path(computeShaderPath).stem().string(), shaderIndex);
    return shaderIndex;
}

Spurv::TextureFilepathHandle Spurv::AssetManager::CreateTexture(const std::string &textureFilepath)
{
    TextureFilepathHandle textureFilepathHandle = RegisterFilepath(textureFilepath, mTextureFilepaths, mTextureFilepathMap);
    if (mTextureMap.contains(textureFilepathHandle))
        return textureFilepathHandle;


    TextureHandle texture = mTextures.Add(Rendering::Internal::Texture(textureFilepath));
    if (not mTextures.Get(texture)->isValid())
    {
        mTextures.Remove(texture);
        LOG(Texture, LogLevel::Warning, "Missing texture: {}", textureFilepath);
        return textureFilepathHandle;
    }

    mTextureMap.emplace(textureFilepathHandle, texture);
    return textureFilepathHandle;
}


Spurv::MeshFilepathHandle Spurv::AssetManager::LoadMesh(const std::string &meshFilepath)
{
    MeshFilepathHandle meshFilepathHandle = RegisterFilepath(meshFilepath, mMeshFilepaths, mMeshFilepathMap);
    if (mMeshMap.contains(meshFilepathHandle))
        return meshFilepathHandle;

    std::optional<Spurv::Rendering::Internal::MeshData> loadedMeshData = Rendering::Internal::LoadObj(meshFilepath);
    if (not loadedMeshData.has_value())
        return meshFilepathHandle;

    return CreateMesh(loadedMeshData);
}

Spurv::TextureFilepathHandle Spurv::AssetManager::LoadTexture(const std::string &textureFilepath)
{
    TextureFilepathHandle textureFilepathHandle = RegisterFilepath(textureFilepath, mTextureFilepaths, mTextureFilepathMap);
    if (mTextureMap.contains(textureFilepathHandle))
        return textureFilepathHandle;

    return CreateTexture(textureFilepath);
}

Spurv::MaterialFilepathHandle Spurv::AssetManager::LoadMaterial(const std::string &materialFilepath)
{
    MaterialFilepathHandle materialFilepathHandle = RegisterFilepath(materialFilepath, mMaterialFilepaths, mMaterialFilepathMap);
    if (mMaterialMap.contains(materialFilepathHandle))
        return materialFilepathHandle;


    std::optional<Spurv::Rendering::Internal::MaterialData> newMaterialData = Rendering::Internal::LoadMaterialFile(SPURV_SOURCE_DIR "/" + materialFilepath);
    if (newMaterialData == std::nullopt)
        return materialFilepathHandle;


    const int shaderIndex = GetShaderIndex(newMaterialData->ShaderName);
    if (shaderIndex < 0)
        return materialFilepathHandle;

    TextureFilepathHandle textureFilepathHandle = LoadTexture(newMaterialData->AlbedoTexture);

    glm::vec3 materialColour = newMaterialData->Colour;

    MaterialHandle materialHandle = mMaterials.Add(Rendering::Internal::Material(shaderIndex, textureFilepathHandle, materialColour));
    mMaterialMap.emplace(materialFilepathHandle, materialHandle);
    mMaterials.Get(materialHandle)->MarkSaved();

    return materialFilepathHandle;
}

Spurv::SoundFilepathHandle Spurv::AssetManager::LoadSound(const std::string& soundFilepath)
{
    SoundFilepathHandle soundFilepathHandle = RegisterFilepath(soundFilepath, mSoundFilepaths, mSoundFilepathMap);
    if (mSoundMap.contains(soundFilepathHandle))
        return soundFilepathHandle;

    SoundData buffer(soundFilepath);
    if (!buffer.IsValid())
    {
        return soundFilepathHandle;
    }

    Spurv::SoundHandle soundHandle = mSounds.Add(std::move(buffer));
    mSoundMap.emplace(soundFilepathHandle, soundHandle);
    return soundFilepathHandle;
}

std::string Spurv::AssetManager::SaveMaterial(const MaterialFilepathHandle materialFilepathHandle, const std::string &materialSavePath)
{
    std::string materialName = GetMaterialName(materialFilepathHandle);

    auto materialEntry = mMaterialMap.find(materialFilepathHandle);
    if (materialEntry == mMaterialMap.end())
    {
        LOG(Material, LogLevel::Warning, "Could not save Material: {}", materialSavePath);
        return materialName;
    }

    Rendering::Internal::Material* materialReference = mMaterials.Get(materialEntry->second);
    if (not materialReference->DoesMaterialNeedsSaving())
    {
        return materialName;
    }

    std::filesystem::path path(SPURV_SOURCE_DIR "/" + materialSavePath);
    if (path.extension() != ".material")
    {
        LOG(Material, LogLevel::Warning, "{} is missing .material", materialSavePath);
        return materialName;
    }


    Rendering::Internal::MaterialData materialData;

    materialData.ShaderName = GetShaderName(materialReference->GetShaderIndex());
    materialData.AlbedoTexture = GetTextureName(materialReference->GetAlbedoTextureFilepathHandle());
    materialData.Colour = materialReference->GetColour();

    const bool bWasSaveSuccessful = SaveMaterialFile(materialData, SPURV_SOURCE_DIR "/" + materialSavePath);
    if (not bWasSaveSuccessful)
        return materialName;

    mMaterialFilepathMap.erase(materialName);
    std::string* materialFilepath = mMaterialFilepaths.Get(materialFilepathHandle);
    *materialFilepath = materialSavePath;
    mMaterialFilepathMap.emplace(*materialFilepath, materialFilepathHandle);

    materialReference->MarkSaved();
    return materialSavePath;
}



bool Spurv::AssetManager::UnloadMesh(const MeshFilepathHandle meshFilepathHandle)
{
    if (not mMeshFilepaths.IsValid(meshFilepathHandle))
    {
        LOG(Mesh, LogLevel::Warning,
            "Could not unload Mesh with filepath-handle ({}, {}). No filepath-handle matching",
            meshFilepathHandle.index, meshFilepathHandle.generation);
        return false;
    }

    std::string meshName = GetMeshName(meshFilepathHandle);
    if (meshName.starts_with("engine:"))
    {
        LOG(Mesh, LogLevel::Warning, "Tried to unload a engine mesh, {}", meshName);
        return false;
    }

    const auto meshEntry = mMeshMap.find(meshFilepathHandle);
    if (meshEntry == mMeshMap.end())
    {
        LOG(Mesh, LogLevel::Warning,
            "No mesh ({}, {}) to unload, seems to already been unloaded",
            meshFilepathHandle.index, meshFilepathHandle.generation);
        return false;
    }

    mMeshes.Remove(meshEntry->second);
    mMeshMap.erase(meshFilepathHandle);
    return true;
}

bool Spurv::AssetManager::UnloadTexture(const TextureFilepathHandle textureFilepathHandle)
{
    if (not mTextureFilepaths.IsValid(textureFilepathHandle))
    {
        LOG(Texture, LogLevel::Warning,
            "Could not unload Texture with filepath-handle ({}, {}). No filepath-handle matching",
            textureFilepathHandle.index, textureFilepathHandle.generation);
        return false;
    }

    std::string textureName = GetTextureName(textureFilepathHandle);
    if (textureName.starts_with("engine:"))
    {
        LOG(Texture, LogLevel::Warning, "Tried to unload a engine texture, {}", textureName);
        return false;
    }

    const auto textureEntry = mTextureMap.find(textureFilepathHandle);
    if (textureEntry == mTextureMap.end())
    {
        LOG(Texture, LogLevel::Warning,
            "No Texture ({}, {}) to unload, seems to already been unloaded",
            textureFilepathHandle.index, textureFilepathHandle.generation);
        return false;
    }

    mTextures.Remove(textureEntry->second);
    mTextureMap.erase(textureFilepathHandle);
    return true;
}

bool Spurv::AssetManager::UnloadMaterial(const MaterialFilepathHandle materialFilepathHandle)
{
    if (not mMaterialFilepaths.IsValid(materialFilepathHandle))
    {
        LOG(Material, LogLevel::Warning,
            "Could not unload Material with filepath-handle ({}, {}). No filepath-handle matching",
            materialFilepathHandle.index, materialFilepathHandle.generation);
        return false;
    }

    std::string materialName = GetMaterialName(materialFilepathHandle);
    if (materialName.starts_with("engine:"))
    {
        LOG(Texture, LogLevel::Warning, "Tried to unload a engine material, {}", materialName);
        return false;
    }

    const auto materialEntry = mMaterialMap.find(materialFilepathHandle);
    if (materialEntry == mMaterialMap.end())
    {
        LOG(Texture, LogLevel::Warning,
            "No Material ({}, {}) to unload, seems to already been unloaded",
            materialFilepathHandle.index, materialFilepathHandle.generation);
        return false;
    }

    if (mMaterials.Get(materialEntry->second)->DoesMaterialNeedsSaving())
    {
        LOG(Texture, LogLevel::Warning,
            "Material '{}', needs saving before it can be unloaded",
            *mMaterialFilepaths.Get(materialFilepathHandle));
        return false;
    }

    mMaterials.Remove(materialEntry->second);
    mMaterialMap.erase(materialFilepathHandle);
    return true;
}

bool Spurv::AssetManager::UnloadSound(const SoundFilepathHandle soundFilepathHandle)
{
    if (not mSoundFilepaths.IsValid(soundFilepathHandle))
    {
        LOG(Material, LogLevel::Warning,
            "Could not unload Sound with filepath-handle ({}, {}). No filepath-handle matching",
            soundFilepathHandle.index, soundFilepathHandle.generation);
        return false;
    }

    std::string soundName = GetSoundName(soundFilepathHandle);
    if (soundName.starts_with("engine:"))
    {
        LOG(Texture, LogLevel::Warning, "Tried to unload a engine sound, {}", soundName);
        return false;
    }

    const auto soundEntry = mSoundMap.find(soundFilepathHandle);
    if (soundEntry == mSoundMap.end())
    {
        LOG(Texture, LogLevel::Warning,
            "No Material ({}, {}) to unload, seems to already been unloaded",
            soundFilepathHandle.index, soundFilepathHandle.generation);
        return false;
    }

    mSounds.Remove(soundEntry->second);
    mSoundMap.erase(soundFilepathHandle);
    return true;
}



bool Spurv::AssetManager::DeleteMesh(const MeshFilepathHandle meshFilepathHandle)
{
    if (not UnloadMesh(meshFilepathHandle))
    {
        const auto meshEntry = mMeshMap.find(meshFilepathHandle);
        if (meshEntry != mMeshMap.end())
        {
            LOG(Mesh, LogLevel::Warning, "Could not unload mesh ({}, {}), failed to delete mesh",
                    meshFilepathHandle.index, meshFilepathHandle.generation);
            return false;
        }
    }

    if (not UnregisterFilepath(meshFilepathHandle, mMeshFilepaths, mMeshFilepathMap))
    {
        LOG(Mesh, LogLevel::Warning, "Could not delete mesh ({}, {})",
        meshFilepathHandle.index, meshFilepathHandle.generation);
        return false;
    }
    return true;
}

bool Spurv::AssetManager::DeleteTexture(const TextureFilepathHandle textureFilepathHandle)
{
    if (not UnloadTexture(textureFilepathHandle))
    {
        const auto textureEntry = mTextureMap.find(textureFilepathHandle);
        if (textureEntry != mTextureMap.end())
        {
            LOG(Texture, LogLevel::Warning, "Could not unload texture ({}, {}), failed to delete texture",
                    textureFilepathHandle.index, textureFilepathHandle.generation);
            return false;
        }
    }

    if (not UnregisterFilepath(textureFilepathHandle, mTextureFilepaths, mTextureFilepathMap))
    {
        LOG(Texture, LogLevel::Warning, "Could not delete texture ({}, {})",
        textureFilepathHandle.index, textureFilepathHandle.generation);
        return false;
    }
    return true;
}

bool Spurv::AssetManager::DeleteMaterial(const MaterialFilepathHandle materialFilepathHandle)
{
    if (not UnloadMaterial(materialFilepathHandle))
    {
        const auto materialEntry = mMaterialMap.find(materialFilepathHandle);
        if (materialEntry != mMaterialMap.end())
        {
            LOG(Material, LogLevel::Warning, "Could not unload material ({}, {}), failed to delete material",
                    materialFilepathHandle.index, materialFilepathHandle.generation);
            return false;
        }
    }

    if (not UnregisterFilepath(materialFilepathHandle, mMaterialFilepaths, mMaterialFilepathMap))
    {
        LOG(Material, LogLevel::Warning, "Could not delete material ({}, {})",
        materialFilepathHandle.index, materialFilepathHandle.generation);
        return false;
    }
    return true;
}

bool Spurv::AssetManager::DeleteSound(const SoundFilepathHandle soundFilepathHandle)
{
    if (not UnloadSound(soundFilepathHandle))
    {
        const auto soundEntry = mSoundMap.find(soundFilepathHandle);
        if (soundEntry != mSoundMap.end())
        {
            LOG(Sound, LogLevel::Warning, "Could not unload sound ({}, {}), failed to delete sound",
                    soundFilepathHandle.index, soundFilepathHandle.generation);
            return false;
        }
    }

    if (not UnregisterFilepath(soundFilepathHandle, mSoundFilepaths, mSoundFilepathMap))
    {
        LOG(Sound, LogLevel::Warning, "Could not delete sound ({}, {})",
        soundFilepathHandle.index, soundFilepathHandle.generation);
        return false;
    }
    return true;
}




const Spurv::Rendering::Internal::Mesh * Spurv::AssetManager::GetMesh(MeshFilepathHandle meshFilepathHandle) const
{
    if (not mMeshFilepaths.IsValid(meshFilepathHandle))
        return mMeshes.Get(mFallbackMesh);

    const auto meshEntry = mMeshMap.find(meshFilepathHandle);
    if (meshEntry == mMeshMap.end())
        return mMeshes.Get(mFallbackMesh);

    if (not mMeshes.IsValid(meshEntry->second))
        return mMeshes.Get(mFallbackMesh);

    return mMeshes.Get(meshEntry->second);
}

const Spurv::Rendering::Internal::Material * Spurv::AssetManager::GetMaterial(MaterialFilepathHandle materialFilepathHandle) const
{
    if (not mMaterialFilepaths.IsValid(materialFilepathHandle))
        return mMaterials.Get(mFallbackMaterial);

    const auto materialEntry = mMaterialMap.find(materialFilepathHandle);
    if (materialEntry == mMaterialMap.end())
        return mMaterials.Get(mFallbackMaterial);

    if (not mMaterials.IsValid(materialEntry->second))
        return mMaterials.Get(mFallbackMaterial);

    return mMaterials.Get(materialEntry->second);
}

const Spurv::Rendering::Internal::Texture * Spurv::AssetManager::GetTexture(TextureFilepathHandle textureFilepathHandle) const
{
    if (not mTextureFilepaths.IsValid(textureFilepathHandle))
        return mTextures.Get(mFallbackTexture);

    const auto textureEntry = mTextureMap.find(textureFilepathHandle);
    if (textureEntry == mTextureMap.end())
        return mTextures.Get(mFallbackTexture);

    if (not mTextures.IsValid(textureEntry->second))
        return mTextures.Get(mFallbackTexture);

    return mTextures.Get(textureEntry->second);
}

const Spurv::Rendering::Internal::Shader * Spurv::AssetManager::GetShader(int index) const
{
    if (index < 0 or index >= static_cast<int>(mShaders.size()))
        return &mShaders[0];

    return &mShaders[index];
}

const Spurv::SoundData* Spurv::AssetManager::GetSound(SoundFilepathHandle soundFilepathHandle) const
{
    if (not mSoundFilepaths.IsValid(soundFilepathHandle))
        return nullptr;

    const auto soundEntry = mSoundMap.find(soundFilepathHandle);
    if (soundEntry == mSoundMap.end())
        return nullptr;

    if (not mSounds.IsValid(soundEntry->second))
        return nullptr;

    return mSounds.Get(soundEntry->second);
}

const Spurv::Rendering::Internal::Texture* Spurv::AssetManager::GetTexture(TextureFilepathHandle handle, Rendering::Internal::TextureType type) const
{
if (type == Rendering::Internal::TextureType::Albedo)
    return GetTexture(handle);

    if (mTextureFilepaths.IsValid(handle))
    {
        const auto entry = mTextureMap.find(handle);
        if (entry != mTextureMap.end() and mTextures.IsValid(entry->second))
            return mTextures.Get(entry->second);
    }

    switch (type)
    {
    case Rendering::Internal::TextureType::Specular: return mTextures.Get(mFallbackSpecTexture);
    case Rendering::Internal::TextureType::Emissive: return mTextures.Get(mFallbackEmissiveTexture);
    case Rendering::Internal::TextureType::Normal: return mTextures.Get(mFallbackNormalTexture);
    case Rendering::Internal::TextureType::Albedo:
    case Rendering::Internal::TextureType::Count: break;
    }
    return mTextures.Get(mFallbackTexture);
}


int Spurv::AssetManager::GetShaderIndex(const std::string &shaderName) const
{
    if (shaderName.empty())
    {
        LOG(Shader, LogLevel::Error, "Missing shader name");
        return -1;
    }

    const auto shaderEntry = mShaderMap.find(shaderName);
    if (shaderEntry == mShaderMap.end())
    {
        LOG(Shader, LogLevel::Error, "No shader with name '{}' was found", shaderName);
        return -1;
    }

    return shaderEntry->second;
}


std::string Spurv::AssetManager::GetMeshName(MeshFilepathHandle meshFilepathHandle) const
{
    if (not mMeshFilepaths.IsValid(meshFilepathHandle))
    {
        LOG(Mesh, LogLevel::Warning, "Mesh invalid");
        return "";
    }

    return *mMeshFilepaths.Get(meshFilepathHandle);
}


std::string Spurv::AssetManager::GetMaterialName(MaterialFilepathHandle materialFilepathHandle) const
{
    if (not mMaterialFilepaths.IsValid(materialFilepathHandle))
    {
        LOG(Material, LogLevel::Warning, "Material invalid");
        return "";
    }

    return *mMaterialFilepaths.Get(materialFilepathHandle);
}

std::string Spurv::AssetManager::GetShaderName(int index) const
{
    if (index == -1)
    {
        LOG(Shader, LogLevel::Warning, "No shader with index -1");
        return "";
    }

    for (const auto& [shaderName, shaderIndex] : mShaderMap)
    {
        if (shaderIndex == index)
        {
            return shaderName;
        }
    }

    LOG(Shader, LogLevel::Warning, "No shader with index '{}' was found", index);
    return "";
}

std::string Spurv::AssetManager::GetTextureName(TextureFilepathHandle textureFilepathHandle) const
{
    if (not mTextureFilepaths.IsValid(textureFilepathHandle))
    {
        LOG(Texture, LogLevel::Warning, "Texture invalid");
        return "";
    }

    return *mTextureFilepaths.Get(textureFilepathHandle);
}

std::string Spurv::AssetManager::GetSoundName(SoundFilepathHandle soundFilepathHandle) const
{
    if (not mSoundFilepaths.IsValid(soundFilepathHandle))
    {
        LOG(Texture, LogLevel::Warning, "Sound invalid");
        return "";
    }

    return *mSoundFilepaths.Get(soundFilepathHandle);
}


Spurv::Internal::Handle<std::string> Spurv::AssetManager::RegisterFilepath( const std::string &filepath,
                                                                            Internal::Pool<std::string> &filepathPool,
                                                                    std::unordered_map<std::string, Internal::Handle<std::string>> &filepathMap)
{
    auto filepathEntry = filepathMap.find(filepath);
    if (filepathEntry != filepathMap.end())
        return filepathEntry->second;

    Internal::Handle<std::string> filepathHandle = filepathPool.Add(std::string(filepath));
    filepathMap.emplace(filepath, filepathHandle);

    return filepathHandle;
}

bool Spurv::AssetManager::UnregisterFilepath(Internal::Handle<std::string> filepathHandle,
                                             Internal::Pool<std::string> &filepathPool,
                                             std::unordered_map<std::string, Internal::Handle<std::string>> &filepathMap)
{
    if (not filepathPool.IsValid(filepathHandle))
        return false;

    std::string filepath = *filepathPool.Get(filepathHandle);

    filepathMap.erase(filepath);
    filepathPool.Remove(filepathHandle);
    return true;
}


void Spurv::AssetManager::SetupFallbacks()
{
    TextureFallback();
    MeshFallback();
    MaterialFallback();
}


void Spurv::AssetManager::TextureFallback()
{
    constexpr int size = 128;
    unsigned char pixels[size * size * 4];

    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            const bool magenta = ((x / 2) + (y / 2)) % 2 == 0;
            unsigned char* pixel = pixels + (y * size + x) * 4;


            if (magenta)
                pixel[0] = 255;
            else
                pixel[0] = 0;

            pixel[1] = 0;

            if (magenta)
                pixel[2] = 255;
            else
                pixel[2] = 0;

            pixel[3] = 255;
        }
    }

    mTextures.Add(Rendering::Internal::Texture(size, size, pixels));

    unsigned char whitePixel[4] = { 255, 255, 255, 255 };
    TextureHandle whiteTexture = mTextures.Add(Rendering::Internal::Texture(1, 1, whitePixel));

    TextureFilepathHandle whiteTextureFilepathHandle = RegisterFilepath("engine:WhiteTexture", mTextureFilepaths, mTextureFilepathMap);
    mTextureMap.emplace(whiteTextureFilepathHandle, whiteTexture);


    std::array<unsigned char, 4> emissivePixel = Rendering::Internal::GetTextureTypeDefault(Rendering::Internal::TextureType::Emissive);
    TextureHandle emissiveTexture = mTextures.Add(Rendering::Internal::Texture(1, 1, emissivePixel.data()));

    TextureFilepathHandle emissiveFilepath = RegisterFilepath("engine:BlankEmissiveTexture", mTextureFilepaths, mTextureFilepathMap);
    mTextureMap.emplace(emissiveFilepath, emissiveTexture);


    std::array<unsigned char, 4> normalPixel = Rendering::Internal::GetTextureTypeDefault(Rendering::Internal::TextureType::Normal);
    TextureHandle normalTexture = mTextures.Add(Rendering::Internal::Texture(1, 1, normalPixel.data()));

    TextureFilepathHandle normalFilepath = RegisterFilepath("engine:FallbackNormalTexture", mTextureFilepaths, mTextureFilepathMap);
    mTextureMap.emplace(normalFilepath, normalTexture);
}

void Spurv::AssetManager::MeshFallback()
{
    CreateMesh(Rendering::Internal::MakeCube());
    CreateMesh(Rendering::Internal::MakeSphere());
    CreateMesh(Rendering::Internal::MakePlane());
    CreateMesh(Rendering::Internal::MakePyramid());
}

void Spurv::AssetManager::MaterialFallback()
{
    mMaterials.Add(Rendering::Internal::Material(GetShaderIndex("Basic"), {}));
}