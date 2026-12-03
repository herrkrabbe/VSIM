#pragma once
#include <nlohmann_json/json.hpp>

namespace Spurv::Components
{
	struct CStaticPhysicsObject
	{
		bool mFillerValue : 1;
	};

	template<typename BasicJsonType>
	void to_json(BasicJsonType&, const CStaticPhysicsObject&)
	{
	}

	template<typename BasicJsonType>
	void from_json(const BasicJsonType&, CStaticPhysicsObject&)
	{
	}
}