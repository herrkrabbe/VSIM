//
// Created by mhalden on 31/08/2026.
//

#include <Asset/MeshData.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <numbers>
#include <GLFW/glfw3.h>
#include <Core/Log.h>

std::optional<Spurv::Rendering::Internal::MeshData> Spurv::Rendering::Internal::LoadObj(const std::string &path)
{
    const float StartLoading = static_cast<float>(glfwGetTime());

    std::fstream file(path);

    if (not file.is_open())
    {
        bool loadedWrongFile = LoadedWrongFileLog(std::string_view("Obj Loader"),path, {".obj"});
        if (loadedWrongFile)
            return std::nullopt;
    }

    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> texCoords;
    std::vector<glm::vec3> normals;

    Spurv::Rendering::Internal::MeshData data;
    std::pmr::unordered_map<std::string, unsigned int> seenCorners;

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream stream(line);
        std::string prefix;
        stream >> prefix;



        // Vertex position
        if (prefix == "v")
        {
            glm::vec3 position(0.0f);
            stream >> position.x >> position.y >> position.z;
            positions.push_back(position);
        }

        // UV coordinate for the vertex
        else if (prefix == "vt")
        {
            glm::vec2 uv(0.0f);
            stream >> uv.x >> uv.y;
            texCoords.push_back(uv);
        }

        // Normals for vertex
        else if (prefix == "vn")
        {
            glm::vec3 normal(0.0f);
            stream >> normal.x >> normal.y >> normal.z;
            normals.push_back(normal);
        }

        else if (prefix == "f")
        {
            std::vector<unsigned int > cornerIndices;
            std::string corner;

            while (stream >> corner)
            {
                const auto found = seenCorners.find(corner);
                if (found != seenCorners.end())
                {
                    cornerIndices.push_back(found->second);
                    continue;
                }

                int positionIndex = 0;
                int texCoordIndex = 0;
                int normalIndex = 0;

                std::istringstream cornerStream(corner);
                std::string part;

                if (std::getline(cornerStream, part, '/') and not part.empty())
                    positionIndex = std::stoi(part);
                if (std::getline(cornerStream, part, '/') and not part.empty())
                    texCoordIndex = std::stoi(part);
                if (std::getline(cornerStream, part, '/') and not part.empty())
                    normalIndex = std::stoi(part);

                if (positionIndex <= 0 or positionIndex > static_cast<int>(positions.size()))
                    continue;

                Vertex vertex(positions[positionIndex - 1]);

                if (normalIndex > 0 and normalIndex <= static_cast<int>(normals.size()))
                    vertex.Normal = normals[normalIndex - 1];
                if (texCoordIndex > 0 and texCoordIndex <=  static_cast<int>(texCoords.size()))
                    vertex.TexCoords = texCoords[texCoordIndex - 1];

                const unsigned int newIndex = static_cast<unsigned int>(data.Vertices.size());
                data.Vertices.push_back(vertex);
                seenCorners[corner] = newIndex;
                cornerIndices.push_back(newIndex);
            }

            for (size_t i = 1; i + 1 < cornerIndices.size(); i++)
            {
                data.Indices.push_back(cornerIndices[0]);
                data.Indices.push_back(cornerIndices[i]);
                data.Indices.push_back(cornerIndices[i + 1]);
            }
        }
    }

    if (data.Vertices.empty() or data.Indices.empty())
    {
        LOG(ObjLoader, LogLevel::Warning, "No geometry in obj file {}", path);
        return std::nullopt;
    }

    data.Name = std::filesystem::path(path).string();

    const float LoadFinished = static_cast<float>(glfwGetTime());
    const float LoadingTime = (LoadFinished - StartLoading) * 1000.f;

    LOG(ObjLoader, LogLevel::Info, "Loaded {}: {} vertices, {} indices  -  {:.4f}ms to load",
        std::filesystem::path(path).filename().string(), data.Vertices.size(), data.Indices.size(), LoadingTime);
    return data;
}




void Spurv::Rendering::Internal::CalculateNormals(Rendering::Internal::MeshData &data)
{
	for (auto& vertex : data.Vertices)
	{
		vertex.Normal = glm::vec3(0.0f);
	}

	for (size_t i = 0; i + 2 < data.Indices.size(); i += 3)
	{
		Rendering::Internal::Vertex& a = data.Vertices[data.Indices[i]];
		Rendering::Internal::Vertex& b = data.Vertices[data.Indices[i + 1]];
		Rendering::Internal::Vertex& c = data.Vertices[data.Indices[i + 2]];

		const glm::vec3 faceNormal = glm::normalize(
			glm::cross(b.Position - a.Position, c.Position - a.Position));

		a.Normal += faceNormal;
		b.Normal += faceNormal;
		c.Normal += faceNormal;
	}

	for (auto& vertex : data.Vertices)
	{
		vertex.Normal = glm::normalize(vertex.Normal);
	}
}


Spurv::Rendering::Internal::MeshData Spurv::Rendering::Internal::MakeCube()
{
    Rendering::Internal::MeshData data;

    data.Vertices =
    {
        // Front
        {{-0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.f, 0.f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.f, 0.f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.f, 1.f}},
        {{-0.5f,  0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.f, 1.f}},
        // Back
        {{ 0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.f, 0.f}},
        {{-0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.f, 0.f}},
        {{-0.5f,  0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.f, 1.f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.f, 1.f}},

        // Bottom
        {{-0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.f, 0.f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.f, 0.f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.f, 1.f}},
        {{-0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.f, 1.f}},
        // Top
        {{-0.5f,  0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.f, 0.f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.f, 0.f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.f, 1.f}},
        {{-0.5f,  0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.f, 1.f}},

        // Left
        {{-0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.f, 0.f}},
        {{-0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.f, 0.f}},
        {{-0.5f,  0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.f, 1.f}},
        {{-0.5f,  0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.f, 1.f}},
        // Right
        {{ 0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.f, 0.f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.f, 0.f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.f, 1.f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.f, 1.f}}
    };

    data.Indices = {
        // Front
        0, 1, 2,  2, 3, 0,
        // Back
        4, 5, 6,  6, 7, 4,

        // Bottom
        8, 9, 10,  10, 11, 8,
        // Top
        12, 13, 14,  14, 15, 12,

        // Left
        16, 17, 18,  18, 19, 16,
        // Right
        20, 21, 22,  22, 23, 20,
    };

    data.Name = "engine:Cube";

    CalculateNormals(data);

    return data;
}

Spurv::Rendering::Internal::MeshData Spurv::Rendering::Internal::MakeSphere(const int verticalGrids, const int horizontalGrids)
{
    Rendering::Internal::MeshData data;

    for (int i = 0; i <= verticalGrids; i++)
    {
        for (int j = 0; j <= horizontalGrids; j++)
        {
            double AngleFromPole = std::numbers::pi * static_cast<double>(i) / static_cast<double>(verticalGrids);
            double AngleAroundPole = 2 * std::numbers::pi * static_cast<double>(j) / static_cast<double>(horizontalGrids);

            // AngleFromPole = AFP
            double sinAFP = std::sin(AngleFromPole);
            double cosAFP = std::cos(AngleFromPole);

            // AngleAroundPole = AAP
            double sinAAP = std::sin(AngleAroundPole);
            double cosAAP = std::cos(AngleAroundPole);

            const glm::vec3 direction(sinAFP * cosAAP, cosAFP, sinAFP * sinAAP);


            data.Vertices.emplace_back(0.5f * direction,
                direction,
                glm::vec2(static_cast<float>(j) / horizontalGrids, static_cast<float>(i) / verticalGrids));


            const int k1 = i * (horizontalGrids + 1) + j;
            const int k2 = k1 + horizontalGrids + 1;

            if (i == verticalGrids or j == horizontalGrids)
                continue;

            data.Indices.emplace_back(k1+1);
            data.Indices.emplace_back(k2);
            data.Indices.emplace_back(k1);

            data.Indices.emplace_back(k2+1);
            data.Indices.emplace_back(k2);
            data.Indices.emplace_back(k1+1);
        }
    }

    data.Name = "engine:Sphere";

    LOG(Loader, LogLevel::Info, "Made sphere-mesh: {} vertices, {} indices", data.Vertices.size(), data.Indices.size());
    return data;
}

Spurv::Rendering::Internal::MeshData Spurv::Rendering::Internal::MakePlane()
{
    Rendering::Internal::MeshData data;

    data.Vertices =
    {
        // Bottom
                    {{-0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.f, 0.f}},
                    {{ 0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.f, 0.f}},
                    {{ 0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.f, 1.f}},
                    {{-0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.f, 1.f}}
    };

    data.Indices =
    {
        0, 1, 2,  2, 3, 0
    };

    data.Name = "engine:Plane";

    CalculateNormals(data);

    return data;
}

Spurv::Rendering::Internal::MeshData Spurv::Rendering::Internal::MakePyramid()
{
    MeshData data;

    data.Vertices =
    {
        // Bottom
        {{-0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.0f, 1.0f}},

        // Front
        {{-0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.0f, 0.0f}},
        {{ 0.0f,  0.5f,  0.0f}, {0.f, 0.f, 0.f},{0.5f, 1.0f}},
        // Back
        {{ 0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.0f, 0.0f}},
        {{ 0.0f,  0.5f,  0.0f}, {0.f, 0.f, 0.f},{0.5f, 1.0f}},
        // Left
        {{-0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{0.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{1.0f, 0.0f}},
        {{ 0.0f,  0.5f,  0.0f}, {0.f, 0.f, 0.f},{0.5f, 1.0f}},
        // Right
        {{ 0.5f, -0.5f,  0.5f}, {0.f, 0.f, 0.f},{0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.f, 0.f, 0.f},{1.0f, 0.0f}},
        {{ 0.0f,  0.5f,  0.0f}, {0.f, 0.f, 0.f},{0.5f, 1.0f}}
    };

    data.Indices =
    {
        0, 1, 2,  2, 3, 0,

        4, 5, 6,
        7, 8, 9,
        10, 11 ,12,
        13, 14, 15
    };

    data.Name = "engine:Pyramid";

    CalculateNormals(data);

    return data;
}
