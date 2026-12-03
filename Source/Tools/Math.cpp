#include <Tools/Math.h>
#include <Core/Log.h>

Spurv::Tools::Barycentric Spurv::Tools::Barysentric2D(const glm::vec2 &a, const glm::vec2 &b, const glm::vec2 &c, const glm::vec2 &point)
{

    //use wedge product. vsim notes page number 95-96
    glm::vec2 const vectorAB = b-a;
    glm::vec2 const vectorAC = c-a;

    glm::vec2 const vectorPA = a-point;
    glm::vec2 const vectorPB = b-point;
    glm::vec2 const vectorPC = c-point;

    float const areaParallellogramABC = vectorAB.x*vectorAC.y - vectorAB.y*vectorAC.x;

    float const areaParallellogramPBC = vectorPB.x*vectorPC.y - vectorPB.y*vectorPC.x;
    float const areaParallellogramPCA = vectorPC.x*vectorPA.y - vectorPC.y*vectorPA.x;
    float const areaParallellogramPAB = vectorPA.x*vectorPB.y - vectorPA.y*vectorPB.x;

    float areaA = areaParallellogramPBC/areaParallellogramABC;
    float areaB = areaParallellogramPCA/areaParallellogramABC;
    float areaC = areaParallellogramPAB/areaParallellogramABC;

    return {areaA, areaB, areaC};
}


glm::vec3 Spurv::Tools::IntersectLineAndPlane(const glm::vec3 &linePoint, const glm::vec3 &lineVector, const glm::vec3 &planePoint, const glm::vec3 &planeNormal)
{
    //on the form Point_intersect = Point_line + lambda * Vector_line
    //https://math.stackexchange.com/a/3412215
    float lambda = glm::dot((planePoint-linePoint), planeNormal)
                  /
                  glm::dot(lineVector, planeNormal);
    glm::vec3 intersectPoint = linePoint + lambda * lineVector;
    return intersectPoint;
}

glm::vec3 Spurv::Tools::IntersectLineAndPlane(glm::vec3 const& linePoint, glm::vec3 const& lineVector, glm::vec4 const& planeABCD)
{
	if(glm::dot(glm::vec3(planeABCD), lineVector) == 0.f)
	{
		LOG(MathWarning, LogLevel::Warning, "Line and plane has no intersect because they are orthogonal.");
		return glm::vec3();
	}
	float lambda =
		-(
			(glm::dot(glm::vec3(planeABCD), linePoint) + planeABCD.w)
			/ glm::dot(glm::vec3(planeABCD), lineVector)
		);
	glm::vec3 intersectPoint = linePoint + lambda * lineVector;
	return intersectPoint;
}

glm::vec3 Spurv::Tools::VectorProjectOntoVector(const glm::vec3 &vec, const glm::vec3 &onTo)
{
    return glm::dot(vec, onTo)*onTo;
}

glm::vec3 Spurv::Tools::ProjectVectorOntoPlane(glm::vec3 const& vector, glm::vec3 const& normal)
{
    return vector - glm::dot(vector, normal) * normal;
}

glm::vec3 Spurv::Tools::ProjectPointOntoPlane(glm::vec3 const & point, glm::vec3 const & pointInPlane, glm::vec3 const & planeUnitNormal)
{
    //https://stackoverflow.com/a/9605695
    float const distance{DistanceBetweenVectorAndPlane(point, pointInPlane, planeUnitNormal)};
    glm::vec3 projectedPoint{point-distance*planeUnitNormal};
    return projectedPoint;
}

float Spurv::Tools::DistanceBetweenVectorAndPlane(glm::vec3 const & point, glm::vec3 const & pointInPlane, glm::vec3 const & planeUnitNormal)
{
    glm::vec3 const vector{point-pointInPlane};
    float distance{glm::dot(vector, planeUnitNormal)};
    return distance;
}

bool Spurv::Tools::IsSameTriangle(Spurv::Tools::Triangle<glm::vec3> t1, Spurv::Tools::Triangle<glm::vec3> t2)
{
	//triangle corners will always be returned in the same order, so i will make some shortcuts
	bool bSameTriangle
	{
		std::get<0>(t1) == std::get<0>(t2) &&
		std::get<1>(t1) == std::get<1>(t2) &&
		std::get<2>(t1) == std::get<2>(t2)
	};
	return bSameTriangle;
}

glm::vec3 Spurv::Tools::GetSharedCorner(Spurv::Tools::Triangle<glm::vec3> const & t1, Spurv::Tools::Triangle<glm::vec3>  const &t2)
{
	glm::vec3 t1p1{ std::get<0>(t1) };
	glm::vec3 t1p2{ std::get<1>(t1) };
	glm::vec3 t1p3{ std::get<2>(t1) };
	glm::vec3 t2p1{ std::get<0>(t2) };
	glm::vec3 t2p2{ std::get<1>(t2) };
	glm::vec3 t2p3{ std::get<2>(t2) };

	if (t1p1 == t2p1)
		return t1p1;
	if (t1p1 == t2p2)
		return t1p1;
	if (t1p1 == t2p3)
		return t1p1;

	if (t1p2 == t2p1)
		return t1p2;
	if (t1p2 == t2p2)
		return t1p2;
	if (t1p2 == t2p3)
		return t1p2;

	if (t1p3 == t2p1)
		return t1p3;
	if (t1p3 == t2p2)
		return t1p3;
	if (t1p3 == t2p3)
		return t1p3;

	LOG(GetSharedCorner, LogLevel::Fatal, "Failed to find shared corner for triangles.");
	return glm::vec3{};
}