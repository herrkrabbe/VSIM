#ifndef SYSTEM_H
#define SYSTEM_H
#include <string>
#include <entt/entt.hpp>
#include "Components.h"
#include <chrono>

namespace Spurv
{
class System
{
private:
    std::string name = "";

public:
    virtual ~System() = default;
    std::string GetName() {return name;}

    virtual void Execute(entt::registry & reg, float const & dt) = 0;
protected:
    System(std::string name);
};
}
#endif // SYSTEM_H
