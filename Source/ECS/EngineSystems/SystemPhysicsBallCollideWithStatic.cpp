#include <ECS/EngineSystems/SystemPhysicsBallCollideWithStatic.h>
#include <ECS/Components/Collision/CEntityHasOverlapped.h>
#include <ECS/Components/Collision/CPhysicsBall.h>
#include <ECS/Components/Collision/CStaticPhysicsObject.h>
#include <Core/Log.h>


Spurv::SystemPhysicsBallCollideWithStatic::SystemPhysicsBallCollideWithStatic()
	: System("SystemPhysicsBallCollideWithStatic")
{

}

void Spurv::SystemPhysicsBallCollideWithStatic::Execute(entt::registry& reg, float const&)
{
	using namespace Spurv::Components;
	auto view{ reg.view< CEntityHasOverlapped, CPhysicsBall>() };
	entt::entity other{ entt::null };
	bool otherIsStatic{ false };
	for (auto &&[entity, overlap, ball] : view.each())
	{
		for (size_t i{ 0 }; i < overlap.mEndIndex; ++i)
		{
			other = overlap.mOverlappedWith.at(i);
			otherIsStatic = reg.all_of<CStaticPhysicsObject>(other);
			if (!otherIsStatic)
			{
				continue;
			}
			LOG(CollisionResponse, LogLevel::Info, "Collision number {}", ++overlapCounts);
		}
	}
}
