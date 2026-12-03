#ifndef CMESH_H
#define CMESH_H

#include <Asset/AssetHandle.h>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{

struct CMesh
{
    MeshFilepathHandle mMeshFilepathHandle{};
    MaterialFilepathHandle mMaterialFilepathHandle{};
};

}


#endif //CMESH_H
