//
// Created by marti on 1 Oct 2026.
//

#ifndef SPURV_OCTREE_H
#define SPURV_OCTREE_H

#include <array>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <entt/entt.hpp>
#include <unordered_map>


namespace Spurv
{
    namespace Internal
    {
        struct Frustum;
    }

    struct OctreeEntry
{
    entt::entity mEntity = entt::null;
    glm::vec3 mCentre = glm::zero<glm::vec3>();
    float mRadius = 1.f;
};

struct OctreeNode
{
    OctreeNode() = default;
    OctreeNode
    (
        glm::vec3 centre, float halfSize,
        std::array<int, 8> children = {-1, -1, -1, -1, -1, -1, -1, -1},
        std::vector<OctreeEntry> entries = std::vector<OctreeEntry>()
    );
    glm::vec3 mCentre;
    float mHalfSize;
    std::array<int, 8> mChildren = {-1, -1, -1, -1, -1, -1, -1, -1};
    std::vector<OctreeEntry> mEntries = std::vector<OctreeEntry>();

};

struct Octree
{
public:

private:
    std::vector<OctreeNode> mNodes;
    int mMaxDepth;
    std::unordered_map<entt::entity, int> mEntityNodes;


    int mNodesVisited;
    int mSpheresVisited;

public:
    Octree(glm::vec3 centre, float halfSize, int maxDepth);
    void Insert(entt::entity entity, glm::vec3 centre, float radius);
    void RemoveEntity(entt::entity entity);
    void QueryFrustum(const Spurv::Internal::Frustum& frustum, std::vector<entt::entity>& result);

    inline int GetNodeCount() const { return mNodes.size(); }
    inline int GetNodesVisited() const { return mNodesVisited; }
    inline int GetSpheresVisited() const { return mSpheresVisited; }

private:
    int CreateNode(glm::vec3 centre, float halfSize);
    void QueryNode(int nodeIndex, const Spurv::Internal::Frustum& frustum, std::vector<entt::entity>& result);
};

}

#endif //SPURV_OCTREE_H
