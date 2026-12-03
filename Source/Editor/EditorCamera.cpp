#include <Editor/EditorCamera.h>
#include <Core/Log.h>



Spurv::Rendering::Internal::CameraView Spurv::EditorCamera::GetCameraView() const
{
    Rendering::Internal::CameraView thisCameraView;

    const glm::vec3 upVector = glm::vec3(0.0f, 1.0f, 0.0f);
    thisCameraView.View = glm::lookAt(mPosition, mPosition + mForwardVector, upVector);
    thisCameraView.Position = mPosition;
    thisCameraView.Fov = mFov;

    thisCameraView.NearPlane = mNearPlane;
    thisCameraView.FarPlane = mFarPlane;

    return thisCameraView;
}



void Spurv::EditorCamera::SetLook(float yaw, float pitch)
{
    mYaw = yaw;
    mPitch = glm::clamp(pitch, -89.f, 89.f);

    glm::vec3 forward;
    forward.x = std::cos(glm::radians(mYaw)) * std::cos(glm::radians(mPitch));
    forward.y = std::sin(glm::radians(mPitch));
    forward.z = std::sin(glm::radians(mYaw)) * std::cos(glm::radians(mPitch));

    auto normalized{glm::normalize(forward)};
    if(glm::any(glm::isnan(normalized)))
    {
        LOG(NAN_Vector, LogLevel::Error, "Forward vector of camera is NAN");
    }

    mForwardVector = normalized;
}


void Spurv::EditorCamera::BindInput(Spurv::Input::InputManager &inputManager)
{
    mInputManager = &inputManager;

    Input::InputBinding<bool>& flyMapping = mInputManager->OnBool();
    flyMapping.Function.connect<&EditorCamera::SetFlying>(*this);
    flyMapping.Keys = {{GLFW_MOUSE_BUTTON_RIGHT, true}};
    flyMapping.eTrigger = Input::EButtonTrigger::PressedAndReleased;

    Input::InputBinding<glm::vec3>& moveMapping = mInputManager->On3DVector();
    moveMapping.Function.connect<&EditorCamera::Move>(*this);
    moveMapping.Keys = {
        {GLFW_KEY_W, { 0.0f,  0.0f,  1.0f}},
        {GLFW_KEY_S, { 0.0f,  0.0f, -1.0f}},
        {GLFW_KEY_A, {-1.0f,  0.0f,  0.0f}},
        {GLFW_KEY_D, { 1.0f,  0.0f,  0.0f}},
        {GLFW_KEY_E, { 0.0f,  1.0f,  0.0f}},
        {GLFW_KEY_Q, { 0.0f, -1.0f,  0.0f}},};
    moveMapping.eTrigger = Input::EButtonTrigger::Held;
    moveMapping.Condition.connect<&EditorCamera::IsFlying>(*this);

    Input::InputBinding<glm::vec2>& lookMapping = mInputManager->OnMouseMove();
    lookMapping.Function.connect<&EditorCamera::Look>(*this);
    lookMapping.Condition.connect<&EditorCamera::IsFlying>(*this);

    Input::InputBinding<float>& scrollMapping = mInputManager->OnMouseScroll();
    scrollMapping.Function.connect<&EditorCamera::ScaleSpeed>(*this);
    scrollMapping.Condition.connect<&EditorCamera::IsFlying>(*this);

    Input::InputBinding<bool>& resetCamMapping = mInputManager->OnBool();
    resetCamMapping.Function.connect<&EditorCamera::Reset>(*this);
    resetCamMapping.Keys = {{GLFW_KEY_1, true}};
    resetCamMapping.eTrigger = Input::EButtonTrigger::Pressed;
    resetCamMapping.Condition.connect<&EditorCamera::IsFlying>(*this);

}


void Spurv::EditorCamera::SetFlying(bool flying, const std::vector<int> &changedKeys)
{
    bIsFlying = flying;
    mInputManager->SetCursorCaptured(flying);
}


bool Spurv::EditorCamera::IsFlying() const
{
    return bIsFlying;
}


void Spurv::EditorCamera::Move(glm::vec3 amount, const std::vector<int> &heldKeys)
{
    glm::vec3 worldUpVector = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 rightVector = glm::normalize(glm::cross(mForwardVector, worldUpVector));
    mPosition += (rightVector * amount.x + worldUpVector * amount.y + mForwardVector * amount.z) * mMovementSpeed;
}


void Spurv::EditorCamera::Look(glm::vec2 mouseMovement, const std::vector<int> &keys)
{
    float newYaw = mYaw + mouseMovement.x * mMouseSensitivity;
    float newPitch = mPitch - mouseMovement.y * mMouseSensitivity;
    SetLook(newYaw, newPitch);
}


void Spurv::EditorCamera::ScaleSpeed(float scrollNotches, const std::vector<int> &keys)
{
    mMovementSpeed = glm::clamp(mMovementSpeed * glm::pow(1.1f, scrollNotches), mMinMovementSpeed, mMaxMovementSpeed);
}


void Spurv::EditorCamera::Reset(bool pressed, const std::vector<int> &changedKeys)
{
    mPosition = glm::vec3(0.0f, 0.0f, 45.0f);
    SetLook(-90.0f, 0.0f);
}