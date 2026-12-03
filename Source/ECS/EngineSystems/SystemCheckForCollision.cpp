#include <ECS/EngineSystems/SystemCheckForCollision.h>
#include <ECS/Components/Collision/CCheckForCollision.h>
#include <ECS/Components/Tags/CDestroyTag.h>
#include <ECS/Components/Collision/CEntityHasOverlapped.h>

namespace Spurv
{
SystemCheckForCollision::SystemCheckForCollision() : System("SystemCheckForCollision")
{
}

void SystemCheckForCollision::Execute(entt::registry &reg, const float &dt)
{
    using namespace Spurv::Components;
    auto view = reg.view<CCheckForCollision>();
    for(auto& e : view)
    {
        reg.emplace<CDestroyTag>(e);
        CCheckForCollision& check = view.get<CCheckForCollision>(e);
        CColliderType& typeOne = reg.get<CColliderType>(check.mOne);
        CColliderType& typeTwo = reg.get<CColliderType>(check.mTwo);
        bool isColliding = CColliderType::CheckCollision(reg, check.mOne, check.mTwo, typeOne, typeTwo);
        if(isColliding)
        {
            float collisionTime = CalculateCollisionTime(reg, dt, check.mOne, check.mTwo, typeOne, typeTwo);
			CEntityHasOverlapped& overlapOne{reg.get_or_emplace<CEntityHasOverlapped>(check.mOne)};
			CEntityHasOverlapped& overlapTwo{reg.get_or_emplace<CEntityHasOverlapped>(check.mTwo)};

			if(overlapOne.mEndIndex >= CEntityHasOverlapped::maxCollisionsPerEntity || overlapTwo.mEndIndex >= CEntityHasOverlapped::maxCollisionsPerEntity)
			{
				continue;
			}
			overlapOne.mOverlappedWith[overlapOne.mEndIndex] = check.mTwo;
			overlapTwo.mOverlappedWith[overlapTwo.mEndIndex] = check.mOne;
			overlapOne.mOverlappedTime[overlapOne.mEndIndex] = collisionTime;
			overlapTwo.mOverlappedTime[overlapTwo.mEndIndex] = collisionTime;
			++overlapOne.mEndIndex;
			++overlapTwo.mEndIndex;
        }
    }
    reg.clear<CCheckForCollision>();
}

float SystemCheckForCollision::CalculateCollisionTime(
    entt::registry const & reg, const float &dt,
    entt::entity const & one, entt::entity const & two,
    Components::CColliderType const & typeOne, Components::CColliderType const & typeTwo
) const
{
    return -1.f;
}

}