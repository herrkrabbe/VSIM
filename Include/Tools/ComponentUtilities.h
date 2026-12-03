#ifndef COMPONENTUTILITIES_H
#define COMPONENTUTILITIES_H
#include <entt/entt.hpp>
#include "Renderer/Mesh.h"
#include <tuple>
#include <glm/glm.hpp>
#include <ECS/Components/Terrain/CTriangleTerrain.h>
#include <ECS/Components/CTransform.h>
#include <ECS/Components/Hierarchy/CParent.h>
#include <ECS/Components/Hierarchy/CChild.h>
#include "TypeDefStructs.h"

namespace Spurv::Tools
{

Triangle<glm::vec3> GetTriangleFromPoint(
    Components::CTriangleTerrain const & terrain
    , glm::vec3 const & terrainTranslate
    , glm::vec3 point);
float GetFrictionFromPoint(
	Components::CTriangleTerrain const& terrain
	, glm::vec3 const& terrainTranslate
	, glm::vec3 point);

Spurv::Rendering::Internal::MeshData CreateMeshFromTriangleTerrain(Components::CTriangleTerrain const & terrain, std::string name = "");

glm::mat4 GetMatrix(Spurv::Components::CTransform const & transform);
glm::mat4 GetWorldMatrix(const entt::registry& registry, entt::entity entity);

/// @param registry of operations
/// @param parent entity. default entt::entity() entity will unparent child
/// @param child entity
/// @return parent child pair components. bool is 1 if the components are valid
std::pair<Spurv::Components::CParent const*, Spurv::Components::CChild const*> Reparent(entt::registry& reg, entt::entity parent, entt::entity child);
void Unparent(entt::registry& reg, entt::entity child);
std::vector<entt::entity> GetSelfAndChildrenTree(entt::registry const & reg, entt::entity self);
std::vector<entt::entity> GetFamilyTree(entt::registry const & reg, entt::entity startSearch);
entt::entity GetFamilyRoot(entt::registry const & reg, entt::entity startSearch);
/// @param registry to create child in
/// @param parent entity from registry
/// @return child entity
entt::entity CreateChild(entt::registry& reg, entt::entity parent);
};

#endif // COMPONENTUTILITIES_H