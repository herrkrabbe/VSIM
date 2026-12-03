#pragma once
#include "../System.h"

namespace Spurv
{
	class SystemCleanupCollisions : public System
	{
	public:
		SystemCleanupCollisions();


		// Inherited via System
		void Execute(entt::registry& reg, float const& dt) override;

	};
}
