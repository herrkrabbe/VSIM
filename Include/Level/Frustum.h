//
// Created by marti on 10/09/2026.
//

#ifndef SPURV_FRUSTUM_H
#define SPURV_FRUSTUM_H


#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <glm/fwd.hpp>
#include <array>

namespace Spurv::Internal
{
struct Plane
{
    glm::vec3 Normal = glm::vec3(0.0f, 1.0f, 0.0f);
    float Offset = 0.0f;

    inline float Distance(const glm::vec3& point) const
    {
        return glm::dot(Normal, point) + Offset;
    }
};


struct Frustum
{
    explicit Frustum(const glm::mat4& viewProjection);
    bool IsSphereInFrustum(const glm::vec3& center, float radius) const;
    bool IsBoxInFrustum(const glm::vec3& centre, float halfSize) const;

    enum Side {Left, Right, Bottom, Top, Near, Far};
    std::array<Plane, 6> planes;
};
}
#endif //SPURV_FRUSTUM_H
