#include <../../Include/Debug/LineShapes.h>
#include <cmath>
#include <numbers>


std::vector<glm::vec3> Spurv::Debug::MakeBoxLines(const glm::vec3 &halfExtent)
{
    std::vector<glm::vec3> boxCorners;
    boxCorners.emplace_back(-halfExtent.x, -halfExtent.y, -halfExtent.z);
    boxCorners.emplace_back(-halfExtent.x, -halfExtent.y,  halfExtent.z);
    boxCorners.emplace_back( halfExtent.x, -halfExtent.y,  halfExtent.z);
    boxCorners.emplace_back( halfExtent.x, -halfExtent.y, -halfExtent.z);

    boxCorners.emplace_back(-halfExtent.x,  halfExtent.y, -halfExtent.z);
    boxCorners.emplace_back(-halfExtent.x,  halfExtent.y,  halfExtent.z);
    boxCorners.emplace_back( halfExtent.x,  halfExtent.y,  halfExtent.z);
    boxCorners.emplace_back( halfExtent.x,  halfExtent.y, -halfExtent.z);


    std::vector<glm::vec3> boxEdges;
    boxEdges.emplace_back(boxCorners[0]);
    boxEdges.emplace_back(boxCorners[1]);
    boxEdges.emplace_back(boxCorners[1]);
    boxEdges.emplace_back(boxCorners[2]);
    boxEdges.emplace_back(boxCorners[2]);
    boxEdges.emplace_back(boxCorners[3]);
    boxEdges.emplace_back(boxCorners[3]);
    boxEdges.emplace_back(boxCorners[0]);

    boxEdges.emplace_back(boxCorners[4]);
    boxEdges.emplace_back(boxCorners[5]);
    boxEdges.emplace_back(boxCorners[5]);
    boxEdges.emplace_back(boxCorners[6]);
    boxEdges.emplace_back(boxCorners[6]);
    boxEdges.emplace_back(boxCorners[7]);
    boxEdges.emplace_back(boxCorners[7]);
    boxEdges.emplace_back(boxCorners[4]);

    boxEdges.emplace_back(boxCorners[0]);
    boxEdges.emplace_back(boxCorners[4]);
    boxEdges.emplace_back(boxCorners[1]);
    boxEdges.emplace_back(boxCorners[5]);
    boxEdges.emplace_back(boxCorners[2]);
    boxEdges.emplace_back(boxCorners[6]);
    boxEdges.emplace_back(boxCorners[3]);
    boxEdges.emplace_back(boxCorners[7]);

    return boxEdges;
}


std::vector<glm::vec3> Spurv::Debug::MakeSphereLines(float radius, int segments)
{
    std::vector<glm::vec3> spherePoints;
    for (int k = 0; k < segments; k++)
    {
        double thisPointsAngle = 2*std::numbers::pi * k / segments;
        double nextPointsAngle = 2*std::numbers::pi * (k+1) / segments;


        double cosOfThisPoint = std::cos(thisPointsAngle);
        double sinOfThisPoint = std::sin(thisPointsAngle);
        double cosOfNextPoint = std::cos(nextPointsAngle);
        double sinOfNextPoint = std::sin(nextPointsAngle);


        spherePoints.emplace_back(radius*cosOfThisPoint, 0, radius*sinOfThisPoint);
        spherePoints.emplace_back(radius*cosOfNextPoint, 0, radius*sinOfNextPoint);

        spherePoints.emplace_back(0, radius*cosOfThisPoint, radius*sinOfThisPoint);
        spherePoints.emplace_back(0, radius*cosOfNextPoint, radius*sinOfNextPoint);

        spherePoints.emplace_back(radius*cosOfThisPoint, radius*sinOfThisPoint, 0);
        spherePoints.emplace_back(radius*cosOfNextPoint, radius*sinOfNextPoint, 0);
    }
    return spherePoints;
}
