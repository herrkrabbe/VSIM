#ifndef CCOLLIDERTYPE_H
#define CCOLLIDERTYPE_H
#include <entt/entt.hpp>
#include <Tools/CheckCollision.h>
#include <nlohmann_json/json.hpp>
#include <Core/Log.h>
#include <ECS/Components/CTransform.h>
namespace Spurv::Components
{
enum class EColliderType
{
    Null
    , Sphere
    , AABB
    , OBB
};

NLOHMANN_JSON_SERIALIZE_ENUM(EColliderType,
    {
        {EColliderType::Null, nullptr}
        , {EColliderType::Sphere, "Sphere"}
        , {EColliderType::AABB, "AABB"}
        , {EColliderType::OBB, "OBB"}
    }
);

struct CColliderType
{
public:
    EColliderType eType{EColliderType::Null};
private:
	EColliderType eLatch{ EColliderType::Null };
public:
    CColliderType() = default;
	CColliderType(EColliderType type);
    
	static void OnConstruct(entt::registry& reg, entt::entity instance)
	{
		CColliderType & typeComponent{ reg.get<CColliderType>(instance) };
		EnterColliderType(reg, instance, typeComponent);
	};
	static void OnDestroy(entt::registry& reg, entt::entity instance)
	{
		CColliderType & typeComponent{ reg.get<CColliderType>(instance) };
		ExitColliderType(reg, instance, typeComponent);
	};
	static void OnUpdate(entt::registry& reg, entt::entity instance)
	{
		CColliderType & typeComponent{ reg.get<CColliderType>(instance) };
		ExitColliderType(reg, instance, typeComponent);
		EnterColliderType(reg, instance, typeComponent);
	}

	static void EnterColliderType(entt::registry& reg, entt::entity instance, CColliderType& typeComponent);
	static void ExitColliderType(entt::registry& reg, entt::entity instance, CColliderType& typeComponent);

    static bool CheckCollision(entt::registry & reg, entt::entity self, entt::entity  other,
                        CColliderType const & selfType, CColliderType const & otherType);
    static inline bool CheckCollision(entt::registry & reg, entt::entity self, entt::entity other)
    {
        CColliderType const & selfType{reg.get<CColliderType>(self)};
        CColliderType const & otherType{reg.get<CColliderType>(other)};
        return CheckCollision(reg, self, other, selfType, otherType);
    }
private:
    template <typename Type>
    static bool CheckCollision(entt::registry & reg, Type const & selfCollisionComponent, glm::mat4 const & selfTransform, entt::entity other, CColliderType const & otherType)
    {
        bool returnVal{false};
		CTransform const* otherTransformComp{ reg.try_get<CTransform>(other) };
		if (!otherTransformComp)
		{
			LOG(CollisionDetection, LogLevel::Error, "Attempted collision detection for other (entity: {}) without CTransform component.", entt::to_entity(other));
			return false;
		}
        glm::mat4 const otherTransform{otherTransformComp->GetPreviousTransform()};

        switch(otherType.eType)
        {
            case EColliderType::Sphere:
            {
                auto const & otherCollisionComponent{reg.get<Components::CColliderSphere>(other)};
                returnVal = Tools::CheckCollision(selfCollisionComponent, otherCollisionComponent, selfTransform, otherTransform);
                break;
            };
            case EColliderType::AABB:
            {
                auto const & otherCollisionComponent{reg.get<Components::CColliderAABB>(other)};
                returnVal = Tools::CheckCollision(selfCollisionComponent, otherCollisionComponent, selfTransform, otherTransform);
                break;
            }
            case EColliderType::OBB:
            {
                auto const & otherCollisionComponent{reg.get<Components::CColliderOBB>(other)};
                returnVal = Tools::CheckCollision(selfCollisionComponent, otherCollisionComponent, selfTransform, otherTransform);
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
    //void RemovePreviousCollider(entt::registry & reg, entt::entity const & entity);
public:
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CColliderType, eType);
};


}
#endif // CCOLLIDERTYPE_H
