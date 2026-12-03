#include <ECS/Components/CTransform.h>
#include <glm/glm.hpp>
#include <glm//vec3.hpp>
#include <glm/mat4x4.hpp>

Spurv::Components::CTransform::CTransform() {
    RecalculateTransform();
}

Spurv::Components::CTransform::CTransform(glm::vec3 const &newTranslate, glm::vec3 const& newPitchYawRoll, glm::vec3 const& newScale)
    :
    mTranslate(newTranslate), mPitchYawRoll(newPitchYawRoll), mScale(newScale)
{
    RecalculateTransform();
}

const glm::mat4 &Spurv::Components::CTransform::GetPreviousTransform() const {
    return mTransform;
}

const Spurv::Components::CTransform &Spurv::Components::CTransform::RecalculateTransform() const
{
    mTransform = glm::identity<glm::mat4>();

    mTransform = glm::translate(mTransform, mTranslate);

    mTransform = glm::rotate(mTransform, glm::radians(mPitchYawRoll.x), glm::vec3(1.0f, 0.0f, 0.0f));
    mTransform = glm::rotate(mTransform, glm::radians(mPitchYawRoll.y), glm::vec3(0.0f, 1.0f, 0.0f));
    mTransform = glm::rotate(mTransform, glm::radians(mPitchYawRoll.z), glm::vec3(0.0f, 0.0f, 1.0f));

    mTransform = glm::scale(mTransform, mScale);
    return *this;
}

Spurv::Components::CTransform const& Spurv::Components::CTransform::RecalculateTransform(glm::mat4 parent) const
{
	// TODO: insert return statement here
	RecalculateTransform();
	mTransform = parent * mTransform;
	return *this;
}

