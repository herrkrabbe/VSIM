#ifndef SPURV_DEBUGDRAW_H
#define SPURV_DEBUGDRAW_H

#include <glm/vec3.hpp>
#include <vector>
#include <entt/entt.hpp>


namespace Spurv::Debug::Internal
{
struct DebugLine
{
    glm::vec3 From;
    glm::vec3 To;
    glm::vec3 Color;
    double ExpireTime;
};
}

namespace Spurv::Debug
{

/**
 *
 * @param duration Duration in seconds. 0.0f by default
 */
void DrawDebugLine(entt::registry& registry, const glm::vec3& from, const glm::vec3& to, const glm::vec3& color, float duration = 0.0f);

void DrawDebugBox(entt::registry& registry, const glm::vec3& centre, const glm::vec3& halfExtent, const glm::vec3& color, float duration = 0.0f);

void DrawDebugSphere(entt::registry& registry, const glm::vec3& centre, float radius, const glm::vec3& color, float duration = 0.0f);

void DrawColliders(entt::registry& registry);

}


#endif //SPURV_DEBUGDRAW_H
