#ifndef CCOLLIDERSPHERE_H
#define CCOLLIDERSPHERE_H
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CColliderSphere
{
    float mRadius{0.f};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CColliderSphere, mRadius);
};
}
#endif // CCOLLIDERSPHERE_H
