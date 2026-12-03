#ifndef SPURV_LINESHAPES_H
#define SPURV_LINESHAPES_H

#include <glm/vec3.hpp>
#include <vector>


namespace Spurv::Debug
{

std::vector<glm::vec3> MakeBoxLines(const glm::vec3& halfExtent);
std::vector<glm::vec3> MakeSphereLines(float radius, int segments);

} // Spurv

#endif //SPURV_LINESHAPES_H
