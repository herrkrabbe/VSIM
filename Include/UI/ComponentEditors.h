#ifndef SPURV_COMPONENTEDITORS_H
#define SPURV_COMPONENTEDITORS_H

#include <entt/entt.hpp>

namespace Spurv

{
void DrawTransformEditor(entt::registry& registry, entt::entity entity);
void DrawLightEditor(entt::registry& registry, entt::entity entity);

}


#endif //SPURV_COMPONENTEDITORS_H
