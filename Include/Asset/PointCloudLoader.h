//
// Created by mhalden on 06/09/2026.
//

#ifndef SPURV_POINTCLOUDLOADER_H
#define SPURV_POINTCLOUDLOADER_H

#include <optional>
#include <string>
#include <vector>
#include <glm/vec3.hpp>
#include <ECS/Components/Terrain/CTriangleTerrain.h>

namespace Spurv
{
std::vector<glm::vec3> LoadPointsFile(std::string const& path, glm::vec3 scale = {1.f, 1.f, 1.f});

std::vector<glm::vec3> LoadPointsBinaries(const std::string& path);

Components::CTriangleTerrain LoadTriangleTerrainFromPoints(std::string const & path);

Components::CTriangleTerrain LoadTriangleTerrainFromPointCloud(std::vector<glm::vec3> cloud, bool adjustHeight = 0, float maxHeight = 20);
}


#endif //SPURV_POINTCLOUDLOADER_H
