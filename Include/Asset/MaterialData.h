//
// Created by mhalden on 11/10/2026.
//

#ifndef SPURV_MATERIALDATA_H
#define SPURV_MATERIALDATA_H


#include <optional>
#include <string>
#include <glm/vec3.hpp>

namespace Spurv::Rendering::Internal
{

struct MaterialData
{
    std::string ShaderName;
    std::string AlbedoTexture;
    glm::vec3 Colour = glm::vec3(1.0f);
};


std::optional<MaterialData> LoadMaterialFile( const std::string &filePath );
bool SaveMaterialFile( const MaterialData &material, const std::string &filePath );

}


#endif //SPURV_MATERIALDATA_H
