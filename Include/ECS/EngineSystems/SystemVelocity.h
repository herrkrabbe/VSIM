#ifndef VELOCITYSYSTEM_H
#define VELOCITYSYSTEM_H

#include "../System.h"
namespace Spurv
{
class SystemVelocity : public System
{
public:
    SystemVelocity();
    ~SystemVelocity() = default;

    void Execute(entt::registry & reg, float const & dt) override;
};
}
#endif // VELOCITYSYSTEM_H
