#pragma once
#include "../System.h"

namespace Spurv
{
class SystemPhysicsBallCollideWithStatic : public System
{
public:
	SystemPhysicsBallCollideWithStatic();

	// Inherited via System
	void Execute(entt::registry& reg, float const& dt) override;
private:
	size_t overlapCounts{ 0 };
};
}