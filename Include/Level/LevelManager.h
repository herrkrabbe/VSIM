#ifndef SPURV_LEVELMANAGER_H
#define SPURV_LEVELMANAGER_H


#include <string>
#include <vector>
#include <entt/entt.hpp>
#include <Level/Level.h>
#include <memory>

#include <Asset/AssetHandle.h>

namespace Spurv::Rendering
{
class Renderer;
}

namespace Spurv
{
class AssetManager;
class ECS;

class LevelManager
{
private:
    std::unique_ptr<Level> mCurrentLevel = std::make_unique<Level>();
    std::vector<std::string> mLevelPaths;
    std::string mPendingLevelPath;
    std::string mLevelFolder;

public:
    void NewLevel();
    void CreateTestLevel(entt::registry& registry, AssetManager& assetManager, Rendering::Renderer& renderer);
    void SpawnInGrid(entt::registry& registry, const AssetManager& assetManager, const long int gridSizePerSide, const float spacing,
        const MeshFilepathHandle meshFilepathHandle, const std::vector<MaterialFilepathHandle>& materialFilepathHandles, bool b50PerLights = false);
	void CreateVsimExamSpace(entt::registry& registry, AssetManager& assetManager, Rendering::Renderer& renderer);

    void ScanLevels(const std::string& folderPath);
    void RequestLevel(const std::string& path);
    void ApplyPendingLevel(Rendering::Renderer& renderer, ECS& ecs);

    bool SaveCurrentLevel(ECS& ecs);
    bool SaveLevelAs(const std::string& fileName, ECS& ecs);

    bool RenameFile(const std::string &oldFileName, const std::string &newFileName);

    bool DeleteLevel(const std::string& fileName);

    Level& GetCurrentLevel() { return *mCurrentLevel; }
    const std::string& GetLevelFolder() { return mLevelFolder; }
    const std::vector<std::string>& GetLevelPaths() const { return mLevelPaths; };
    const std::string& GetCurrentLevelPath() const { return mCurrentLevel->GetPath(); };
};

}


#endif //SPURV_LEVELMANAGER_H
