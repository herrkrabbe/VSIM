//
// Created by mhalden on 31/08/2026.
//

#ifndef SPURV_TRANSFORM_H
#define SPURV_TRANSFORM_H


#include "glm/glm.hpp"
namespace Spurv
{

struct Transform
{
    glm::vec3 Position = glm::vec3(0.0f);
    glm::vec3 Rotation = glm::vec3(0.0f);
    glm::vec3 Scale = glm::vec3(1.0f);

    glm::mat4 GetMatrix() const;
};

}
#endif //SPURV_TRANSFORM_H
