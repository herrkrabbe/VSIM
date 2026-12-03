#ifndef CCOLLIDEROBB_H
#define CCOLLIDEROBB_H
#include <glm/vec3.hpp>
#include <Tools/GlmJson.h>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CColliderOBB
{
    glm::vec3 mHalfExtent{0.f};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CColliderOBB, mHalfExtent);
};
}
#endif // CCOLLIDEROBB_H
