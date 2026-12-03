//
// Created by mhalden on 30/08/2026.
//

#include <Renderer/Mesh.h>

#include <glad/gl.h>
#include <cstddef>
#include <Core/Log.h>
#include <glm/ext/quaternion_geometric.hpp>
#include <Asset/MeshData.h>

Spurv::Rendering::Internal::Mesh::Mesh(const Spurv::Rendering::Internal::MeshData& data)
    : IndexCount(static_cast<int>(data.Indices.size()))
{
    if (data.Vertices.empty() or data.Indices.empty())
    {
        LOG(Mesh, LogLevel::Warning, "Failed to initialize mesh with empty vertices or indices");
        return;
    }
    upload(data.Vertices, data.Indices);
}

Spurv::Rendering::Internal::Mesh::Mesh(const std::vector<Spurv::Rendering::Internal::Vertex> &vertices, const std::vector<unsigned> &indices)
    : IndexCount(static_cast<int>(indices.size()))
{
    if (vertices.empty() or indices.empty())
    {
        LOG(Mesh, LogLevel::Warning, "Failed to initialize mesh with empty vertices or indices");
        return;
    }

    upload(vertices, indices);
}


Spurv::Rendering::Internal::Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &VertexArray);
    glDeleteBuffers(1, &VertexBuffer);
    glDeleteBuffers(1, &IndexBuffer);
    glDeleteBuffers(1, &InstanceBuffer);
}


Spurv::Rendering::Internal::Mesh::Mesh(Mesh &&other) noexcept
: VertexArray(other.VertexArray), VertexBuffer(other.VertexBuffer),
IndexBuffer(other.IndexBuffer), InstanceBuffer(other.InstanceBuffer),
IndexCount(other.IndexCount), BoundingSphereCenter(other.BoundingSphereCenter), BoundingSphereRadius(other.BoundingSphereRadius)
{
    other.VertexArray = 0;
    other.VertexBuffer = 0;
    other.IndexBuffer = 0;
    other.InstanceBuffer = 0;
    other.IndexCount = 0;
    other.BoundingSphereCenter = glm::vec3(0.0f, 0.0f, 0.0f);
    other.BoundingSphereRadius = 0.0f;
}



Spurv::Rendering::Internal::Mesh & Spurv::Rendering::Internal::Mesh::operator=(Mesh &&other) noexcept
{
    if (this != &other)
    {
        reset();
        VertexArray = other.VertexArray;
        VertexBuffer = other.VertexBuffer;
        IndexBuffer = other.IndexBuffer;
        InstanceBuffer = other.InstanceBuffer;
        IndexCount = other.IndexCount;
        BoundingSphereCenter = other.BoundingSphereCenter;
        BoundingSphereRadius = other.BoundingSphereRadius;

        other.VertexArray = 0;
        other.VertexBuffer = 0;
        other.IndexBuffer = 0;
        other.InstanceBuffer = 0;
        other.IndexCount = 0;
        other.BoundingSphereCenter = glm::vec3(0.0f, 0.0f, 0.0f);
        other.BoundingSphereRadius = 0.0f;
    }
    return *this;
}

void Spurv::Rendering::Internal::Mesh::bind() const
{
    glBindVertexArray(VertexArray);
}


void Spurv::Rendering::Internal::Mesh::draw() const
{
    glDrawElements(GL_TRIANGLES, IndexCount, GL_UNSIGNED_INT, nullptr);
}

void Spurv::Rendering::Internal::Mesh::uploadInstances(const std::vector<glm::mat4> &matrices) const
{
    glBindBuffer(GL_ARRAY_BUFFER, InstanceBuffer);
    glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_DYNAMIC_DRAW);
}

void Spurv::Rendering::Internal::Mesh::drawInstanced(int count) const
{
    glDrawElementsInstanced(GL_TRIANGLES, IndexCount, GL_UNSIGNED_INT, nullptr, count);
}


void Spurv::Rendering::Internal::Mesh::reset() noexcept
{
    glDeleteVertexArrays(1, &VertexArray);
    glDeleteBuffers(1, &VertexBuffer);
    glDeleteBuffers(1, &IndexBuffer);
    glDeleteBuffers(1, &InstanceBuffer);

    VertexArray = 0;
    VertexBuffer = 0;
    IndexBuffer = 0;
    InstanceBuffer = 0;
    IndexCount = 0;
    BoundingSphereCenter = glm::vec3(0.0f, 0.0f, 0.0f);
    BoundingSphereRadius = 0.0f;
}

void Spurv::Rendering::Internal::Mesh::upload(const std::vector<Spurv::Rendering::Internal::Vertex> &vertices, const std::vector<unsigned> &indices)
{
    if (vertices.empty() or indices.empty())
        return;

    glm::vec3 minVertexPos = vertices[0].Position;
    glm::vec3 maxVertexPos = vertices[0].Position;
    for (Internal::Vertex vertex : vertices)
    {
        minVertexPos = min(minVertexPos, vertex.Position);
        maxVertexPos = max(maxVertexPos, vertex.Position);
    }
    BoundingSphereCenter = (minVertexPos + maxVertexPos).operator*=(0.5);
    BoundingSphereRadius = glm::distance(minVertexPos, maxVertexPos) / 2;
    LOG(Mesh, Spurv::LogLevel::Info, "Bounding sphere: center: ({},{},{})  -  radius: ({:.3f})", BoundingSphereCenter.x, BoundingSphereCenter.y, BoundingSphereCenter.z, BoundingSphereRadius);

    glGenVertexArrays(1, &VertexArray);
    glGenBuffers(1, &VertexBuffer);
    glGenBuffers(1, &IndexBuffer);
    glGenBuffers(1, &InstanceBuffer);

    glBindVertexArray(VertexArray);

    glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Internal::Vertex), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBuffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);



    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Internal::Vertex), nullptr);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Internal::Vertex), reinterpret_cast<void*>(offsetof(Vertex, Normal)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Internal::Vertex), reinterpret_cast<void*>(offsetof(Vertex, TexCoords)));
    glEnableVertexAttribArray(2);


    glBindBuffer(GL_ARRAY_BUFFER, InstanceBuffer);
    for (int i = 0; i < 4 /*4 possible floats a input can have per vertex in shaders*/; i++)
    {
        glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE,
            sizeof(glm::mat4),
            reinterpret_cast<void*>(i * sizeof(glm::vec4)));
        glEnableVertexAttribArray(3 + i);
        glVertexAttribDivisor(3 + i, 1);
    }



    glBindVertexArray(0);
}
