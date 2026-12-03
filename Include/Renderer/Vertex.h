#pragma once

#include <glm/glm.hpp>


namespace Spurv::Rendering::Internal
{
struct Vertex
{
public:
	glm::vec3 Position{0.f};
	glm::vec3 Normal{0.f};
	glm::vec2 TexCoords{1.1f};

public:
	Vertex() = default;
    Vertex(const glm::vec3& inPosition,
        const glm::vec3& inNormal = glm::vec3(0.0f),
        const glm::vec2& inTexCoords = glm::vec2(1.1f));
};
}