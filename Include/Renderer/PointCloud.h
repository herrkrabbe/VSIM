//
// Created by mhalden on 06/09/2026.
//

#ifndef SPURV_POINTCLOUD_H
#define SPURV_POINTCLOUD_H
#include <glm/vec3.hpp>


namespace Spurv::Rendering::Internal
{

class PointCloud
{
private:
    unsigned int VertexArray = 0;
    unsigned int VertexBuffer = 0;
    int PointCount = 0;
    int ShaderIndex = -1;
public:
    explicit PointCloud(std::vector<glm::vec3>& points, int pointCloudShaderIndex);
    ~PointCloud();

    PointCloud(const PointCloud&) = delete;
    PointCloud& operator=(const PointCloud&) = delete;
    PointCloud(PointCloud&& other) noexcept;
    PointCloud& operator=(PointCloud&& other) noexcept;

    void bind() const;
    void draw() const;
    bool isValid() const { return VertexArray != 0; };

    int GetShaderIndex() const { return ShaderIndex; };
    int GetPointCount() const { return PointCount; };

private:
    void reset() noexcept;
};

}
#endif //SPURV_POINTCLOUD_H
