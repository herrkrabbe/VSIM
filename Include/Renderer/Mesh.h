//
// Created by mhalden on 30/08/2026.
//

#ifndef SPURV_MESH_H
#define SPURV_MESH_H
#include <vector>

#include "Vertex.h"
#include <Asset/MeshData.h>


namespace Spurv::Rendering::Internal
{


class Mesh
{
private:
    unsigned int VertexArray = 0;
    unsigned int VertexBuffer = 0;
    unsigned int IndexBuffer = 0;
    unsigned int InstanceBuffer = 0;
    int IndexCount = 0;

    glm::vec3 BoundingSphereCenter = glm::vec3(0.0f, 0.0f, 0.0f);
    float BoundingSphereRadius = 0.0f;

public:
    Mesh(const Spurv::Rendering::Internal::MeshData& data);
    Mesh(const std::vector<Internal::Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void bind() const;
    void draw() const;
    bool isValid() const { return VertexArray != 0; }

    void uploadInstances(const std::vector<glm::mat4>& matrices) const;
    void drawInstanced(int count) const;

    int GetIndexCount() const { return IndexCount; }
    glm::vec3 GetBoundingSphereCenter() const { return BoundingSphereCenter; }
    float GetBoundingSphereRadius() const { return BoundingSphereRadius; }
private:
    void reset() noexcept;
    void upload(const std::vector<Internal::Vertex> &vertices, const std::vector<unsigned> &indices);
};

}
#endif //SPURV_MESH_H
