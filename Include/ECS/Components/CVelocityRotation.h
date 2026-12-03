#ifndef CVELOCITYROTATION_H
#define CVELOCITYROTATION_H
#include <glm/glm.hpp>
#include <Tools/GlmJson.h>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CVelocityRotation
{
    glm::vec3 mVelocity{0.f};
    glm::vec3 mAngularVelocity{0.f};
    glm::vec3 mAcceleration{0.f};
    glm::vec3 mAngularAcceleration{0.f};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CVelocityRotation, mVelocity, mAngularVelocity, mAcceleration, mAngularAcceleration);
};
}
#endif // CVELOCITYROTATION_H
