//
// Created by marti on 10/09/2026.
//

#include <Level/Frustum.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_access.hpp>

Spurv::Internal::Frustum::Frustum(const glm::mat4 &viewProjection)
{
    const glm::vec4 rowThree = glm::row(viewProjection, 3);
    for (int planeIndex = 0; planeIndex < static_cast<int>(planes.size()); planeIndex++)
    {
        glm::vec4 combinedRow;
        if (planeIndex % 2 == 0)
            combinedRow = rowThree + glm::row(viewProjection, planeIndex / 2);
        else
            combinedRow = rowThree - glm::row(viewProjection, planeIndex / 2);

        const float length = glm::length(glm::vec3(combinedRow));

        planes[planeIndex].Normal = glm::vec3(combinedRow) / length;
        planes[planeIndex].Offset = combinedRow.w / length;
    }
}

bool Spurv::Internal::Frustum::IsSphereInFrustum(const glm::vec3 &center, float radius) const
{
    for (int planeIndex = 0; planeIndex < static_cast<int>(planes.size()); planeIndex++)
    {
        const float distanceToPlane = planes[planeIndex].Distance(center);
        if (-radius > distanceToPlane)
            return false;
    }
    return true;
}

bool Spurv::Internal::Frustum::IsBoxInFrustum(const glm::vec3 &centre, float halfSize) const
{
    for (int planeIndex = 0; planeIndex < static_cast<int>(planes.size()); planeIndex++)
    {
        const glm::vec3 normal = planes[planeIndex].Normal;
        const float reach = halfSize * (glm::abs(normal.x) + glm::abs(normal.y) + glm::abs(normal.z));

        if (-reach > planes[planeIndex].Distance(centre))
            return false;
    }
    return true;
}