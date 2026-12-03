//
// Created by mhalden on 31/08/2026.
//

#include <Level/Transform.h>

#include <glm/ext/matrix_transform.hpp>
glm::mat4 Spurv::Transform::GetMatrix() const
{
    glm::mat4 matrix(1.0f);

    matrix = glm::translate(matrix, Position);

    matrix = glm::rotate(matrix, glm::radians(Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    matrix = glm::rotate(matrix, glm::radians(Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    matrix = glm::rotate(matrix, glm::radians(Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

    matrix = glm::scale(matrix, Scale);

    return matrix;
}
