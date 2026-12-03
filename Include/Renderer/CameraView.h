//
// Created by mhalden on 19/10/2026.
//

#ifndef CAMERA_H_CAMERAVIEW_H
#define CAMERA_H_CAMERAVIEW_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <ECS/Components/Rendering/CActivatedCamera.h>


namespace Spurv::Rendering::Internal
{

struct CameraView
{
    glm::mat4 View = glm::mat4(1.0f);
    glm::vec3 Position = glm::vec3(0.0f);
    float Fov = 65.0f;

    float NearPlane = 0.05f;
    float FarPlane = 1000.0f;
};



inline glm::mat4 GetProjectionMatrix(const CameraView& cameraView, float aspect)
{
    return glm::perspective(glm::radians(cameraView.Fov), aspect, cameraView.NearPlane, cameraView.FarPlane);
}

inline CameraView GetCameraView(const glm::mat4& worldMatrix, const Spurv::Components::CActivatedCamera& camera)
{
    CameraView newCameraView;

    newCameraView.Position = glm::vec3(worldMatrix[3]);
    const glm::vec3 forwardVector = glm::mat3(worldMatrix) * glm::normalize(camera.mForwardVector);
    const glm::vec3 upVector = glm::mat3(worldMatrix) * glm::normalize(camera.mUpVector);
    newCameraView.View = glm::lookAt(newCameraView.Position, newCameraView.Position + forwardVector, upVector);
    newCameraView.Fov = camera.mFOV;

    return newCameraView;
}

}


#endif //CAMERA_H_CAMERAVIEW_H
