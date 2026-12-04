#pragma once
#include "glm/gtc/constants.hpp"
#include <ECS/System.h>
#include <glm/glm.hpp>
#include <tuple>
#include <Tools/Math.h>


namespace Spurv
{
class SystemRollingBallNew : public System
{
public:
	//gravitation is assumed to be in -y direction.
	float gravitationalAcceleration = 9.81f;
public:
	SystemRollingBallNew();
	virtual void Execute(entt::registry& reg, const float& dt) override;
private:
	inline bool TriangleIsValid(std::tuple<glm::vec3, glm::vec3, glm::vec3> const triangle) const
	{
		auto const& v0 = std::get<0>(triangle);
		auto const& v1 = std::get<1>(triangle);
		auto const& v2 = std::get<2>(triangle);
		if (v0 == v1)
			return 0;
		if (v0 == v2)
			return 0;
		if (v1 == v2)
			return 0;
		if (v0 == glm::zero<glm::vec3>() && v1 == glm::zero<glm::vec3>() && v2 == glm::zero<glm::vec3>())
			return 0;
		if (glm::any(glm::isnan(v0)))
			return 0;
		if (glm::any(glm::isnan(v1)))
			return 0;
		if (glm::any(glm::isnan(v2)))
			return 0;
		return 1;
	}

	inline glm::vec3 CreatePlaneNormalVector(glm::vec3 const& p0, glm::vec3 const& p1, glm::vec3 const& p2) const
	{
		glm::vec3 triangleVectorOne = p1 - p0;
		glm::vec3 triangleVectorTwo = p2 - p0;
		glm::vec3 triangleNormal = glm::cross(triangleVectorTwo, triangleVectorOne);
		triangleNormal = glm::normalize(triangleNormal);
		if (glm::any(glm::isnan(triangleNormal)))
		{
			LOG(NAN_Vector, LogLevel::Error, "Calculated normal of plane is NAN");
		}
		if( triangleNormal.y <= 0.f)
		{
			LOG(TriangleNormal, LogLevel::Warning, "Triangle vector y component for surface is non-positive.");
		}
		return triangleNormal;
	}

	struct Plane
	{
		// Ax + By + Cz + D = 0
		glm::vec4 const mABCD{};
		Plane(glm::vec3 normal, glm::vec3 point);
		Plane(Plane const& plane1, Plane const& plane2, glm::vec3 point);
		inline glm::vec3 GetNormal() const {return mABCD;}
		inline glm::vec3 GetPointInPlane() const {return glm::vec3{0.f, -mABCD.w/mABCD.y, 0.f};}
		void BounceBallOnPlaneAfterClipping(glm::vec3& bTranslate, glm::vec3& bVelocity, float const& bRadius, const float& dt) const;
		void RollBallOnPlaneAfterClipping(glm::vec3& bTranslate, glm::vec3& bVelocity, float const& bRadius, const float& dt) const;
		bool operator==(Plane const& rhs) const;
	private:
		static glm::vec4 CalculateABCD(glm::vec3 normal, glm::vec3 const& point);
	};

	static void CorrectBallOnNewPlane(entt::registry& reg, entt::entity bEntity, float radius, Plane const& pInitial, Plane const& pAfter, Tools::Triangle<glm::vec3> const& tInitial, Tools::Triangle<glm::vec3> const& tAfter, glm::vec3 translate, glm::vec3 velocity, float dt);
	static inline void CorrectBallOnSamePlane(entt::registry& reg, entt::entity bEntity, float radius, Plane const& plane, Tools::Triangle<glm::vec3> const& triangle, glm::vec3 translate, glm::vec3 velocity, float dt)
	{
		CorrectBallOnNewPlane(reg, bEntity, radius, plane, plane, triangle, triangle, translate, velocity, dt);
	}

	float touchGroundEpsilon{ 0.0001f };
};
}

