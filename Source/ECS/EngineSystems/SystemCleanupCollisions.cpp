#include <ECS/EngineSystems/SystemCleanupCollisions.h>
#include <ECS/Components/Collision/CCheckForCollision.h>
#include <ECS/Components/Tags/CDestroyTag.h>
#include <ECS/Components/Collision/CEntityHasOverlapped.h>

Spurv::SystemCleanupCollisions::SystemCleanupCollisions() : System("SystemCleanupCollisions")
{
}

void Spurv::SystemCleanupCollisions::Execute(entt::registry& reg, float const& dt)
{
	using namespace Spurv::Components;
	reg.clear<CEntityHasOverlapped>();
}
