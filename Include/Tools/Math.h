#ifndef MATH_H
#define MATH_H
#include <tuple>
#include <glm/glm.hpp>
#include "TypeDefStructs.h"

namespace Spurv::Tools
{
//returns the barycentric coordinate of a point in 2d space to a triangle in 2d space.
//
//coordinate 1 represent the coordiante for the area without A
//
//coordinate 2 represent the coordiante for the area without B
//
//coordinate 3 represent the coordiante for the area without C
using Barycentric = std::tuple<float, float, float>;

Barycentric Barysentric2D(glm::vec2 const & a, glm::vec2 const & b, glm::vec2 const & c, glm::vec2 const & point);

glm::vec3 IntersectLineAndPlane(glm::vec3 const & linePoint, glm::vec3 const & lineVector, glm::vec3 const & planePoint, glm::vec3 const & planeNormal);
glm::vec3 IntersectLineAndPlane(glm::vec3 const& linePoint, glm::vec3 const& lineVector, glm::vec4 const & planeABCD);

glm::vec3 VectorProjectOntoVector(glm::vec3 const & vec, glm::vec3 const & onTo);
glm::vec3 ProjectVectorOntoPlane(glm::vec3 const& vector, glm::vec3 const & normal);

glm::vec3 ProjectPointOntoPlane(glm::vec3 const & point, glm::vec3 const & pointInPlane, glm::vec3 const & planeUnitNormal);

float DistanceBetweenVectorAndPlane(glm::vec3 const & point, glm::vec3 const & pointInPlane, glm::vec3 const & planeUnitNormal);

bool IsSameTriangle(Spurv::Tools::Triangle<glm::vec3> t1, Spurv::Tools::Triangle<glm::vec3> t2);

glm::vec3 GetSharedCorner(Spurv::Tools::Triangle<glm::vec3> const& t1, Spurv::Tools::Triangle<glm::vec3> const& t2);

}



#endif // MATH_H
