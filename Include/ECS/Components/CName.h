#ifndef CNAME_H
#define CNAME_H
#include <string>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CName
{
    std::string mName{};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CName, mName);
};
}
#endif // CNAME_H
