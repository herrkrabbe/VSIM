#ifndef TYPEDEFSTRUCTS_H
#define TYPEDEFSTRUCTS_H
#include <tuple>
#include <glm/glm.hpp>

namespace Spurv::Tools
{
	template <typename T>
	using Triangle = std::tuple<T, T, T>;
}

#endif // TYPEDEFSTRUCTS_H
