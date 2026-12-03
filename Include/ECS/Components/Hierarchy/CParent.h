#ifndef CPARENT_H
#define CPARENT_H
#include <vector>
#include <entt/entt.hpp>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CParent
{
    std::vector<entt::entity> mChildren;
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CParent, mChildren);
};
}
#endif // CPARENT_H
