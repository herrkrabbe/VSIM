//
// Created by marti on 28/10/2026.
//

#ifndef SPURV_CMESHSERIALIZER_H
#define SPURV_CMESHSERIALIZER_H


#include <ECS/Serialization/AbstractComponentSerializer.h>
#include <unordered_map>
#include <Asset/AssetHandle.h>
#include <vector>

namespace Spurv
{

class AssetManager;



class CMeshSerializer: public Spurv::AbstractComponentSerializer
{
public:
    CMeshSerializer(AssetManager& assetManager);


    void AfterSerialization(nlohmann::json &json) override;
    void BeforeDeserialization(const nlohmann::json &json) override;

protected:
    nlohmann::json WriteJsonFromRegistry(const entt::registry &reg, const entt::entity &entity) override;
    void WriteRegistryFromJson(entt::registry &reg, entt::entity &entity, const nlohmann::json &json) override;


private:
    AssetManager& mAssetManager;


    nlohmann::json mMeshList = nlohmann::json::array();
    nlohmann::json mMaterialList = nlohmann::json::array();

    std::vector<MeshFilepathHandle> mLoadedMeshes;
    std::vector<MaterialFilepathHandle> mLoadedMaterials;

    std::unordered_map<MeshFilepathHandle, int> mMeshIndices;
    std::unordered_map<MaterialFilepathHandle, int> mMaterialIndices;
};

}


#endif //SPURV_CMESHSERIALIZER_H
