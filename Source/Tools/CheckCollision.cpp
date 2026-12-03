#include <Tools/CheckCollision.h>
#include <Core/Log.h>
#include <Tools/Math.h>

namespace
{
constexpr glm::vec4 const origoPoint = {0.f, 0.f, 0.f, 1.f};
constexpr glm::vec3 const unitX = {1.f, 0.f, 0.f};
constexpr glm::vec3 const unitY = {0.f, 1.f, 0.f};
constexpr glm::vec3 const unitZ = {0.f, 0.f, 1.f};

inline bool CheckCollisionPointSurface(glm::vec3 const & point, glm::vec3 const & surfacePoint, glm::vec3 const & surfaceUnitNormal)
{
    float const distanceToSurface{Spurv::Tools::DistanceBetweenVectorAndPlane(point, surfacePoint, surfaceUnitNormal)};
    return distanceToSurface<=0.f;
}

bool CheckCollisionSphereSurface(glm::vec3 const & transformedSphereCenter, float const & radius, glm::vec3 const & surfacePoint, glm::vec3 const & surfaceUnitVecOne, glm::vec3 const & surfaceUnitVecTwo)
{
    glm::vec3 const surfaceNormal{glm::cross(surfaceUnitVecOne, surfaceUnitVecTwo)};
	glm::vec3 const surfaceUnitNormal{ glm::normalize(surfaceNormal)};
    glm::vec3 const sphereContactPoint{transformedSphereCenter-radius*surfaceUnitNormal};
    return CheckCollisionPointSurface(sphereContactPoint, surfacePoint, surfaceUnitNormal);
}

// 000 -> xyz in order
bool CheckCollisionSphereBox(glm::vec3 const & sphereCenter, float const & radius, glm::vec3 const & boxCorner000, glm::vec3 const & boxCorner100, glm::vec3 const & boxCorner010, glm::vec3 const & boxCorner001)
{
    glm::vec3 const vectorX{boxCorner100-boxCorner000};
    glm::vec3 const vectorY{boxCorner010-boxCorner000};
    glm::vec3 const vectorZ{boxCorner001-boxCorner000};

    unsigned short int overlapCount{0};

    // y cross x
    if(CheckCollisionSphereSurface(sphereCenter, radius, boxCorner000, vectorY, vectorX))
    {
        ++overlapCount;
    }
    // x cross y
    if(CheckCollisionSphereSurface(sphereCenter, radius, boxCorner001, vectorX, vectorY))
    {
        ++overlapCount;
    }

    // z cross y
    if(CheckCollisionSphereSurface(sphereCenter, radius, boxCorner000, vectorZ, vectorY))
    {
        ++overlapCount;
    }
    // y cross z
    if(CheckCollisionSphereSurface(sphereCenter, radius, boxCorner100, vectorY, vectorZ))
    {
        ++overlapCount;
    }


    if(CheckCollisionSphereSurface(sphereCenter, radius, boxCorner000, vectorX, vectorZ))
    {
        ++overlapCount;
    }
    // x cross y
    if(CheckCollisionSphereSurface(sphereCenter, radius, boxCorner010, vectorZ, vectorX))
    {
        ++overlapCount;
    }
    return overlapCount==6;
}

std::pair<float, float> GetMagnitudeRangeAlongDirection(glm::vec3 const & direction, std::array<glm::vec3, 8> const & cube)
{
    float magnitude{glm::dot(direction, cube[0])};
    float min{magnitude};
    float max{magnitude};
    for(size_t i{1}; i<8; ++i)
    {
        glm::vec3 const & point = cube[i];
        magnitude = glm::dot(direction, point);
        if (magnitude < min)
        {
            min = magnitude;
        }
        else if (magnitude > max)
        {
            max = magnitude;
        }
    }
    return {min, max};
}

bool CheckBoxesOverlapInDirection(glm::vec3 const & direction, std::array<glm::vec3, 8> const & boxOne, std::array<glm::vec3, 8> const & boxTwo)
{
    std::pair<float, float> const rangeOne{GetMagnitudeRangeAlongDirection(direction, boxOne)};
    std::pair<float, float> const rangeTwo{GetMagnitudeRangeAlongDirection(direction, boxTwo)};
    return !( (rangeOne.second < rangeTwo.first) && ( rangeOne.first > rangeTwo.second ) );
}
}

namespace Spurv
{
	template<>
	bool Spurv::Tools::CheckCollision<Components::CColliderSphere, Components::CColliderSphere>(Components::CColliderSphere const& first, Components::CColliderSphere const& second, glm::mat4 const& firstTransform, glm::mat4 const& secondTransform)
	{
		glm::vec4 firstPoint{ firstTransform * origoPoint };
		glm::vec4 secondPoint{ secondTransform * origoPoint };
		glm::vec4 delta{ secondPoint - firstPoint };
		float distanceSquared{ glm::dot(delta, delta) };
		float radiusSquaredSum{ first.mRadius * first.mRadius + second.mRadius * second.mRadius };
		return distanceSquared <= radiusSquaredSum;
	}
	template<>
	bool Spurv::Tools::CheckCollision<Components::CColliderSphere, Components::CColliderAABB>(Components::CColliderSphere const& first, Components::CColliderAABB const& second, glm::mat4 const& firstTransform, glm::mat4 const& secondTransform)
	{
		glm::vec3 const sphereCenter{ firstTransform * origoPoint };
		glm::vec3 const boxCenter{ secondTransform * origoPoint };
		glm::vec3 const boxCorner000{ boxCenter - second.mHalfExtent };
		glm::vec3 const boxCorner100{ boxCorner000.x + second.mHalfExtent.x * 2.f, boxCorner000.y, boxCorner000.z };
		glm::vec3 const boxCorner010{ boxCorner000.x, boxCorner000.y + second.mHalfExtent.y * 2.f, boxCorner000.z };
		glm::vec3 const boxCorner001{ boxCorner000.x, boxCorner000.y, boxCorner000.z + second.mHalfExtent.z * 2.f };
		return CheckCollisionSphereBox(sphereCenter, first.mRadius, boxCorner000, boxCorner100, boxCorner010, boxCorner001);
	}
	template<>
	bool Spurv::Tools::CheckCollision<Components::CColliderSphere, Components::CColliderOBB>(Components::CColliderSphere const& first, Components::CColliderOBB const& second, glm::mat4 const& firstTransform, glm::mat4 const& secondTransform)
	{
		glm::vec3 const sphereCenter{ firstTransform * origoPoint };

		glm::vec4 const boxCorner000Untransformed{ -second.mHalfExtent, 1.f };
		glm::vec4 const boxCorner100Untransformed{ boxCorner000Untransformed.x + second.mHalfExtent.x * 2.f, boxCorner000Untransformed.y, boxCorner000Untransformed.z, 1.f };
		glm::vec4 const boxCorner010Untransformed{ boxCorner000Untransformed.x, boxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, boxCorner000Untransformed.z, 1.f };
		glm::vec4 const boxCorner001Untransformed{ boxCorner000Untransformed.x, boxCorner000Untransformed.y, boxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };

		glm::vec3 const boxCorner000{ secondTransform * boxCorner000Untransformed };
		glm::vec3 const boxCorner100{ secondTransform * boxCorner100Untransformed };
		glm::vec3 const boxCorner010{ secondTransform * boxCorner010Untransformed };
		glm::vec3 const boxCorner001{ secondTransform * boxCorner001Untransformed };
		return CheckCollisionSphereBox(sphereCenter, first.mRadius, boxCorner000, boxCorner100, boxCorner010, boxCorner001);
	}

	template<>
	bool Spurv::Tools::CheckCollision<Components::CColliderAABB, Components::CColliderAABB>(Components::CColliderAABB const& first, Components::CColliderAABB const& second, glm::mat4 const& firstTransform, glm::mat4 const& secondTransform)
	{
		glm::vec3 const firstBoxCenter{ firstTransform * origoPoint };

		glm::vec3 const firstBoxCorner000{ firstBoxCenter - first.mHalfExtent };
		glm::vec3 const firstBoxCorner100{ firstBoxCorner000.x + first.mHalfExtent.x * 2.f, firstBoxCorner000.y, firstBoxCorner000.z };
		glm::vec3 const firstBoxCorner010{ firstBoxCorner000.x, firstBoxCorner000.y + first.mHalfExtent.y * 2.f, firstBoxCorner000.z };
		glm::vec3 const firstBoxCorner001{ firstBoxCorner000.x, firstBoxCorner000.y, firstBoxCorner000.z + first.mHalfExtent.z * 2.f };
		glm::vec3 const firstBoxCorner111{ firstBoxCorner000.x + first.mHalfExtent.x * 2.f, firstBoxCorner000.y + first.mHalfExtent.y * 2.f, firstBoxCorner000.z + first.mHalfExtent.z * 2.f };
		glm::vec3 const firstBoxCorner101{ firstBoxCorner000.x + first.mHalfExtent.x * 2.f, firstBoxCorner000.y, firstBoxCorner000.z + first.mHalfExtent.z * 2.f };
		glm::vec3 const firstBoxCorner011{ firstBoxCorner000.x, firstBoxCorner000.y + first.mHalfExtent.y * 2.f, firstBoxCorner000.z + first.mHalfExtent.z * 2.f };
		glm::vec3 const firstBoxCorner110{ firstBoxCorner000.x + first.mHalfExtent.y * 2.f, firstBoxCorner000.y + first.mHalfExtent.y * 2.f, firstBoxCorner000.z };
		std::array<glm::vec3, 8> firstBox = { firstBoxCorner000, firstBoxCorner100, firstBoxCorner010, firstBoxCorner001, firstBoxCorner111, firstBoxCorner101, firstBoxCorner011, firstBoxCorner110 };

		glm::vec3 const secondBoxCenter{ secondTransform * origoPoint };

		glm::vec3 const secondBoxCorner000{ secondBoxCenter - second.mHalfExtent };
		glm::vec3 const secondBoxCorner100{ secondBoxCorner000.x + second.mHalfExtent.x * 2.f, secondBoxCorner000.y, secondBoxCorner000.z };
		glm::vec3 const secondBoxCorner010{ secondBoxCorner000.x, secondBoxCorner000.y + second.mHalfExtent.y * 2.f, secondBoxCorner000.z };
		glm::vec3 const secondBoxCorner001{ secondBoxCorner000.x, secondBoxCorner000.y, secondBoxCorner000.z + second.mHalfExtent.z * 2.f };
		glm::vec3 const secondBoxCorner111{ secondBoxCorner000.x + second.mHalfExtent.x * 2.f, secondBoxCorner000.y + second.mHalfExtent.y * 2.f, secondBoxCorner000.z + second.mHalfExtent.z * 2.f };
		glm::vec3 const secondBoxCorner101{ secondBoxCorner000.x + second.mHalfExtent.x * 2.f, secondBoxCorner000.y, secondBoxCorner000.z + second.mHalfExtent.z * 2.f };
		glm::vec3 const secondBoxCorner011{ secondBoxCorner000.x, secondBoxCorner000.y + second.mHalfExtent.y * 2.f, secondBoxCorner000.z + second.mHalfExtent.z * 2.f };
		glm::vec3 const secondBoxCorner110{ secondBoxCorner000.x + second.mHalfExtent.y * 2.f, secondBoxCorner000.y + second.mHalfExtent.y * 2.f, secondBoxCorner000.z };
		std::array<glm::vec3, 8> const secondBox{ secondBoxCorner000, secondBoxCorner100, secondBoxCorner010, secondBoxCorner001, secondBoxCorner111, secondBoxCorner101, secondBoxCorner011, secondBoxCorner110 };

		if (!CheckBoxesOverlapInDirection(unitX, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(unitY, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(unitZ, firstBox, secondBox))
		{
			return false;
		}
		return true;
	}
	template<>
	bool Spurv::Tools::CheckCollision<Components::CColliderAABB, Components::CColliderOBB>(Components::CColliderAABB const& first, Components::CColliderOBB const& second, glm::mat4 const& firstTransform, glm::mat4 const& secondTransform)
	{
		glm::vec3 const firstBoxCenter{ firstTransform * origoPoint };

		glm::vec3 const firstBoxCorner000{ firstBoxCenter - first.mHalfExtent };
		glm::vec3 const firstBoxCorner100{ firstBoxCorner000.x + first.mHalfExtent.x * 2.f, firstBoxCorner000.y, firstBoxCorner000.z };
		glm::vec3 const firstBoxCorner010{ firstBoxCorner000.x, firstBoxCorner000.y + first.mHalfExtent.y * 2.f, firstBoxCorner000.z };
		glm::vec3 const firstBoxCorner001{ firstBoxCorner000.x, firstBoxCorner000.y, firstBoxCorner000.z + first.mHalfExtent.z * 2.f };
		glm::vec3 const firstBoxCorner111{ firstBoxCorner000.x + first.mHalfExtent.x * 2.f, firstBoxCorner000.y + first.mHalfExtent.y * 2.f, firstBoxCorner000.z + first.mHalfExtent.z * 2.f };
		glm::vec3 const firstBoxCorner101{ firstBoxCorner000.x + first.mHalfExtent.x * 2.f, firstBoxCorner000.y, firstBoxCorner000.z + first.mHalfExtent.z * 2.f };
		glm::vec3 const firstBoxCorner011{ firstBoxCorner000.x, firstBoxCorner000.y + first.mHalfExtent.y * 2.f, firstBoxCorner000.z + first.mHalfExtent.z * 2.f };
		glm::vec3 const firstBoxCorner110{ firstBoxCorner000.x + first.mHalfExtent.y * 2.f, firstBoxCorner000.y + first.mHalfExtent.y * 2.f, firstBoxCorner000.z };
		std::array<glm::vec3, 8> const firstBox{ firstBoxCorner000, firstBoxCorner100, firstBoxCorner010, firstBoxCorner001, firstBoxCorner111, firstBoxCorner101, firstBoxCorner011, firstBoxCorner110 };

		glm::vec4 const secondBoxCorner000Untransformed{ -second.mHalfExtent, 1.f };
		glm::vec4 const secondBoxCorner100Untransformed{ secondBoxCorner000Untransformed.x + second.mHalfExtent.x * 2.f, secondBoxCorner000Untransformed.y, secondBoxCorner000Untransformed.z, 1.f };
		glm::vec4 const secondBoxCorner010Untransformed{ secondBoxCorner000Untransformed.x, secondBoxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.z, 1.f };
		glm::vec4 const secondBoxCorner001Untransformed{ secondBoxCorner000Untransformed.x, secondBoxCorner000Untransformed.y, secondBoxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const secondBoxCorner111Untransformed{ secondBoxCorner000Untransformed.x + second.mHalfExtent.x * 2.f, secondBoxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const secondBoxCorner101Untransformed{ secondBoxCorner000Untransformed.x + second.mHalfExtent.x * 2.f, secondBoxCorner000Untransformed.y, secondBoxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const secondBoxCorner011Untransformed{ secondBoxCorner000Untransformed.x, secondBoxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const secondBoxCorner110Untransformed{ secondBoxCorner000Untransformed.x + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.z, 1.f };

		glm::vec3 const secondBoxCorner000{ secondTransform * secondBoxCorner000Untransformed };
		glm::vec3 const secondBoxCorner100{ secondTransform * secondBoxCorner100Untransformed };
		glm::vec3 const secondBoxCorner010{ secondTransform * secondBoxCorner010Untransformed };
		glm::vec3 const secondBoxCorner001{ secondTransform * secondBoxCorner001Untransformed };
		glm::vec3 const secondBoxCorner111{ secondTransform * secondBoxCorner111Untransformed };
		glm::vec3 const secondBoxCorner101{ secondTransform * secondBoxCorner101Untransformed };
		glm::vec3 const secondBoxCorner011{ secondTransform * secondBoxCorner011Untransformed };
		glm::vec3 const secondBoxCorner110{ secondTransform * secondBoxCorner110Untransformed };

		std::array<glm::vec3, 8> const secondBox{ secondBoxCorner000, secondBoxCorner100, secondBoxCorner010, secondBoxCorner001, secondBoxCorner111, secondBoxCorner101, secondBoxCorner011, secondBoxCorner110 };

		glm::vec3 const secondDirectionX{ secondBoxCorner100 - secondBoxCorner000 };
		glm::vec3 const secondDirectionY{ secondBoxCorner010 - secondBoxCorner000 };
		glm::vec3 const secondDirectionZ{ secondBoxCorner001 - secondBoxCorner000 };

		if (!CheckBoxesOverlapInDirection(unitX, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(unitY, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(unitZ, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(secondDirectionX, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(secondDirectionY, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(secondDirectionZ, firstBox, secondBox))
		{
			return false;
		}
		return true;
	}

	template<>
	bool Spurv::Tools::CheckCollision<Components::CColliderOBB, Components::CColliderOBB>(Components::CColliderOBB const& first, Components::CColliderOBB const& second, glm::mat4 const& firstTransform, glm::mat4 const& secondTransform)
	{
		glm::vec4 const firstBoxCorner000Untransformed{ -first.mHalfExtent, 1.f };
		glm::vec4 const firstBoxCorner100Untransformed{ firstBoxCorner000Untransformed.x + first.mHalfExtent.x * 2.f, firstBoxCorner000Untransformed.y, firstBoxCorner000Untransformed.z, 1.f };
		glm::vec4 const firstBoxCorner010Untransformed{ firstBoxCorner000Untransformed.x, firstBoxCorner000Untransformed.y + first.mHalfExtent.y * 2.f, firstBoxCorner000Untransformed.z, 1.f };
		glm::vec4 const firstBoxCorner001Untransformed{ firstBoxCorner000Untransformed.x, firstBoxCorner000Untransformed.y, firstBoxCorner000Untransformed.z + first.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const firstBoxCorner111Untransformed{ firstBoxCorner000Untransformed.x + first.mHalfExtent.x * 2.f, firstBoxCorner000Untransformed.y + first.mHalfExtent.y * 2.f, firstBoxCorner000Untransformed.z + first.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const firstBoxCorner101Untransformed{ firstBoxCorner000Untransformed.x + first.mHalfExtent.x * 2.f, firstBoxCorner000Untransformed.y, firstBoxCorner000Untransformed.z + first.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const firstBoxCorner011Untransformed{ firstBoxCorner000Untransformed.x, firstBoxCorner000Untransformed.y + first.mHalfExtent.y * 2.f, firstBoxCorner000Untransformed.z + first.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const firstBoxCorner110Untransformed{ firstBoxCorner000Untransformed.x + first.mHalfExtent.y * 2.f, firstBoxCorner000Untransformed.y + first.mHalfExtent.y * 2.f, firstBoxCorner000Untransformed.z, 1.f };

		glm::vec3 const firstBoxCorner000{ firstTransform * firstBoxCorner000Untransformed };
		glm::vec3 const firstBoxCorner100{ firstTransform * firstBoxCorner100Untransformed };
		glm::vec3 const firstBoxCorner010{ firstTransform * firstBoxCorner010Untransformed };
		glm::vec3 const firstBoxCorner001{ firstTransform * firstBoxCorner001Untransformed };
		glm::vec3 const firstBoxCorner111{ firstTransform * firstBoxCorner111Untransformed };
		glm::vec3 const firstBoxCorner101{ firstTransform * firstBoxCorner101Untransformed };
		glm::vec3 const firstBoxCorner011{ firstTransform * firstBoxCorner011Untransformed };
		glm::vec3 const firstBoxCorner110{ firstTransform * firstBoxCorner110Untransformed };

		std::array<glm::vec3, 8> const firstBox{ firstBoxCorner000, firstBoxCorner100, firstBoxCorner010, firstBoxCorner001, firstBoxCorner111, firstBoxCorner101, firstBoxCorner011, firstBoxCorner110 };

		glm::vec3 const firstDirectionX{ firstBoxCorner100 - firstBoxCorner000 };
		glm::vec3 const firstDirectionY{ firstBoxCorner010 - firstBoxCorner000 };
		glm::vec3 const firstDirectionZ{ firstBoxCorner001 - firstBoxCorner000 };

		glm::vec4 const secondBoxCorner000Untransformed{ -second.mHalfExtent, 1.f };
		glm::vec4 const secondBoxCorner100Untransformed{ secondBoxCorner000Untransformed.x + second.mHalfExtent.x * 2.f, secondBoxCorner000Untransformed.y, secondBoxCorner000Untransformed.z, 1.f };
		glm::vec4 const secondBoxCorner010Untransformed{ secondBoxCorner000Untransformed.x, secondBoxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.z, 1.f };
		glm::vec4 const secondBoxCorner001Untransformed{ secondBoxCorner000Untransformed.x, secondBoxCorner000Untransformed.y, secondBoxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const secondBoxCorner111Untransformed{ secondBoxCorner000Untransformed.x + second.mHalfExtent.x * 2.f, secondBoxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const secondBoxCorner101Untransformed{ secondBoxCorner000Untransformed.x + second.mHalfExtent.x * 2.f, secondBoxCorner000Untransformed.y, secondBoxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const secondBoxCorner011Untransformed{ secondBoxCorner000Untransformed.x, secondBoxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.z + second.mHalfExtent.z * 2.f, 1.f };
		glm::vec4 const secondBoxCorner110Untransformed{ secondBoxCorner000Untransformed.x + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.y + second.mHalfExtent.y * 2.f, secondBoxCorner000Untransformed.z, 1.f };

		glm::vec3 const secondBoxCorner000{ secondTransform * secondBoxCorner000Untransformed };
		glm::vec3 const secondBoxCorner100{ secondTransform * secondBoxCorner100Untransformed };
		glm::vec3 const secondBoxCorner010{ secondTransform * secondBoxCorner010Untransformed };
		glm::vec3 const secondBoxCorner001{ secondTransform * secondBoxCorner001Untransformed };
		glm::vec3 const secondBoxCorner111{ secondTransform * secondBoxCorner111Untransformed };
		glm::vec3 const secondBoxCorner101{ secondTransform * secondBoxCorner101Untransformed };
		glm::vec3 const secondBoxCorner011{ secondTransform * secondBoxCorner011Untransformed };
		glm::vec3 const secondBoxCorner110{ secondTransform * secondBoxCorner110Untransformed };

		std::array<glm::vec3, 8> const secondBox{ secondBoxCorner000, secondBoxCorner100, secondBoxCorner010, secondBoxCorner001, secondBoxCorner111, secondBoxCorner101, secondBoxCorner011, secondBoxCorner110 };

		glm::vec3 const secondDirectionX{ secondBoxCorner100 - secondBoxCorner000 };
		glm::vec3 const secondDirectionY{ secondBoxCorner010 - secondBoxCorner000 };
		glm::vec3 const secondDirectionZ{ secondBoxCorner001 - secondBoxCorner000 };

		if (!CheckBoxesOverlapInDirection(firstDirectionX, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(firstDirectionY, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(firstDirectionZ, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(secondDirectionX, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(secondDirectionY, firstBox, secondBox))
		{
			return false;
		}
		if (!CheckBoxesOverlapInDirection(secondDirectionZ, firstBox, secondBox))
		{
			return false;
		}

		return true;
	}

}

