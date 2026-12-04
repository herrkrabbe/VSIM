#include <Tools/ComponentUtilities.h>
#include <Tools/Math.h>
#include <cmath>
#include <Core/Log.h>

#include <glm/ext/matrix_transform.hpp>
#include <Asset/MeshData.h>
#include <queue>

namespace
{
void UnsafeRemoveChildFromOldParent(entt::registry& reg, entt::entity oldParent, entt::entity child)
{
    auto const componentParentOld = reg.get<Spurv::Components::CParent>(oldParent);
    reg.patch<Spurv::Components::CParent>(oldParent, [child](auto& componentParentOld){std::erase(componentParentOld.mChildren, child);}); //erases child value from old parent, and removes gaps.
    if(!componentParentOld.mChildren.size())
    {
        reg.remove<Spurv::Components::CParent>(oldParent);
        if(reg.orphan(oldParent))
        {
            reg.destroy(oldParent);
        }
    }
}
}

Spurv::Tools::Triangle<glm::vec3> Spurv::Tools::GetTriangleFromPoint(
    Spurv::Components::CTriangleTerrain const & terrain
    , glm::vec3 const & terrainTranslate
    , glm::vec3 point)
{
    using Barycentric = std::tuple<float, float, float>;
    //assumes each quad is 1 square unit, 1 unit in each of X and Z. the units are affected by scale of the terrainTransform
    //
    //assumes the minX, minZ vertex is at 0, Y, 0 before transform is applied.

    //determine how many vertices to store in each of X and Z. 1 square unit to 1 vertex

    point -= terrainTranslate;

    std::tuple<glm::vec3, glm::vec3, glm::vec3> returnValue = {glm::vec3(), glm::vec3(), glm::vec3()};

    bool bPointInTerrainXZ = 1;
    if(point.x < 0)
    {
        bPointInTerrainXZ = 0;
    }
    else if(point.x > terrain.mNumVerticesX-1)
    {
        bPointInTerrainXZ = 0;
    }
    else if(point.z < 0)
    {
        bPointInTerrainXZ = 0;
    }
    else if(point.z > terrain.mNumVerticesZ-1)
    {
        bPointInTerrainXZ = 0;
    }

    if(!bPointInTerrainXZ)
    {
        return returnValue;
    }

    bool bPointIsOnUpperBorderX{0};
    bool bPointIsOnUpperBorderZ{0};
    if (point.x == static_cast<float>(terrain.mNumVerticesX-1))
    {
        bPointIsOnUpperBorderX = 1;
    }
    if(point.z == static_cast<float>(terrain.mNumVerticesZ-1))
    {
        bPointIsOnUpperBorderZ = 1;
    }

    auto const indexBottomLeftPreCast{(std::floor(point.x)-bPointIsOnUpperBorderX) + terrain.mNumVerticesX*(std::floor(point.z)-bPointIsOnUpperBorderZ)};
    size_t const indexBottomLeft    = static_cast<size_t const>(indexBottomLeftPreCast);
    size_t const indexBottomRight   = indexBottomLeft+1;
    size_t const indexTopRight      = indexBottomRight+terrain.mNumVerticesX;
    size_t const indexTopLeft       = indexTopRight-1;

    float x{std::floor(point.x)-bPointIsOnUpperBorderX};
    float y{terrain.mHeightValues.at(indexBottomLeft)};
    float z{std::floor(point.z)-bPointIsOnUpperBorderZ};

    glm::vec3 vertexBottomLeft  = {x, y, z};
    glm::vec3 vertexBottomRight = {vertexBottomLeft.x+1, terrain.mHeightValues.at(indexBottomRight), vertexBottomLeft.z};
    glm::vec3 vertexTopRight    = {vertexBottomLeft.x+1, terrain.mHeightValues.at(indexTopRight), vertexBottomLeft.z+1};
    glm::vec3 vertexTopLeft     = {vertexBottomLeft.x, terrain.mHeightValues.at(indexTopLeft), vertexBottomLeft.z+1};

    bool bFoundTriangle = 0;

    glm::vec2 const point2D = {point.x, point.z};
    glm::vec2 const vertexBottomLeft2D = {vertexBottomLeft.x, vertexBottomLeft.z};
    glm::vec2 const vertexBottomRight2D = {vertexBottomRight.x, vertexBottomRight.z};
    glm::vec2 const vertexTopRight2D = {vertexTopRight.x, vertexTopRight.z};
    glm::vec2 const vertexTopLeft2D  = {vertexTopLeft.x, vertexTopLeft.z};



    Barycentric barycentricOne = Spurv::Tools::Barysentric2D(vertexBottomLeft2D, vertexTopLeft2D, vertexTopRight2D, point2D);
    Barycentric barycentricTwo = Spurv::Tools::Barysentric2D(vertexTopRight2D, vertexBottomRight2D, vertexBottomLeft2D, point2D);

    if(std::get<0>(barycentricOne) >= 0 && std::get<1>(barycentricOne) >= 0 && std::get<2>(barycentricOne) >= 0)
    {
        bFoundTriangle = 1;
        returnValue = {vertexBottomLeft, vertexTopRight, vertexTopLeft,};
    }
    else if(std::get<0>(barycentricTwo) >= 0 && std::get<1>(barycentricTwo) >= 0 && std::get<2>(barycentricTwo) >= 0)
    {
        bFoundTriangle = 1;
        returnValue = {vertexBottomLeft, vertexBottomRight, vertexTopRight};
    }

    if(!bFoundTriangle)
    {
        LOG(TriangleTerrain, Spurv::LogLevel::Error, "Failed To find triangle from Barycentric. Error in math.");
    }

    return returnValue;
}

float Spurv::Tools::GetFrictionFromPoint(Components::CTriangleTerrain const& terrain, glm::vec3 const& terrainTranslate, glm::vec3 point)
{
	point -= terrainTranslate;

	bool bPointInTerrainXZ = 1;
	if (point.x < 0)
	{
		bPointInTerrainXZ = 0;
	}
	else if (point.x > terrain.mNumVerticesX - 1)
	{
		bPointInTerrainXZ = 0;
	}
	else if (point.z < 0)
	{
		bPointInTerrainXZ = 0;
	}
	else if (point.z > terrain.mNumVerticesZ - 1)
	{
		bPointInTerrainXZ = 0;
	}

	if (!bPointInTerrainXZ)
	{
		LOG(Friction, LogLevel::Warning, "Returned friction for when point is outside terrain bounds.");
		return terrain.mFrictionStandard;
	}

	bool bPointIsOnUpperBorderX{ 0 };
	bool bPointIsOnUpperBorderZ{ 0 };
	if (point.x == static_cast<float>(terrain.mNumVerticesX - 1))
	{
		bPointIsOnUpperBorderX = 1;
	}
	if (point.z == static_cast<float>(terrain.mNumVerticesZ - 1))
	{
		bPointIsOnUpperBorderZ = 1;
	}

	bool bUseHighFriction{ point.x <= terrain.mFrictionXEnd && point.z <= terrain.mFrictionYEnd };

	if (bUseHighFriction)
	{
		return terrain.mFrictionHigh;
	}
	else
	{
		return terrain.mFrictionStandard;
	}
}

Spurv::Rendering::Internal::MeshData Spurv::Tools::CreateMeshFromTriangleTerrain(const Components::CTriangleTerrain &terrain, std::string name)
{
    size_t const & numVerticesX = terrain.mNumVerticesX;
    size_t const & numVerticesZ = terrain.mNumVerticesZ;
    size_t const sizeVertices = terrain.mHeightValues.size();
    size_t const numQuadsX = terrain.mNumVerticesX-1;
    size_t const numQuadsZ = terrain.mNumVerticesZ-1;
    size_t const numQuads = numQuadsX + numQuadsZ;
    size_t sizeIndeces = 6*numQuads;

    std::vector<Rendering::Internal::Vertex> vertexBuffer = std::vector<Rendering::Internal::Vertex>(sizeVertices, glm::vec3());
    std::vector<unsigned int> indexBuffer;
    indexBuffer.reserve(sizeIndeces);

    float g = 1.f;

    for(size_t i = 0; i < sizeVertices; i++)
    {
        //assume vertices being on while numbers larger than or equal to zero in X and Z
        size_t valX = i % numVerticesX;
        size_t valZ = (i-valX)/numVerticesX;

        float x = static_cast<float>(valX);
        float y = terrain.mHeightValues.at(i);
        float z = static_cast<float>(valZ);
        glm::vec3 pos = glm::vec3(x, y, z);

        float u = ((float)valX) / (-1 + (float)numVerticesX);
        float v = ((float)valZ) / (-1 + (float)numVerticesZ);
        glm::vec2 uv = glm::vec2(u, v);

		Rendering::Internal::Vertex ver = { pos, glm::vec3(0.0f), uv };

        vertexBuffer.at(i) = ver;

        if(valX == numVerticesX-1)
        {
            continue;
        }
        if(valZ == numVerticesZ-1)
        {
            continue;
        }
        size_t const indexBottomLeft    = i;
        size_t const indexBottomRight   = indexBottomLeft+1;
        size_t const indexTopRight      = indexBottomRight+numVerticesX;
        size_t const indexTopLeft       = indexTopRight-1;

        indexBuffer.push_back(indexBottomLeft   );
        indexBuffer.push_back(indexTopLeft      );
        indexBuffer.push_back(indexTopRight     );

        indexBuffer.push_back(indexTopRight     );
        indexBuffer.push_back(indexBottomRight  );
        indexBuffer.push_back(indexBottomLeft   );
    }

	Rendering::Internal::MeshData triangleTerrainMeshData(vertexBuffer, indexBuffer, name);
	Rendering::Internal::CalculateNormals(triangleTerrainMeshData);
	return triangleTerrainMeshData;
}

glm::mat4 Spurv::Tools::GetMatrix(Spurv::Components::CTransform const &transform)
{
    return transform.GetPreviousTransform();
}

glm::mat4 Spurv::Tools::GetWorldMatrix(const entt::registry &registry, entt::entity entity)
{
    const Components::CTransform& entityTransform = registry.get<Components::CTransform>(entity);
    glm::mat4 world = GetMatrix(entityTransform);
    return world;
}


std::pair<Spurv::Components::CParent const*, Spurv::Components::CChild const*> Spurv::Tools::Reparent(entt::registry &reg, entt::entity parent, entt::entity child)
{
    std::pair<Spurv::Components::CParent const*, Spurv::Components::CChild const*> returnVal{nullptr, nullptr};

    if(!reg.valid(child))
    {
        LOG(Relation, LogLevel::Warning, "Child entity invalid");
        return returnVal;
    }
    if(!reg.valid(parent))
    {
        Unparent(reg, child);
        return returnVal;
    }

    //get or emplace parent component to new parent
    //get or emplace child component to child
    //Check if child is child
        //check if child is child of new parent
            //return
        //get old parent
        //remove child from old parent
        //check if old parent is empty
            //remove parent component from old parent
    // set child parent to new parent
    // add child to new parent's children


    auto const & componentParentNew = reg.get_or_emplace<Components::CParent>(parent);
    auto const & componentChild = reg.get_or_emplace<Components::CChild>(child);
    returnVal.first = &componentParentNew;
    returnVal.second = &componentChild;

    if(reg.valid(componentChild.mParent))
    {
        if(componentChild.mParent == parent)
        {
            return returnVal;
        }
        entt::entity oldParent = componentChild.mParent;
        if (reg.valid(oldParent)) //can only destroy valid entities later
        {
            Components::CParent* componentParentOld = reg.try_get<Components::CParent>(oldParent);
            if(componentParentOld)
            {
                UnsafeRemoveChildFromOldParent(reg, oldParent, child);
            }
        }
    }
    reg.patch<Components::CChild>(child, [parent](auto& childComponent){childComponent.mParent = parent;});
    reg.patch<Components::CParent>(parent, [child](auto& parentComponent){parentComponent.mChildren.push_back(child);});
    return returnVal;
}

void Spurv::Tools::Unparent(entt::registry &reg, entt::entity child)
{
    //TODO implement unparenting a child
    if(reg.valid(child))
    {
        LOG(Relation, LogLevel::Warning, "Attempting to unparenting invalid entity");
        return;
    }
    auto const * childComponent = reg.try_get<Components::CChild>(child);
    if(!childComponent)
    {
        LOG(Relation, LogLevel::Warning, "Attempting to unparent non-child entity");
        return;
    }

    entt::entity parent = childComponent->mParent;
    if(reg.valid(parent))
    {
        auto const * parentComponent = reg.try_get<Components::CParent>(parent);
        if(parentComponent)
        {
            UnsafeRemoveChildFromOldParent(reg, parent, child);
        }
        else
        {
            LOG(Relation, LogLevel::Info, "Unparenting child entity from non-parent entity");
        }
    }
    else
    {
        LOG(Relation, LogLevel::Info, "Unparenting child entity from invalid parent entity");
    }

    reg.remove<Components::CChild>(child);
}


std::vector<entt::entity> Spurv::Tools::GetSelfAndChildrenTree(entt::registry const &reg, entt::entity self)
{
    //use std::queue and add all children found ot queue for a breadth first search
    std::queue<entt::entity> traversalQueue;
    std::vector<entt::entity> selfAndChildrenTree;
    traversalQueue.push(self);
    while(!traversalQueue.empty())
    {
        entt::entity e = traversalQueue.front();
        traversalQueue.pop();
        selfAndChildrenTree.push_back(e);
        auto* parentComponent = reg.try_get<Components::CParent>(e);
        if(!parentComponent)
        {
            continue;
        }
        std::vector<entt::entity> const & children = parentComponent->mChildren;
        traversalQueue.push_range(children);
    }
    return selfAndChildrenTree;
}

std::vector<entt::entity> Spurv::Tools::GetFamilyTree(entt::registry const &reg, entt::entity startSearch)
{
    entt::entity root = GetFamilyRoot(reg, startSearch);
    std::vector<entt::entity> familyTree = GetSelfAndChildrenTree(reg, root);
    return familyTree;
}

entt::entity Spurv::Tools::GetFamilyRoot(entt::registry const & reg, entt::entity startSearch)
{
    if(!reg.valid(startSearch))
    {
        LOG(Relation, LogLevel::Warning, "Attempting to find family root of invalid entity");
        return entt::null;
    }
    auto * b = reg.try_get<Components::CChild>(startSearch);
    if(b)
    {
        return GetFamilyRoot(reg, b->mParent);
    }
    return startSearch;
}

entt::entity Spurv::Tools::CreateChild(entt::registry& reg, entt::entity parent)
{
    auto child = reg.create();
    auto& parentComponent = reg.get_or_emplace<Components::CParent>(parent);
    parentComponent.mChildren.push_back(child);
    reg.emplace<Components::CChild>(child, parent);
    return child;
}