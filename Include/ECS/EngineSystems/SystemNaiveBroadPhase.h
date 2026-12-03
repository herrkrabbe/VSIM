#ifndef SYSTEMNAIVEBROADPHASE_H
#define SYSTEMNAIVEBROADPHASE_H
#include <ECS/System.h>
#include <ECS/EngineSystems/SystemCheckForCollision.h>

namespace Spurv
{
class SystemNaiveBroadPhase : public System
{
public:
	SystemNaiveBroadPhase();
	void Execute(entt::registry& reg, float const& dt) override;
private:
	SystemCheckForCollision childSystem{};
};
}
#endif