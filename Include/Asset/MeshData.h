//
// Created by mhalden on 31/08/2026.
//

#ifndef SPURV_MESHDATA_H
#define SPURV_MESHDATA_H
#include <optional>
#include <string>
#include <vector>

#include <Renderer/Vertex.h>
namespace Spurv::Rendering::Internal
{

struct MeshData
{
    std::vector<Spurv::Rendering::Internal::Vertex> Vertices;
    std::vector<unsigned int> Indices;
    std::string Name;
};

std::optional<MeshData> LoadObj(const std::string& path);



void CalculateNormals(MeshData& data);
MeshData MakeCube();

/**
 * Uses inputs to create a sphere
 * @param verticalGrids Amount of line/grids from south to north pole
 * @param horizontalGrids Amount of line/grids around equator
 * @return
 */
MeshData MakeSphere(const int verticalGrids = 11, const int horizontalGrids = 15);
MeshData MakePlane();
MeshData MakePyramid();

}
#endif //SPURV_MESHDATA_H
