#ifndef CCHILD_H
#define CCHILD_H
#include <entt/entt.hpp>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CChild
{
    entt::entity mParent{entt::null};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CChild, mParent);
};
}

#endif // CCHILD_H
