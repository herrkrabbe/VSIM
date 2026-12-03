#ifndef CCHECKFORCOLLISION_H
#define CCHECKFORCOLLISION_H
#include <entt/entt.hpp>
namespace Spurv::Components
{
struct CCheckForCollision
{
    entt::entity mOne{entt::null};
    entt::entity mTwo{entt::null};
};
}
#endif // CCHECKFORCOLLISION_H
