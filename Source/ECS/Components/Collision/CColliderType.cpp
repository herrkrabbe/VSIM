#include <ECS/Components/Collision/CColliderType.h>




Spurv::Components::CColliderType::CColliderType(EColliderType type)
	: eType{ type }, eLatch{type}
{
	
}

void Spurv::Components::CColliderType::EnterColliderType(entt::registry& reg, entt::entity instance, CColliderType & typeComponent)
{
	switch (typeComponent.eType)
	{
	case(EColliderType::Null):
		ExitColliderType(reg, instance, typeComponent);
		break;
	case(EColliderType::Sphere):
		reg.emplace<CColliderSphere>(instance);
		break;
	case(EColliderType::AABB):
		reg.emplace<CColliderAABB>(instance);
		break;
	case(EColliderType::OBB):
		reg.emplace<CColliderOBB>(instance);
		break;
	}
}

void Spurv::Components::CColliderType::ExitColliderType(entt::registry& reg, entt::entity instance, CColliderType& typeComponent)
{
	switch (typeComponent.eLatch)
	{
	case(EColliderType::Null):
		break;
	case(EColliderType::Sphere):
		reg.remove<CColliderSphere>(instance);
		break;
	case(EColliderType::AABB):
		reg.remove<CColliderAABB>(instance);
		break;
	case(EColliderType::OBB):
		reg.remove<CColliderOBB>(instance);
		break;
	}
}

bool Spurv::Components::CColliderType::CheckCollision(entt::registry &reg, entt::entity self, entt::entity other, const CColliderType &selfType, const CColliderType &otherType)
{
    bool returnVal{false};
	CTransform const* selfTransformComp{ reg.try_get<CTransform>(self) };

	if (!selfTransformComp)
	{
		LOG(CollisionDetection, LogLevel::Error, "Attempted collision detection for self (entity: {}) without CTransform component.", entt::to_entity(self));
		return false;
	}

	glm::mat4 selfTransform{ selfTransformComp->GetPreviousTransform() };


    switch(selfType.eType)
    {
        case EColliderType::Sphere:
        {
            auto const & selfCollisionComponent = reg.get<Components::CColliderSphere>(self);
			returnVal = CheckCollision(reg, selfCollisionComponent, selfTransform, other, otherType);
            break;
        }
        case EColliderType::AABB:
        {
            auto const & selfCollisionComponent = reg.get<Components::CColliderAABB>(self);
			returnVal = CheckCollision(reg, selfCollisionComponent, selfTransform, other, otherType);
            break;
        }
        case EColliderType::OBB:
        {
            auto const & selfCollisionComponent = reg.get<Components::CColliderOBB>(self);
			returnVal = CheckCollision(reg, selfCollisionComponent, selfTransform, other, otherType);
            break;
        }
        default:
        {
            LOG(CollisionDetection, Spurv::LogLevel::Error, "Unsupported EColliderType in CColliderType::CheckCollision");
            break;
        }
    }

    return returnVal;
}
