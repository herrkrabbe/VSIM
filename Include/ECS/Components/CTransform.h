#ifndef CTRANSFORM_H
#define CTRANSFORM_H
#include <glm/glm.hpp>
#include <Tools/GlmJson.h>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
struct CTransform
{
    glm::vec3 mTranslate{0.f};
    glm::vec3 mPitchYawRoll{0.f};
    glm::vec3 mScale{1.f};
private:
    mutable glm::mat4 mTransform{1.f};
public:
    CTransform();
    CTransform(glm::vec3 const &newTranslate,
        glm::vec3 const& newPitchYawRoll = glm::vec3{0.f},
        glm::vec3 const& newScale = glm::vec3{1.f});

    glm::mat4 const & GetPreviousTransform() const;
    CTransform const & RecalculateTransform() const;
	CTransform const & RecalculateTransform(glm::mat4 parent) const;
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CTransform, mTranslate, mPitchYawRoll, mScale);
};


}
#endif // CTRANSFORM_H
