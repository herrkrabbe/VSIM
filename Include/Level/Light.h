//
// Created by mhalden on 01/09/2026.
//

#ifndef SPURV_LIGHT_H
#define SPURV_LIGHT_H
#include "glm/vec3.hpp"
namespace Spurv
{

struct Light
{
    glm::vec3 Position = glm::vec3(2.0f, 2.0f, 80.0f);
    glm::vec3 Colour = glm::vec3(1.0f);
};

}
#endif //SPURV_LIGHT_H
