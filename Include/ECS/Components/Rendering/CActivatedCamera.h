#ifndef CACTIVATEDCAMERA_H
#define CACTIVATEDCAMERA_H
#include <glm/glm.hpp>
#include <Tools/GlmJson.h>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CActivatedCamera
{
    float mFOV{65.0f};
    bool bInheritParentRotation{false};
    glm::vec3 mUpVector{0, 1, 0};
    glm::vec3 mForwardVector{0, 0, -1};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CActivatedCamera, mFOV, bInheritParentRotation, mUpVector, mForwardVector);
};
}
#endif // CACTIVATEDCAMERA_H
