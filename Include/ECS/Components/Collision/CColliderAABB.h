#ifndef CCOLLIDERAABB_H
#define CCOLLIDERAABB_H
#include <glm/vec3.hpp>
#include <Tools/GlmJson.h>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CColliderAABB
{
    glm::vec3 mHalfExtent{0.f};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CColliderAABB, mHalfExtent);
};
}
#endif // CCOLLIDERAABB_H
