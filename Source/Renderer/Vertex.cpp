#include <Renderer/Vertex.h>
Spurv::Rendering::Internal::Vertex::Vertex(const glm::vec3& inPosition, const glm::vec3& inNormal, const glm::vec2& inTexCoords)
{
    Position = inPosition;
    Normal = inNormal;
    TexCoords = inTexCoords;
}
