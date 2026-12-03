
#include <UI/ComponentEditors.h>
#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>

#include <ECS/Components/CTransform.h>
#include <ECS/Components/Rendering/CLight.h>

using namespace entt::literals;



void Spurv::DrawTransformEditor(entt::registry &registry, entt::entity entity)
{
    if (entity == entt::null)
        return;
    auto* entityTransform = registry.try_get<Components::CTransform>(entity);
    if (entityTransform != nullptr)
    {
        if (ImGui::DragFloat3("Translate", glm::value_ptr(entityTransform->mTranslate), 0.1f))
        {
            registry.patch<Components::CTransform>(entity);
        }
        if (ImGui::DragFloat3("PitchYawRoll", glm::value_ptr(entityTransform->mPitchYawRoll), 1.0f))
        {
            registry.patch<Components::CTransform>(entity);
        }
        if (ImGui::DragFloat3("Scale", glm::value_ptr(entityTransform->mScale), 0.01f))
        {
            registry.patch<Components::CTransform>(entity);
        }
    }
}

void Spurv::DrawLightEditor(entt::registry &registry, entt::entity entity)
{
    if (entity == entt::null)
        return;
    auto* entityLight = registry.try_get<Components::CLight>(entity);
    if (entityLight != nullptr)
    {
        ImGui::ColorEdit3("Colour", glm::value_ptr(entityLight->mColour));
        ImGui::DragFloat("Radius", &entityLight->mRadius, 1.0f, 0.0f, 1000.0f);
        ImGui::DragFloat("Ambient Strength", &entityLight->mAmbientStrength, 0.01f, 0.0f, 1.0f);
        ImGui::DragFloat("Specular Strength", &entityLight->mSpecularStrength, 0.01f, 0.0f, 1.0f);

    }
}
