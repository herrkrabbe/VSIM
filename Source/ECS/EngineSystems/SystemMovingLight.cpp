#include <ECS/EngineSystems/SystemMovingLight.h>
#include <ECS/Components/Tags/CPlayerTag.h>
#include <ECS/Components/Rendering/CLight.h>
#include <ECS/Components/Terrain/CLinearPath.h>



Spurv::SystemMovingLight::SystemMovingLight()
:
    Spurv::System("SystemMovingLight")
{

}

void Spurv::SystemMovingLight::Execute(entt::registry &reg, const float &dt)
{
    auto view = reg.view<Components::CLight const , Components::CTransform const, Components::CLinearPath const>();
    for(
        auto
            &&[entity, light, transform, path]
        : view.each())
    {

    }
}
