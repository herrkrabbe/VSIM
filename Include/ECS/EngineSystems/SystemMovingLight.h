#ifndef SYSTEMMOVINGLIGHT_H
#define SYSTEMMOVINGLIGHT_H
#include "../System.h"

namespace Spurv
{
// a system created to move a light using LUA
class SystemMovingLight : public System
{
private:
    float const timeToInterpolateNextPoint = 3.f;

    // System interface
public:
    SystemMovingLight();
    virtual void Execute(entt::registry &reg, const float &dt) override;
};
}


#endif // SYSTEMMOVINGLIGHT_H
