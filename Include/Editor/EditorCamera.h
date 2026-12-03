#ifndef SPURV_EDITORCAMERA_H
#define SPURV_EDITORCAMERA_H

#include <glm/glm.hpp>
#include <Input/InputManager.h>
#include <Renderer/CameraView.h>



namespace Spurv
{

struct EditorCamera
{
    glm::vec3 mPosition{ 10.f, 34.7f, 80.f };
    glm::vec3 mForwardVector = glm::normalize(glm::vec3(1.0f, -1.0f, 0.0f));

    float mYaw = 0.f;
    float mPitch = 0.0f;

    float mMovementSpeed = 5.0f;
    float mMinMovementSpeed = 0.01f;
    float mMaxMovementSpeed = 150.0f;

    float mMouseSensitivity = 0.2f;

    float mFov = 65.0f;
    float mNearPlane = 0.01f;
    float mFarPlane = 1000.0f;

    bool bIsFlying = false;

private:
    Spurv::Input::InputManager* mInputManager = nullptr;

public:
    Rendering::Internal::CameraView GetCameraView() const;

    void SetLook(float yaw, float pitch);


    // Functions related to InputManger
    // You can use this as an example of how to use the new input system
    void BindInput(Spurv::Input::InputManager& inputManager);
    void SetFlying(bool flying, const std::vector<int>& changedKeys);
    bool IsFlying() const;
    void Move(glm::vec3 amount, const std::vector<int>& heldKeys);
    void Look(glm::vec2 mouseMovement, const std::vector<int>& keys);
    void ScaleSpeed(float scrollNotches, const std::vector<int>& keys);
    void Reset(bool pressed, const std::vector<int>& changedKeys);


};

}


#endif //SPURV_EDITORCAMERA_H
