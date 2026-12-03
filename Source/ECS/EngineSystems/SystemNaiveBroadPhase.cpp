#include <ECS/EngineSystems/SystemNaiveBroadPhase.h>


Spurv::SystemNaiveBroadPhase::SystemNaiveBroadPhase() : System("SystemNaiveBroadPhase")
{

}

void Spurv::SystemNaiveBroadPhase::Execute(entt::registry& reg, float const& dt)
{
	auto view = reg.view<Components::CColliderType>();
	entt::entity e1{entt::null};
	entt::entity e2{entt::null};
	entt::entity checkOverlap{ entt::null };
	for (auto i1{ view.begin() }, last{view.end()}; i1 != last; ++i1)
	{
		e1 = *i1;
		for (auto i2 = i1+1; i2 != last; ++i2)
		{
			e2 = *i2;
			checkOverlap = reg.create();
			reg.emplace<Components::CCheckForCollision>(checkOverlap, e1, e2);
		}
	}
	childSystem.Execute(reg, dt);
}
