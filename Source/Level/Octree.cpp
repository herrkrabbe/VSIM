//
// Created by marti on 1 Oct 2026.
//

#include <Level/Octree.h>
#include <Level/Frustum.h>

namespace
{
// Octant is saved through bits. So 5 = 101. Then in
int GetOctant(const glm::vec3& nodeCentre, const glm::vec3& point)
{
    int octant = 0;

    if (point.x >= nodeCentre.x)
        octant += 1;
    if (point.y >= nodeCentre.y)
        octant += 2;
    if (point.z >= nodeCentre.z)
        octant += 4;

    return octant;
}

glm::vec3 GetChildrenNode(const glm::vec3& nodeCentre, float halfSize, int octant)
{
    const float childHalf = halfSize / 2.0f;
    glm::vec3 offset(-childHalf);

    if (octant & 1)
        offset.x += halfSize;
    if (octant & 2)
        offset.y += halfSize;
    if (octant & 4)
        offset.z += halfSize;

    return nodeCentre + offset;
}


bool IsInsideCube(const glm::vec3& cubeCentre, float halfSize, const glm::vec3& point)
{
    const glm::vec3 offset = glm::abs(point - cubeCentre);
    if (offset.x <= halfSize and offset.y <= halfSize and offset.z <= halfSize)
        return true;
    return false;
}
}

Spurv::Octree::Octree(glm::vec3 centre, float halfSize, int maxDepth)
    : mMaxDepth(maxDepth)
{
    mNodesVisited = 0;
    mSpheresVisited = 0;

    CreateNode(centre, halfSize);
}

void Spurv::Octree::Insert(entt::entity entity, glm::vec3 centre, float radius)
{
    if (not IsInsideCube(mNodes[0].mCentre, mNodes[0].mHalfSize, centre))
    {
        mNodes[0].mEntries.emplace_back(entity, centre, radius);
        mEntityNodes[entity] = 0;
        return;
    }

    int nodeIndex = 0;
    int depth = 0;

    while ( radius <= mNodes[nodeIndex].mHalfSize / 2
            and depth < mMaxDepth)
    {
        const int octant = GetOctant(mNodes[nodeIndex].mCentre, centre);
        if (mNodes[nodeIndex].mChildren[octant] == -1)
        {
            const glm::vec3 childCentre = GetChildrenNode(mNodes[nodeIndex].mCentre, mNodes[nodeIndex].mHalfSize, octant);
            const int child = CreateNode(childCentre, mNodes[nodeIndex].mHalfSize / 2);
            mNodes[nodeIndex].mChildren[octant] = child;
        }
        nodeIndex = mNodes[nodeIndex].mChildren[octant];
        depth++;
    }

    mNodes[nodeIndex].mEntries.emplace_back(entity, centre, radius);
    mEntityNodes[entity] = nodeIndex;
}


void Spurv::Octree::RemoveEntity(entt::entity entity)
{
    auto entityEntry = mEntityNodes.find(entity);
    if (entityEntry == mEntityNodes.end())
    {
        return;
    }

    int entityNode = entityEntry->second;
    std::vector<OctreeEntry>& octreeEntriesInNode = mNodes[entityNode].mEntries;
    for (int i = 0; i < static_cast<int>(octreeEntriesInNode.size()); i++)
    {
        if (octreeEntriesInNode[i].mEntity == entt::null)
            continue;

        if (octreeEntriesInNode[i].mEntity == entity)
        {
            octreeEntriesInNode[i] = octreeEntriesInNode.back();
            octreeEntriesInNode.pop_back();
            break;
        }
    }
    mEntityNodes.erase(entityEntry);
}


void Spurv::Octree::QueryFrustum(const Internal::Frustum &frustum, std::vector<entt::entity> &result)
{
    mNodesVisited = 0;
    mSpheresVisited = 0;

    QueryNode(0, frustum, result);
}

int Spurv::Octree::CreateNode(glm::vec3 centre, float halfSize)
{
    mNodes.emplace_back(centre, halfSize);
    return static_cast<int>(mNodes.size()) - 1;
}

void Spurv::Octree::QueryNode(int nodeIndex, const Spurv::Internal::Frustum &frustum, std::vector<entt::entity> &result)
{
    mNodesVisited++;

    for (OctreeEntry& entry : mNodes[nodeIndex].mEntries)
    {
        mSpheresVisited++;

        if (frustum.IsSphereInFrustum(entry.mCentre, entry.mRadius))
            result.push_back(entry.mEntity);
    }

    for (int childIndex : mNodes[nodeIndex].mChildren)
    {
        if (childIndex == -1)
            continue;

        if (frustum.IsBoxInFrustum(mNodes[childIndex].mCentre, mNodes[childIndex].mHalfSize * 2))
            QueryNode(childIndex, frustum, result);
    }
}

Spurv::OctreeNode::OctreeNode(glm::vec3 centre, float halfSize,
    std::array<int, 8> children,
    std::vector<OctreeEntry> entries)
:
    mCentre{centre}, mHalfSize{halfSize}, mChildren{children}, mEntries{entries}
{
}
