#pragma once
#include "../System.h"
#include "SystemRollingBallNew.h"

namespace Spurv
{
class SystemCollisionDetectBallTerrain : public System
{
public:
	SystemCollisionDetectBallTerrain();

	// Inherited via System
	void Execute(entt::registry& reg, float const& dt) override;
};
}

