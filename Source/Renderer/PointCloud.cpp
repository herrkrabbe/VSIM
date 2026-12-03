//
// Created by mhalden on 06/09/2026.
//

#include <Renderer/PointCloud.h>

#include <glm/common.hpp>
#include <Core/Log.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>


Spurv::Rendering::Internal::PointCloud::PointCloud(std::vector<glm::vec3>& points, int pointCloudShaderIndex)
    : PointCount(static_cast<int>(points.size())), ShaderIndex(pointCloudShaderIndex)
{
    const float StartLoading = static_cast<float>(glfwGetTime());

    if (points.empty())
    {
        LOG(PointCloud, LogLevel::Warning, "Failed to initialize PointCloud with no points");
        return;
    }

    glGenVertexArrays(1, &VertexArray);
    glGenBuffers(1, &VertexBuffer);

    glBindVertexArray(VertexArray);

    glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(glm::vec3), points.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    const float LoadFinished = static_cast<float>(glfwGetTime());
    const float LoadingTime = (LoadFinished - StartLoading) * 1000.f;

    LOG(PointCloud, LogLevel::Info, "Uploaded {} points, {:.2f} MB  -  {:.4f}ms to upload",
        PointCount,
        static_cast<double>(points.size() * sizeof(glm::vec3)) / 1e6,
        LoadingTime);
}

Spurv::Rendering::Internal::PointCloud::~PointCloud()
{
    glDeleteVertexArrays(1, &VertexArray);
    glDeleteBuffers(1, &VertexBuffer);
}

Spurv::Rendering::Internal::PointCloud::PointCloud(PointCloud &&other) noexcept
    : VertexArray(other.VertexArray), VertexBuffer(other.VertexBuffer), PointCount(other.PointCount),
    ShaderIndex(other.ShaderIndex)
{
    other.VertexArray = 0;
    other.VertexBuffer = 0;
    other.PointCount = 0;
    other.ShaderIndex = -1;
}

Spurv::Rendering::Internal::PointCloud& Spurv::Rendering::Internal::PointCloud::operator=(PointCloud &&other) noexcept
{
    if (this != &other)
    {
        reset();
        VertexArray = other.VertexArray;
        VertexBuffer = other.VertexBuffer;
        PointCount = other.PointCount;
        ShaderIndex = other.ShaderIndex;

        other.VertexArray = 0;
        other.VertexBuffer = 0;
        other.PointCount = 0;
        other.ShaderIndex = -1;
    }
    return *this;
}

void Spurv::Rendering::Internal::PointCloud::bind() const
{
    glBindVertexArray(VertexArray);
}

void Spurv::Rendering::Internal::PointCloud::draw() const
{
    glDrawArrays(GL_POINTS, 0, PointCount);
}

void Spurv::Rendering::Internal::PointCloud::reset() noexcept
{
    glDeleteVertexArrays(1, &VertexArray);
    glDeleteBuffers(1, &VertexBuffer);

    VertexArray = 0;
    VertexBuffer = 0;
    PointCount = 0;
    ShaderIndex = -1;
}
