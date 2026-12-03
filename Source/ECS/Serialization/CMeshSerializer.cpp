//
// Created by marti on 28/10/2026.
//

#include <ECS/Serialization/CMeshSerializer.h>
#include <ECS/Components/Rendering/CMesh.h>

#include "Asset/AssetManager.h"
#include "Core/Log.h"

Spurv::CMeshSerializer::CMeshSerializer(AssetManager &assetManager)
    :   Spurv::AbstractComponentSerializer("CMesh"),
        mAssetManager(assetManager)
{
}



void Spurv::CMeshSerializer::AfterSerialization(nlohmann::json &json)
{
    AbstractComponentSerializer::AfterSerialization(json);

    json["Meshes"] = mMeshList;
    json["Materials"] = mMaterialList;

    mMeshList = nlohmann::json::array();
    mMaterialList = nlohmann::json::array();

    mMeshIndices.clear();
    mMaterialIndices.clear();
}

void Spurv::CMeshSerializer::BeforeDeserialization(const nlohmann::json &json)
{
    AbstractComponentSerializer::BeforeDeserialization(json);

    mLoadedMeshes.clear();
    mLoadedMaterials.clear();

    if (not json.contains("Meshes") or not json.contains("Materials"))
        return;


    for(const auto& mesh : json["Meshes"])
        mLoadedMeshes.push_back(mAssetManager.LoadMesh(mesh));

    for(const auto& material : json["Materials"])
        mLoadedMaterials.push_back(mAssetManager.LoadMaterial(material));

}



nlohmann::json Spurv::CMeshSerializer::WriteJsonFromRegistry(const entt::registry &reg, const entt::entity &entity)
{
    const Components::CMesh* meshComponent = reg.try_get<Components::CMesh>(entity);
    if (not meshComponent)
        return nlohmann::json::object();

    if (not mMeshIndices.contains(meshComponent->mMeshFilepathHandle))
    {
        mMeshList.push_back(mAssetManager.GetMeshName(meshComponent->mMeshFilepathHandle));
        mMeshIndices.emplace(meshComponent->mMeshFilepathHandle, mMeshList.size() - 1);
    }
    if (not mMaterialIndices.contains(meshComponent->mMaterialFilepathHandle))
    {
        mMaterialList.push_back(mAssetManager.SaveMaterial(meshComponent->mMaterialFilepathHandle,mAssetManager.GetMaterialName(meshComponent->mMaterialFilepathHandle)));
        mMaterialIndices.emplace(meshComponent->mMaterialFilepathHandle, mMaterialList.size() - 1);
    }

    nlohmann::json json;
    json["mesh"] = mMeshIndices[meshComponent->mMeshFilepathHandle];
    json["material"] = mMaterialIndices[meshComponent->mMaterialFilepathHandle];
    return json;
}



void Spurv::CMeshSerializer::WriteRegistryFromJson(entt::registry &reg, entt::entity &entity,
    const nlohmann::json &json)
{
    int meshIndex = json.value("mesh", -1);
    int materialIndex = json.value("material", -1);

    MeshFilepathHandle meshFilepathHandle{};
    MaterialFilepathHandle materialFilepathHandle{};

    if (meshIndex >= static_cast<int>(mLoadedMeshes.size()) or meshIndex < 0)
        LOG(Deserialize, LogLevel::Error, "Mesh index {} is out of bounds", meshIndex);
    else
        meshFilepathHandle = mLoadedMeshes[meshIndex];

    if (materialIndex >= static_cast<int>(mLoadedMaterials.size()) or materialIndex < 0)
        LOG(Deserialize, LogLevel::Error, "Material index {} is out of bounds", materialIndex);
    else
        materialFilepathHandle = mLoadedMaterials[materialIndex];

    reg.emplace<Components::CMesh>(entity, meshFilepathHandle, materialFilepathHandle);
}
