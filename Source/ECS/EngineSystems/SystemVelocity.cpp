#include <ECS/EngineSystems/SystemVelocity.h>
#include <ECS/Components/CTransform.h>
#include <Core/Log.h>

Spurv::SystemVelocity::SystemVelocity() : Spurv::System("SystemVelocity")
{}

void Spurv::SystemVelocity::Execute(entt::registry & reg, float const & deltaTime)
{
    auto view = reg.view<Components::CTransform const,Components::CVelocityRotation const>();
    for (auto &&[entity, pos, vel] : view.each())
    {
#ifdef DEBUG
#if DEBUG==1
        if(glm::any(glm::isnan(vel.mVelocity)))
        {
            LOG(Transform, LogLevel::Error, "Velocity in SystemVelocity is NAN for entity {}", static_cast<int>(entity));
            continue;
        }
        if(glm::any(glm::isnan(pos.mTranslate)))
        {
            LOG(Transform, LogLevel::Error, "Translate in SystemVelocity is NAN for entity {}", static_cast<int>(entity));
            continue;
        }
#endif
#endif
        auto& resultVelocity = reg.patch<Components::CVelocityRotation>(entity, [&deltaTime](auto& velocityAcceleration){
            velocityAcceleration.mVelocity += velocityAcceleration.mAcceleration*deltaTime;
            velocityAcceleration.mAngularVelocity += velocityAcceleration.mAngularAcceleration*deltaTime;
        });

        auto& resultPosition = reg.patch<Components::CTransform>(entity, [&vel, &deltaTime](auto& position) {
            position.mTranslate += vel.mVelocity*deltaTime;
            position.mPitchYawRoll += vel.mAngularVelocity*deltaTime;
        });
    }
}
