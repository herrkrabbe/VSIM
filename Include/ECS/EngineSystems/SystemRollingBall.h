#ifndef SYSTEMROLLINGBALL_H
#define SYSTEMROLLINGBALL_H

#include "glm/gtc/constants.hpp"
#include <ECS/System.h>
#include <glm/glm.hpp>
#include <tuple>


namespace Spurv
{
class SystemRollingBall : public System
{
public:
    //gravitation is assumed to be in -y direction.
    float gravitationalAcceleration = 9.81f;
public:
    SystemRollingBall();
    virtual void Execute(entt::registry &reg, const float & dt) override;
private:
    inline bool TriangleIsValid(std::tuple<glm::vec3, glm::vec3, glm::vec3> const triangle) const
    {
        auto const & v0 = std::get<0>(triangle);
        auto const & v1 = std::get<1>(triangle);
        auto const & v2 = std::get<2>(triangle);
        if(v0 == v1)
            return 0;
        if(v0 == v2)
            return 0;
        if(v1 == v2)
            return 0;
        if(v0 == glm::zero<glm::vec3>() && v1 == glm::zero<glm::vec3>() && v2 == glm::zero<glm::vec3>())
            return 0;
        if(glm::any(glm::isnan(v0)))
            return 0;
        if(glm::any(glm::isnan(v1)))
            return 0;
        if(glm::any(glm::isnan(v2)))
            return 0;
        return 1;
    }
    inline glm::vec3 CreatePlaneNormalVector(glm::vec3 const & p0, glm::vec3 const & p1, glm::vec3 const & p2) const
    {
        glm::vec3 triangleVectorOne = p1 - p0;
        glm::vec3 triangleVectorTwo = p2 - p0;
        glm::vec3 triangleNormal = glm::cross(triangleVectorTwo, triangleVectorOne);
        triangleNormal = glm::normalize(triangleNormal);
        if(glm::any(glm::isnan(triangleNormal)))
        {
            LOG(NAN_Vector, LogLevel::Error, "Calculated normal of plane is NAN");
        }
        return triangleNormal;
    }
    struct Plane
    {
        // Ax + By + Cz = D
        glm::vec3 const mNormal;
        glm::vec3 const mPoint;
        Plane(glm::vec3 normal, glm::vec3 point);
        glm::vec3 PointToOrthogonalProjection(glm::vec3 const & point) const;
        void BounceBallOnPlaneAfterClipping(glm::vec3 & bTranslate, glm::vec3 & bVelocity, float const & bRadius, const float & dt);
    };

    float touchGroundEpsilon{1.0f};
};
}
#endif // SYSTEMROLLINGBALL_H
