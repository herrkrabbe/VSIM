#include <ECS/EngineSystems/SystemRollingBall.h>
#include <ECS/Components/Tags/CPlayerTag.h>
#include <ECS/Components/Terrain/CTriangleTerrain.h>
#include <ECS/Components/Collision/CPhysicsBall.h>
#include <Tools/ComponentUtilities.h>
#include <Tools/Math.h>

Spurv::SystemRollingBall::SystemRollingBall() : System("SystemRollingBall")
{}

void Spurv::SystemRollingBall::Execute(entt::registry &reg, const float & dt)
{
    using namespace Spurv::Components;
    auto terrainView{reg.view<CTriangleTerrain const, CTransform const>()};
    auto ballView{reg.view<CTransform const, CVelocityRotation const, CPhysicsBall const>()};
    for(auto const &&[tEntity, tTerrain, tTransform] : terrainView.each())
    {
        for(auto &&[bEntity, bTransform, bVelocity, bBall] : ballView.each())
        {
            auto triangle{Tools::GetTriangleFromPoint(tTerrain, tTransform.mTranslate, bTransform.mTranslate)};

            if(!TriangleIsValid(triangle))
            {
                auto& newVelocity = reg.patch<CVelocityRotation>(bEntity, [](auto&oldVelocity){oldVelocity = CVelocityRotation{};});
                continue;
            }
            glm::vec3 triangleNormal{CreatePlaneNormalVector(std::get<0>(triangle), std::get<1>(triangle), std::get<2>(triangle))};

            Plane trianglePlane{triangleNormal, std::get<0>(triangle)};
            float distanceToSurface{glm::length(trianglePlane.PointToOrthogonalProjection(bTransform.mTranslate))};
            //check if clipped
                //if clipped, move position back.
                //project velocity onto triangle, and reflect off of triangle
                //set velocity to reflection
                //move along reflection
            //check if touching surface
            if(distanceToSurface<std::abs(bBall.mRadius))
            {
                CTransform copyTransform{bTransform};
                CVelocityRotation copyVelocity{bVelocity};
                CTransform newTransform{bTransform};
                CVelocityRotation newVelocity{bVelocity};
                trianglePlane.BounceBallOnPlaneAfterClipping(newTransform.mTranslate, newVelocity.mVelocity, bBall.mRadius, dt);
                auto& postPatchTransform = reg.patch<CTransform>(bEntity, [&newTransform](auto&oldTransform){oldTransform = newTransform;});
                newVelocity.mVelocity*=0.80f;
                auto& postPatchVelocity = reg.patch<CVelocityRotation>(bEntity, [&newVelocity](auto&oldVelocity){oldVelocity = newVelocity;});
                distanceToSurface = glm::length(trianglePlane.PointToOrthogonalProjection(bTransform.mTranslate));
            }
            bool isOnSurface{distanceToSurface <= std::abs(bBall.mRadius*touchGroundEpsilon)};
            if(!isOnSurface)
            {
                reg.patch<CVelocityRotation>(bEntity, [& gravConst = gravitationalAcceleration](auto&oldVelocity){oldVelocity.mAcceleration = glm::vec3{0.f, -gravConst, 0.f};});
                continue;
            }

            glm::vec3 newAcceleration =
            {
                triangleNormal.x*triangleNormal.y
                , triangleNormal.y*triangleNormal.y-1.f
                , triangleNormal.z*triangleNormal.y
            };
            newAcceleration *= gravitationalAcceleration;

            reg.patch<CVelocityRotation>(bEntity, [&newAcceleration](auto&oldVelocity){oldVelocity.mAcceleration = newAcceleration;});

        }
    }
}

Spurv::SystemRollingBall::Plane::Plane(glm::vec3 normal, glm::vec3 point)
    : mNormal(glm::normalize(normal)), mPoint(point)
{
    if(glm::any(glm::isnan(mNormal)))
    {
        LOG(Plane, LogLevel::Error, "Plane normal vector is NAN");
    }
}

glm::vec3 Spurv::SystemRollingBall::Plane::PointToOrthogonalProjection(glm::vec3 const & vector) const
{
    glm::vec3 pointZeroShifted = mPoint-vector;
    float const A = mNormal.x;
    float const B = mNormal.y;
    float const C = mNormal.z;
    float const D = mNormal.x*pointZeroShifted.x + mNormal.y*pointZeroShifted.y + mNormal.z*pointZeroShifted.z;
    float const divisor = 1/(A * A + B * B + C * C); //precalculate division for efficiency
    glm::vec3 pointToOrthogonalProjection{};
    pointToOrthogonalProjection.x = A * D * divisor;
    pointToOrthogonalProjection.y = B * D * divisor;
    pointToOrthogonalProjection.z = C * D * divisor;
    return pointToOrthogonalProjection;
}

void Spurv::SystemRollingBall::Plane::BounceBallOnPlaneAfterClipping(glm::vec3 &bTranslate, glm::vec3 &bVelocity, float const &bRadius, const float & dt)
{
    glm::vec3 const initialTranslate{bTranslate - bVelocity*dt};
    glm::vec3 const shiftPlaneBy{mNormal*std::abs(bRadius)};
    glm::vec3 const shiftedPoint{mPoint+shiftPlaneBy};
    glm::vec3 const collisionPoint{Tools::IntersectLineAndPlane(initialTranslate, bVelocity, shiftedPoint, mNormal)};
    glm::vec3 const vectorToCollision{collisionPoint-initialTranslate};
    float const distanceBeforeColliding{glm::length(vectorToCollision)};
    if(distanceBeforeColliding == 0.f)
    {
        return;
    }
    float const remainingDistanceAfterColliding{glm::length(bVelocity*dt)-distanceBeforeColliding};
    glm::vec3 const velocityDirection{glm::normalize(vectorToCollision)};
    glm::vec3 const velocityDirectionOntoNormal{Tools::VectorProjectOntoVector(velocityDirection, mNormal)};
    glm::vec3 const reflectedDirection{velocityDirection-2.f*velocityDirectionOntoNormal};

    glm::vec3 bouncedTranslate{collisionPoint+reflectedDirection*remainingDistanceAfterColliding};
    glm::vec3 bouncedVelocity{glm::length(bVelocity)*reflectedDirection};
    bTranslate = bouncedTranslate;
    bVelocity = bouncedVelocity;
}

