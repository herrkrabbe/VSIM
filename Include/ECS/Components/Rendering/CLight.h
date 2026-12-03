#ifndef CLIGHT_H
#define CLIGHT_H
#include <glm/glm.hpp>
#include <Tools/GlmJson.h>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CLight
{
    glm::vec3 mColour = {1.0f, 1.0f, 1.0f};
    float mRadius = 400.0f;
    float mAmbientStrength = 0.05f;
    float mSpecularStrength = 0.5f;
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CLight, mColour, mRadius, mAmbientStrength, mSpecularStrength);
};
}

#endif // CLIGHT_H
