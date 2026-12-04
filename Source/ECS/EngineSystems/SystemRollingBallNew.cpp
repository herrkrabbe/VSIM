#include <ECS/EngineSystems/SystemRollingBallNew.h>
#include <ECS/Components/Tags/CPlayerTag.h>
#include <ECS/Components/Terrain/CTriangleTerrain.h>
#include <ECS/Components/Collision/CPhysicsBall.h>
#include <Tools/ComponentUtilities.h>
#include <Tools/Math.h>

namespace
{
using namespace Spurv;
glm::vec3 GetNormalVectorBetweenPlanes(glm::vec3 const & normal1, glm::vec3 const & normal2)
{
	glm::vec3 newPlaneNormal{ normal1 + normal2 };
	newPlaneNormal = glm::normalize(newPlaneNormal);
	return newPlaneNormal;
}

//figure 9.4
glm::vec3 CalculateDistanceFromPlaneToBallCenter(glm::vec3 const & ballCenter, glm::vec3 const & planePoint, glm::vec3 const & planeNormal)
{
	return glm::dot((ballCenter - planePoint), planeNormal) * planeNormal;
}

float SignedAngleBetweenVectors(glm::vec3 const & a, glm::vec3 const & b)
{
	// https://stackoverflow.com/a/16544330
	glm::vec3 normal{};
	glm::vec3 ab{glm::cross(a,b)};
	if(ab.x != 0.f)
	{
		if(ab.x>0.f)
		{
			normal = glm::normalize(ab);
		}
		else
		{
			normal = -glm::normalize(ab);
		}
	}
	else if(ab.z != 0.f)
	{
		if (ab.z > 0.f)
		{
			normal = glm::normalize(ab);
		}
		else
		{
			normal = -glm::normalize(ab);
		}
	}
	else
	{
		if(ab.y == 0.f)
		{
			return 0.f;
		}
		else if(ab.y > 0.f)
		{
			normal = glm::normalize(ab);
		}
		else
		{
			normal = -glm::normalize(ab);
		}
	}
	float dot{glm::dot(a, b)};
	float determinant{glm::dot(normal, ab)};
	return -atan2f(determinant, dot);
}


}

Spurv::SystemRollingBallNew::SystemRollingBallNew() : System("SystemRollingBallNew")
{}

void Spurv::SystemRollingBallNew::Execute(entt::registry &reg, const float & dt)
{
    using namespace Spurv::Components;
    auto terrainView{reg.view<CTriangleTerrain const, CTransform const>()};
    auto ballView{reg.view<CTransform const, CVelocityRotation const, CPhysicsBall const>()};
    for(auto const &&[tEntity, tTerrain, tTransform] : terrainView.each())
    {
        for(auto &&[bEntity, bTransform, bVelocity, bBall] : ballView.each())
        {
            auto triangleInitial{Tools::GetTriangleFromPoint(tTerrain, tTransform.mTranslate, bTransform.mTranslate)};

            if(!TriangleIsValid(triangleInitial))
            {
                auto& newVelocity = reg.patch<CVelocityRotation>(bEntity, [](auto&oldVelocity){oldVelocity = CVelocityRotation{};});
				LOG(NewRollingBall, LogLevel::Warning, "Ball started in invalid triangle for entity: {}", entt::to_entity(bEntity));
                continue;
            }
            glm::vec3 triangleNormalInitial{CreatePlaneNormalVector(std::get<0>(triangleInitial), std::get<1>(triangleInitial), std::get<2>(triangleInitial))};

            Plane trianglePlaneInitial{ triangleNormalInitial, std::get<0>(triangleInitial)};

           
			glm::vec3 newAcceleration{};
			glm::vec3 friction{};
			{
				float distanceToSurface = Tools::DistanceBetweenVectorAndPlane(bTransform.mTranslate, trianglePlaneInitial.GetPointInPlane(), trianglePlaneInitial.GetNormal());
				distanceToSurface -= bBall.mRadius;
				if(distanceToSurface < 0.00001)
				{
					//////////////////////////////
					//gravitational acceleration//
					//////////////////////////////
					newAcceleration =
					{
						triangleNormalInitial.x * triangleNormalInitial.y
						, triangleNormalInitial.y * triangleNormalInitial.y - 1.f
						, triangleNormalInitial.z * triangleNormalInitial.y
					};
					newAcceleration *= gravitationalAcceleration;

					
					{
						////////////
						//friction//
						////////////
						float frictionMagnitude{};
						glm::vec3 frictionAcceleration{};
						float frictionCoefficient{ Tools::GetFrictionFromPoint(tTerrain, tTransform.mTranslate, bTransform.mTranslate) };
						float cosAngle{ abs(glm::dot(triangleNormalInitial, glm::vec3{0.f, 1.f, 0.f})) };

						//The direction of friction is ALWAYS in the opposite direction of the final momentum in the absence of friction,
						// projected onto the surface

						glm::vec3 predictedVelocity{bVelocity.mVelocity + newAcceleration*dt};
						glm::vec3 predictedVelocityOnPlane{ Tools::ProjectVectorOntoPlane(predictedVelocity, triangleNormalInitial) };
						float predictedVelocityOnPlaneMagnitude{ glm::length(predictedVelocityOnPlane) };

						if(predictedVelocityOnPlaneMagnitude != 0.f)
						{
							glm::vec3 frictionDirection{-glm::normalize(predictedVelocityOnPlane)};
							float maxFrictionMagnitude{ frictionCoefficient * cosAngle * gravitationalAcceleration * dt};
							float frictionMagnitude {std::min(maxFrictionMagnitude, predictedVelocityOnPlaneMagnitude)};
							if (frictionMagnitude == predictedVelocityOnPlaneMagnitude)
							{
								LOG(RollingBall, LogLevel::Info, "Ball entering static friction");
							}
							friction = frictionDirection* frictionMagnitude;
						}
					}
				}
				else
				{
					///////////////////
					//ball is falling//
					///////////////////
					newAcceleration =
					{
						0.f,
						-gravitationalAcceleration,
						0.f
					};
				}
			}

			CTransform bTransformOriginal {bTransform};
            reg.patch<CVelocityRotation>(bEntity, [&newAcceleration, &friction, &dt](CVelocityRotation&oldVelocity){
				oldVelocity.mAcceleration = newAcceleration;
				oldVelocity.mVelocity += oldVelocity.mAcceleration*dt + friction;
			});
			reg.patch<CTransform>(bEntity, [&bVelocity, &dt](CTransform& transform)
			{
				transform.mTranslate += bVelocity.mVelocity * dt;
			});

			//////////////////////////////////////
			// Ball-Surface Collision Detection //
			//////////////////////////////////////

			//check if ball has

			auto triangleAfter{ Tools::GetTriangleFromPoint(tTerrain, tTransform.mTranslate, bTransform.mTranslate) };
			if (!TriangleIsValid(triangleAfter))
			{
				auto& newVelocity = reg.patch<CVelocityRotation>(bEntity, [](auto& oldVelocity) {oldVelocity = CVelocityRotation{}; });
				LOG(NewRollingBall, LogLevel::Warning, "Ball has entered invalid triangle for entity: {}", entt::to_entity(bEntity));
				continue;
			}
			glm::vec3 triangleNormalAfter{ CreatePlaneNormalVector(std::get<0>(triangleAfter), std::get<1>(triangleAfter), std::get<2>(triangleAfter)) };
			Plane trianglePlaneAfter{ triangleNormalAfter, std::get<0>(triangleAfter) };

			if(trianglePlaneInitial == trianglePlaneAfter)
			{
				continue;
				float distance = Tools::DistanceBetweenVectorAndPlane(bTransform.mTranslate, trianglePlaneInitial.GetPointInPlane(), trianglePlaneInitial.GetNormal());
				distance -= bBall.mRadius;
				if(distance > 0.f)
				{
					continue;
				}
				glm::vec3 translateAfter{ bTransform.mTranslate };
				glm::vec3 velocityAfter{ bVelocity.mVelocity };

				trianglePlaneInitial.RollBallOnPlaneAfterClipping(translateAfter, velocityAfter, bBall.mRadius, dt);

				reg.patch<CTransform>(bEntity, [&translateAfter](CTransform& transform)
				{
					transform.mTranslate = translateAfter;
				});
				reg.patch<CVelocityRotation>(bEntity, [&velocityAfter](CVelocityRotation& oldVelocity) {
					oldVelocity.mVelocity = velocityAfter;
				});


				continue;
			}
			else
			{
				CorrectBallOnNewPlane(reg, bEntity, bBall.mRadius, trianglePlaneInitial, trianglePlaneAfter,
									  triangleInitial, triangleAfter,
									  bTransform.mTranslate, bVelocity.mVelocity, dt);
				continue;
			}

			//float sinAngleBetweenPlanes
			//{
			//	glm::length( glm::cross(triangleNormalInitial, triangleNormalAfter) ) 
			//	/ 
			//	( glm::length(triangleNormalInitial) * glm::length(triangleNormalAfter) ) 
			//};
			float angleBetweenPlanes = SignedAngleBetweenVectors(triangleNormalInitial, triangleNormalAfter);

			if(angleBetweenPlanes >= 0.f)
			{
				glm::vec3 collisionPlanePoint {Tools::GetSharedCorner(triangleInitial, triangleAfter)};

				//glm::vec3 collisionPlaneNormal //lecture note formula 9.29
				//{
				//	(triangleNormalInitial + triangleNormalAfter) / glm::length(triangleNormalInitial + triangleNormalAfter)
				//};
				glm::vec3 collisionPlaneNormal //lecture note formula 9.29
				{
					glm::normalize(triangleNormalInitial + triangleNormalAfter)
				};

				glm::vec3 distanceCentertoCollisionPlane // formula on page 145
				{
					glm::dot((bTransform.mTranslate - collisionPlanePoint), collisionPlaneNormal) * collisionPlaneNormal
				};
				float signedDistance{ glm::dot(distanceCentertoCollisionPlane, collisionPlaneNormal) };

				if(signedDistance>= bBall.mRadius) //no collision
				{
					continue;
				}

				

				//glm::vec3 velocityAfter{ bVelocity.mVelocity - 2 * glm::dot(bVelocity.mVelocity, collisionPlaneNormal) * collisionPlaneNormal };
				//
				//glm::vec3 adjustedPosition{};
				//{
				//	glm::vec3 term1{((bBall.mRadius - signedDistance) / bBall.mRadius) * bVelocity.mVelocity}; // * dt
				//	
				//	glm::vec3 term2{(signedDistance / bBall.mRadius) * velocityAfter}; // * dt
				//	adjustedPosition = term1 + term2;
				//};

				//reg.patch<CTransform>(bEntity, [&adjustedPosition](CTransform& transform)
				//{
				//	transform.mTranslate += adjustedPosition;
				//});
				//reg.patch<CVelocityRotation>(bEntity, [&velocityAfter](CVelocityRotation& oldVelocity) {
				//	oldVelocity.mVelocity = velocityAfter;
				//});

				Plane collisionPlane{ collisionPlaneNormal, collisionPlanePoint };

				glm::vec3 translateAfter{ bTransform.mTranslate };
				glm::vec3 velocityAfter{ bVelocity.mVelocity };
				collisionPlane.BounceBallOnPlaneAfterClipping(translateAfter, velocityAfter, bBall.mRadius, dt);

				{
				float distanceToNewtranslate = glm::length(translateAfter- bTransformOriginal.mTranslate) - 0.00001f;
				float velocityMagnitude = glm::length(bVelocity.mVelocity);
				if(distanceToNewtranslate > velocityMagnitude)
				{
					LOG(MathError, LogLevel::Warning, "New position is too far from original.");
					translateAfter = bTransform.mTranslate;
					velocityAfter = bVelocity.mVelocity;
					collisionPlane.BounceBallOnPlaneAfterClipping(translateAfter, velocityAfter, bBall.mRadius, dt);
				}
				}

				reg.patch<CTransform>(bEntity, [&translateAfter](CTransform& transform)
				{
					transform.mTranslate = translateAfter;
				});
				reg.patch<CVelocityRotation>(bEntity, [&velocityAfter](CVelocityRotation& oldVelocity) {
					oldVelocity.mVelocity = velocityAfter;
				});
			}
        }
    }
}



void Spurv::SystemRollingBallNew::CorrectBallOnNewPlane(entt::registry& reg, entt::entity bEntity, float radius, Plane const& pInitial, Plane const& pAfter,
														Tools::Triangle<glm::vec3> const& tInitial, Tools::Triangle<glm::vec3> const& tAfter,
														glm::vec3 translate, glm::vec3 velocity, float dt)
{
	using namespace Spurv::Components;
	glm::vec3 initialTranslate{ translate - velocity * dt };
	glm::vec3 collisionPlanePoint{ Tools::GetSharedCorner(tInitial, tAfter)};
	glm::vec3 collisionPlaneNormal //lecture note formula 9.29
	{
		glm::normalize(pInitial.GetNormal() + pAfter.GetNormal())
	};
	glm::vec3 vectorPlaneToInitialCenter{ glm::dot((initialTranslate - collisionPlanePoint), collisionPlaneNormal) * collisionPlaneNormal };
	float distancePlaneToInitialCenter{ glm::dot(vectorPlaneToInitialCenter, collisionPlaneNormal) };

	if(std::abs(distancePlaneToInitialCenter) < radius)
	{
		glm::vec3 direction{ glm::normalize(vectorPlaneToInitialCenter) };
		if(!glm::any(glm::isnan(direction)))
		{
			glm::vec3 adjustby{ glm::normalize(vectorPlaneToInitialCenter) * (radius - std::abs(distancePlaneToInitialCenter))};
			initialTranslate += adjustby;
		}
		else
		{
			LOG(RollingBall, LogLevel::Warning, "Ball was exactly inside collision plane");
		}
	}

	if(distancePlaneToInitialCenter < 0.f)
	{
		collisionPlaneNormal*=-1;
	}

	Plane pCollision{ collisionPlaneNormal , collisionPlanePoint };
	glm::vec3 velocityReflected {velocity -2*glm::dot(collisionPlaneNormal, velocity)* collisionPlaneNormal};
	glm::vec3 vectorPlaneToBallCenter { glm::dot((translate - collisionPlanePoint), collisionPlaneNormal) * collisionPlaneNormal };
	float distancePlaneToBallCenter{glm::dot(vectorPlaneToBallCenter, collisionPlaneNormal)};

	if(distancePlaneToBallCenter >= radius)
	{
		return;
	}

	glm::vec3 adjustPositionBy { (radius - distancePlaneToBallCenter) / radius * velocity + distancePlaneToBallCenter / radius * velocityReflected };
	adjustPositionBy *= dt;
	
	translate = initialTranslate;
	translate += adjustPositionBy; //- velocity*dt;

	{
		glm::vec3 vectorPlaneToBallCenter2{ glm::dot((translate - collisionPlanePoint), collisionPlaneNormal) * collisionPlaneNormal };
		float distancePlaneToBallCenter2{ glm::dot(vectorPlaneToBallCenter2, collisionPlaneNormal) };
		if(distancePlaneToBallCenter2 < radius)
		{
			assert(true);
		}
	}
	
	reg.patch<CVelocityRotation>(bEntity, [&velocityReflected](CVelocityRotation& oldVelocity) {
		oldVelocity.mVelocity = velocityReflected*0.9f;
	});
	reg.patch<CTransform>(bEntity, [&translate](CTransform& transform)
	{
		transform.mTranslate = translate;
	});
}


Spurv::SystemRollingBallNew::Plane::Plane(glm::vec3 normal, glm::vec3 point)
	: mABCD{ CalculateABCD(normal, point) }
{
}

Spurv::SystemRollingBallNew::Plane::Plane(Plane const& plane1, Plane const& plane2, glm::vec3 point)
	: Plane(GetNormalVectorBetweenPlanes (plane1.GetNormal(), plane2.GetNormal()), point)
{
}

void Spurv::SystemRollingBallNew::Plane::BounceBallOnPlaneAfterClipping(glm::vec3 &bTranslate, glm::vec3 &bVelocity, float const &bRadius, const float & dt) const
{
	glm::vec3 const planeNormal{GetNormal()};
    glm::vec3 const initialTranslate{bTranslate - bVelocity*dt};
    glm::vec3 const shiftBy{-planeNormal *std::abs(bRadius)};
	glm::vec3 const shiftedInitialTranslate = initialTranslate + shiftBy;
    glm::vec3 const collisionPoint{Tools::IntersectLineAndPlane(shiftedInitialTranslate, bVelocity*dt, mABCD)};
    glm::vec3 const vectorToCollision{collisionPoint- shiftedInitialTranslate };
    float const distanceBeforeColliding{glm::length(vectorToCollision)};
    float const remainingDistanceAfterColliding{glm::length(bVelocity*dt)-distanceBeforeColliding};
	if (remainingDistanceAfterColliding <= 0.f)
	{
		return;
	}
    glm::vec3 const velocityDirection{glm::normalize(bVelocity)};
    glm::vec3 const reflectedDirection{glm::normalize(velocityDirection - 2.f*glm::dot(velocityDirection, planeNormal)*planeNormal)};

    glm::vec3 bouncedTranslate{collisionPoint-shiftBy+reflectedDirection*remainingDistanceAfterColliding};
    glm::vec3 bouncedVelocity{glm::length(bVelocity)*reflectedDirection};
    bTranslate = bouncedTranslate;
    bVelocity = bouncedVelocity;
}

void Spurv::SystemRollingBallNew::Plane::RollBallOnPlaneAfterClipping(glm::vec3& bTranslate, glm::vec3& bVelocity, float const& bRadius, const float& dt) const
{
	glm::vec3 const planeNormal{ GetNormal() };
	glm::vec3 const initialTranslate{ bTranslate - bVelocity * dt };
	glm::vec3 const shiftBy{ -planeNormal * std::abs(bRadius) };
	glm::vec3 const shiftedInitialTranslate = initialTranslate + shiftBy;
	glm::vec3 const collisionPoint{ Tools::IntersectLineAndPlane(shiftedInitialTranslate, bVelocity * dt, mABCD) };
	glm::vec3 const vectorToCollision{ collisionPoint - shiftedInitialTranslate };
	float const distanceBeforeColliding{ glm::length(vectorToCollision) };
	float const remainingDistanceAfterColliding{ glm::length(bVelocity * dt) - distanceBeforeColliding };
	if (remainingDistanceAfterColliding <= 0.f)
	{
		return;
	}
	glm::vec3 const velocityDirection{ glm::normalize(bVelocity) };
	glm::vec3 const reflectedDirection{ glm::normalize(velocityDirection - glm::dot(velocityDirection, planeNormal) * planeNormal) };

	glm::vec3 rolledTranslate{ collisionPoint - shiftBy + reflectedDirection * remainingDistanceAfterColliding };
	glm::vec3 rolledVelocity{ glm::length(bVelocity) * reflectedDirection };
	bTranslate = rolledTranslate;
	bVelocity = rolledVelocity;
}

bool Spurv::SystemRollingBallNew::Plane::operator==(Plane const& rhs) const
{
	return mABCD == rhs.mABCD;
}

glm::vec4 Spurv::SystemRollingBallNew::Plane::CalculateABCD(glm::vec3 normal, glm::vec3 const & point)
{
	if(glm::length(normal) == 0.f)
	{
		return glm::vec4{};
	}
	normal = glm::normalize(normal);
	float d = - (normal.x*point.x + normal.y*point.y + normal.z*point.z);
	glm::vec4 abcd{normal, d};
	return abcd;
}

