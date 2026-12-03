//
// Created by mhalden on 06/09/2026.
//

#include <Asset/PointCloudLoader.h>

#include <filesystem>
#include <fstream>
#include <GLFW/glfw3.h>

#include "Core/Log.h"
#include <cmath>
#include <utility>
#include <vector>

std::vector<glm::vec3> Spurv::LoadPointsFile(std::string const& path, glm::vec3 scale)
{
	std::ifstream fileIn(path, std::ios::in);
	if (!fileIn.is_open())
	{
		LOG(PointCloudLoading, LogLevel::Fatal, "ERROR: Could not load mesh!\nCould not open file for reading: {}", path.c_str());
	}
	std::vector<glm::vec3> vertices{};
	std::string oneLine{};
	std::string oneWord{};
	std::vector<glm::vec3> tempVertices{};

	glm::vec3 minimum{};
	glm::vec3 maximum{};
	bool first{ true };

	unsigned int temp_index{ 0 };

	float sumZ{};
	while (std::getline(fileIn, oneLine))
	{
		std::stringstream sStream{};
		sStream << oneLine;
		oneWord = "";

		glm::vec3 tempVertex{};
		sStream >> oneWord;
		tempVertex.x = std::stof(oneWord);
		sStream >> oneWord;
		tempVertex.y = std::stof(oneWord);
		sStream >> oneWord;
		tempVertex.z = std::stof(oneWord);

		sumZ+= tempVertex.z;

		tempVertices.push_back(tempVertex);

		if (first)
		{
			minimum = tempVertex;
			maximum = tempVertex;
			first = false;
		}
		else
		{
			if (tempVertex.x < minimum.x)
				minimum.x = tempVertex.x;
			if (tempVertex.y < minimum.y)
				minimum.y = tempVertex.y;
			if (tempVertex.z < minimum.z)
				minimum.z = tempVertex.z;

			if (tempVertex.x > maximum.x)
				maximum.x = tempVertex.x;
			if (tempVertex.y > maximum.y)
				maximum.y = tempVertex.y;
			if (tempVertex.z > maximum.z)
				maximum.z = tempVertex.z;
		}
	}

	float averageZ{(sumZ - minimum.z* (float)tempVertices.size())/ (float)tempVertices.size() };

	float x{};
	float y{};
	float z{};
	glm::vec3 tempVertex{};
	vertices.reserve(tempVertices.size());
	for (auto& e : tempVertices)
	{

		tempVertex = e - minimum;

		vertices.push_back({tempVertex.x*scale.x, (tempVertex.z-averageZ)*scale.y, tempVertex.y*scale.z});
	}

	fileIn.close();

	LOG(PointCloudLoading, LogLevel::Info, "pointcloud file {} made into a mesh!", path.c_str());
	return vertices;
}

std::vector<glm::vec3> Spurv::LoadPointsBinaries(const std::string &path)
{
    const float StartLoading = static_cast<float>(glfwGetTime());

    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (not file)
    {
        bool loadedWrongFile = LoadedWrongFileLog(std::string_view("Point Cloud Loader"),path, {".bin"});
        if (loadedWrongFile)
            return {};
    }

    const std::streamsize bytes = file.tellg();
    if (bytes <= 0 or bytes % sizeof(glm::vec3) != 0)
        return {};

    std::vector<glm::vec3> points(bytes / sizeof(glm::vec3));
    file.seekg(0);
    file.read(reinterpret_cast<char*>(points.data()), bytes);
    if (not file)
        return {};

    const float LoadFinished = static_cast<float>(glfwGetTime());
    const float LoadingTime = (LoadFinished - StartLoading) * 1000.f;

    LOG(Loader, Spurv::LogLevel::Info, "Loaded points from binary {}: {} amount of points  -  {:.2f} KB, {:.2f} MB  -  {:.4f}ms to load", std::filesystem::path(path).filename().string(),
    points.size(), bytes / 1024.0f, bytes / 1048576.0f, LoadingTime);
    return points;
}



Spurv::Components::CTriangleTerrain Spurv::LoadTriangleTerrainFromPoints(const std::string & path)
{
    auto const cloud = LoadPointsBinaries(path);
    auto terrain = LoadTriangleTerrainFromPointCloud(cloud);
    return terrain;
}

Spurv::Components::CTriangleTerrain Spurv::LoadTriangleTerrainFromPointCloud(std::vector<glm::vec3> cloud, bool adjustHeight, float maxHeight)
{
    LOG(TriangleTerrain, LogLevel::Info, "Starting on loading triangle terrain from point cloud");
    glm::vec3 minimum = cloud.at(0);
    glm::vec3 maximum = cloud.at(0);

    for(auto const & point : cloud)
    {
        if(point.x < minimum.x)
            minimum.x = point.x;
        if(point.y < minimum.y)
            minimum.y = point.y;
        if(point.z < minimum.z)
            minimum.z = point.z;

        if(point.x > maximum.x)
            maximum.x = point.x;
        if(point.y > maximum.y)
            maximum.y = point.y;
        if(point.z > maximum.z)
            maximum.z = point.z;
    }

    LOG(TriangleTerrain, LogLevel::Info, "Translating all points");
    //translate all points minX, minY, minZ towards 0, 0, 0
    for(auto & point : cloud)
    {
        point-=minimum;
    }
    maximum -= minimum;
    minimum.x = 0.f;
    minimum.y = 0.f;
    minimum.z = 0.f;

    //determine delta dimension of min and max X and Z.
    float deltaX = maximum.x;
    float deltaZ = maximum.z;
    if( std::abs(std::fmodf(deltaX, 1.0)) == 0)
    {
        deltaX+=1.f;
    }
    if( std::abs(std::fmodf(deltaZ, 1.0)) == 0)
    {
        deltaZ+=1.f;
    }

    //determine how many vertices to store in each of X and Z. 1 square unit to 1 vertex
    int const numVerticesX = static_cast<int const>(std::roundf(deltaX));
    int const numVerticesZ = static_cast<int const>(std::roundf(deltaZ));

    //pair<sum of points, number of points>
    std::vector<std::pair<float, int>> pointChunks = std::vector<std::pair<float, int>>(numVerticesX*numVerticesZ);
    std::pair<float, int> totalCounter = std::pair<float, int>(0.f, 0);

    LOG(TriangleTerrain, LogLevel::Info, "Creating chunks");
    //create chunks
    for(auto const & point : cloud)
    {
        totalCounter.first += point.y;
        ++totalCounter.second;

        int indexX = static_cast<int const>(std::floorf(point.x));
        int indexZ = static_cast<int const>(std::floorf(point.z));
		if(indexX == numVerticesX)
		{
			--indexX;
		}
		if (indexZ == numVerticesZ)
		{
			--indexZ;
		}
        int const index = indexX + indexZ*numVerticesX;
        pointChunks.at(index).first+=point.y;
        ++(pointChunks.at(index).second); //added paranthesis because i was unsure of behaviour without them
    }

    float const averageHeight = totalCounter.first / static_cast<float>(totalCounter.second);


    LOG(TriangleTerrain, LogLevel::Info, "Triangulate Y values of vertex");
    //triangulate Y value of vertex
    std::vector<float> heightValues = std::vector<float>(numVerticesX*numVerticesZ);
    for(size_t i = 0; i < pointChunks.size(); ++i)
    {
        auto & chunk = pointChunks.at(i);
        if(chunk.second == 0)
        {
            heightValues.at(i) = averageHeight;
            continue;
        }

        heightValues.at(i) = chunk.first / static_cast<float>(chunk.second);

    }

	if (adjustHeight)
	{
		auto minmaxElement = std::minmax_element(heightValues.begin(), heightValues.end());
		float minElement = *(minmaxElement.first);
		float maxElement = *(minmaxElement.second)-minElement;
		float ratio = 1;
		if (heightValues.size() > 1)
		{
			ratio = maxHeight / maxElement;
		}
		auto transformElements = [minElement, ratio](float& val) {
			val -= minElement;
			val *= ratio;
		};
		std::for_each(heightValues.begin(), heightValues.end(), transformElements);
	}

    //create triangle surface
    Components::CTriangleTerrain result = {numVerticesX, numVerticesZ, heightValues};

    //return triangle surface
    return result;
}
