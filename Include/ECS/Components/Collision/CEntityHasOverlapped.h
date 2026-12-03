#pragma once
#include <entt/entt.hpp>
#include <algorithm>
#include <array>
#include <nlohmann_json/json.hpp>



namespace Spurv::Components
{
	

	struct CEntityHasOverlapped
	{
		constexpr static size_t maxCollisionsPerEntity = 10;
		std::array<entt::entity, maxCollisionsPerEntity> mOverlappedWith{ FillDefaultArray<entt::entity, entt::null>() };
		std::array<float, maxCollisionsPerEntity> mOverlappedTime{ FillDefaultArray<float, -1.f>() };
		size_t mEndIndex{0};
	private:
		

		template <typename T, T defaultVal>
		constexpr static std::array<T, maxCollisionsPerEntity> FillDefaultArray()
		{
			std::array<T, maxCollisionsPerEntity> arr{};
			arr.fill(defaultVal);
			return arr;
		}
	};
}