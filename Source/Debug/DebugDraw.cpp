#include <Debug/DebugDraw.h>
#include <GLFW/glfw3.h>
#include <Debug/LineShapes.h>
#include <ECS/Components/CTransform.h>
#include <ECS/Components/Collision/CColliderSphere.h>
#include <ECS/Components/Collision/CColliderAABB.h>
#include <ECS/Components/Collision/CColliderOBB.h>

#include "Tools/ComponentUtilities.h"


void Spurv::Debug::DrawDebugLine(entt::registry &registry, const glm::vec3 &from, const glm::vec3 &to,
                                 const glm::vec3 &color, float duration)
{
    auto& debugLines = registry.ctx().emplace<std::vector<Internal::DebugLine>>();
    debugLines.emplace_back(from, to, color, glfwGetTime() + duration);
}

void Spurv::Debug::DrawDebugBox(entt::registry &registry, const glm::vec3 &centre, const glm::vec3 &halfExtent,
    const glm::vec3 &color, float duration)
{
    std::vector<glm::vec3> boxPoints = Debug::MakeBoxLines(halfExtent);
    for (size_t i = 0; i < boxPoints.size(); i += 2)
    {
        DrawDebugLine(registry, boxPoints[i] + centre, boxPoints[i + 1] + centre, color, duration);
    }
}

void Spurv::Debug::DrawDebugSphere(entt::registry &registry, const glm::vec3 &centre, float radius,
    const glm::vec3 &color, float duration)
{
    std::vector<glm::vec3> spherePoints = Debug::MakeSphereLines(radius, 32);
    for (size_t i = 0; i < spherePoints.size(); i += 2)
    {
        DrawDebugLine(registry, spherePoints[i] + centre, spherePoints[i + 1] + centre, color, duration);
    }
}

void Spurv::Debug::DrawColliders(entt::registry &registry)
{
    auto sphereColliderView = registry.view<Components::CTransform const, Components::CColliderSphere const>();
    for (auto &&[entity, transform, colliderSphere] : sphereColliderView.each())
    {
        DrawDebugSphere(    registry,
                            glm::vec3(transform.GetPreviousTransform()[3].x, transform.GetPreviousTransform()[3].y, transform.GetPreviousTransform()[3].z),
                            colliderSphere.mRadius,
                            glm::vec3(0.0f, 1.0f, 1.0f),
                            0.0f);
    }

    auto AABBColliderView = registry.view<Components::CTransform const, Components::CColliderAABB const>();
    for (auto &&[entity, transform, AABBCollider] : AABBColliderView.each())
    {
        DrawDebugBox(    registry,
                            glm::vec3(transform.GetPreviousTransform()[3].x, transform.GetPreviousTransform()[3].y, transform.GetPreviousTransform()[3].z),
                            AABBCollider.mHalfExtent,
                            glm::vec3(0.0f, 1.0f, 1.0f),
                            0.0f);
    }

    auto OBBColliderView = registry.view<Components::CTransform const, Components::CColliderOBB const>();
    for (auto &&[entity, transform, OBBCollider] : OBBColliderView.each())
    {
        glm::mat4 entityWorldMatrix = transform.GetPreviousTransform();
        std::vector<glm::vec3> boxPoints = Debug::MakeBoxLines(OBBCollider.mHalfExtent);
        for (size_t i = 0; i < boxPoints.size(); i += 2)
        {
            glm::vec3 currentPointWorldPosition = glm::vec3(entityWorldMatrix * glm::vec4(boxPoints[i], 1.0f));
            glm::vec3 nextPointWorldPosition = glm::vec3(entityWorldMatrix * glm::vec4(boxPoints[i+1], 1.0f));
            boxPoints[i] = currentPointWorldPosition;
            boxPoints[i+1] = nextPointWorldPosition;
            DrawDebugLine(          registry,
                                boxPoints[i], boxPoints[i + 1],
                                glm::vec3(0.0f, 1.0f, 1.0f),
                                0.0f);
        }
    }
}
