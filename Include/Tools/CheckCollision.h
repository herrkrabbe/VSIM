#ifndef CHECKCOLLISION_H
#define CHECKCOLLISION_H
#include <glm/glm.hpp>
#include <ECS/Components/Collision/CColliderSphere.h>
#include <ECS/Components/Collision/CColliderAABB.h>
#include <ECS/Components/Collision/CColliderOBB.h>
namespace Spurv::Tools
{
template <typename A, typename B>
inline bool CheckCollision(A const & first, B const & second, glm::mat4 const & firstTransform, glm::mat4 const & secondTransform) {return CheckCollision(second, first, secondTransform, firstTransform);}

template <>
bool CheckCollision<Components::CColliderSphere, Components::CColliderSphere>(Components::CColliderSphere const & first, Components::CColliderSphere const & second, glm::mat4 const & firstTransform, glm::mat4 const & secondTransform);
template <>
bool CheckCollision<Components::CColliderSphere, Components::CColliderAABB>(Components::CColliderSphere const & first, Components::CColliderAABB const & second, glm::mat4 const & firstTransform, glm::mat4 const & secondTransform);
template <>
bool CheckCollision<Components::CColliderSphere, Components::CColliderOBB>(Components::CColliderSphere const & first, Components::CColliderOBB const & second, glm::mat4 const & firstTransform, glm::mat4 const & secondTransform);

template <>
bool CheckCollision<Components::CColliderAABB, Components::CColliderAABB>(Components::CColliderAABB const & first, Components::CColliderAABB const & second, glm::mat4 const & firstTransform, glm::mat4 const & secondTransform);
template <>
bool CheckCollision<Components::CColliderAABB, Components::CColliderOBB>(Components::CColliderAABB const & first, Components::CColliderOBB const & second, glm::mat4 const & firstTransform, glm::mat4 const & secondTransform);

template <>
bool CheckCollision<Components::CColliderOBB, Components::CColliderOBB>(Components::CColliderOBB const & first, Components::CColliderOBB const & second, glm::mat4 const & firstTransform, glm::mat4 const & secondTransform);

}
#endif // CHECKCOLLISION_H
