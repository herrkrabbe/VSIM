#ifndef SYSTEMCHECKFORCOLLISION_H
#define SYSTEMCHECKFORCOLLISION_H
#include <ECS/System.h>
#include <ECS/Components/Collision/CColliderType.h>
namespace Spurv
{
class SystemCheckForCollision : public System
{
public:
    SystemCheckForCollision();
    virtual void Execute(entt::registry &reg, float const &dt) override;
private:
    float CalculateCollisionTime(
        entt::registry const & reg, const float &dt,
        entt::entity const & one, entt::entity const & two,
        Components::CColliderType const & typeOne, Components::CColliderType const & typeTwo
    ) const;
};
}
#endif // SYSTEMCHECKFORCOLLISION_H
