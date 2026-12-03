#include <Level/LevelManager.h>
#include <algorithm>
#include <Core/Log.h>
#include <Level/Octree.h>
#include <Renderer/Renderer.h>
#include <Asset/AssetManager.h>
#include <ECS/Components/CTransform.h>
#include <ECS/ECS.h>

#include <Asset/MeshData.h>
#include <Asset/PointCloudLoader.h>
#include <ECS/Components/Rendering/CLight.h>
#include <ECS/Components/Terrain/CLinearPath.h>
#include <Tools/ComponentUtilities.h>
#include <ECS/Components/Terrain/CBSplineSurface.h>
#include <ECS/Components/Rendering/CLine.h>
#include <Debug/LineShapes.h>
#include <Debug/DebugDraw.h>
#include <ECS/Components/Rendering/CActivatedCamera.h>




void Spurv::LevelManager::NewLevel()
{
    mCurrentLevel = std::make_unique<Level>();
}

void Spurv::LevelManager::CreateTestLevel(entt::registry &registry, AssetManager &assetManager, Rendering::Renderer& renderer)
{
    /*
     ============================================================
                        Assets under here
     ============================================================
    */



    /*
            ========== Textures under here ==========
    */
    const TextureFilepathHandle hundTextureFilepathHandle = assetManager.LoadTexture("Assets/hund.bmp");
    const TextureFilepathHandle brickTextureFilepathHandle = assetManager.LoadTexture("Assets/BrickTexture.jpg");
    const TextureFilepathHandle vikingroomTextureFilepathHandle = assetManager.LoadTexture("Assets/viking_room.png");
    const TextureFilepathHandle redTextureFilepathHandle = assetManager.LoadTexture("Assets/red.png");


    /*
            ========== Material under here ==========
    */
    const MaterialFilepathHandle brickMaterialFilepathHandle = assetManager.CreateMaterial(
    assetManager.GetShaderIndex("Phong"),
    brickTextureFilepathHandle,
     "Assets/Materials/BrickMaterial.material",
    glm::vec3(1.0f),
    {{Rendering::Internal::TextureType::Emissive, redTextureFilepathHandle}, {Rendering::Internal::TextureType::Specular, brickTextureFilepathHandle}});

    const MaterialFilepathHandle hundMaterialFilepathHandle = assetManager.CreateMaterial(
    assetManager.GetShaderIndex("Phong"),
    hundTextureFilepathHandle,
    "Assets/Materials/Hund.material",
    glm::vec3(1.0f));

    const MaterialFilepathHandle vikingMaterialFilepathHandle = assetManager.CreateMaterial(
    assetManager.GetShaderIndex("Phong"),
    vikingroomTextureFilepathHandle,
    "Assets/Materials/viking_room.material" ,
    glm::vec3(1.0f), {{Rendering::Internal::TextureType::Specular, vikingroomTextureFilepathHandle}});

    const MaterialFilepathHandle lampMaterialFilepathHandle = assetManager.CreateMaterial(
    assetManager.GetShaderIndex("Basic"),
    hundTextureFilepathHandle,
    "Assets/Materials/LampMaterial.material",
    glm::vec3(1.0f));





    /*
                ========== Models under here ==========
    */
    const MeshFilepathHandle suzanneMeshFilepathHandle = assetManager.LoadMesh("Assets/Suzanne.obj");
    const MeshFilepathHandle cubeMeshFilepathHandle = assetManager.LoadMesh("engine:Cube");
    const MeshFilepathHandle sphereMeshFilepathHandle = assetManager.LoadMesh("engine:Sphere");



    /*
                ========== Material under here ==========
    */

    const SoundFilepathHandle explosionSoundFilepathHandle = assetManager.LoadSound("Assets/explosion.wav");
    const SoundData* explosionData = assetManager.GetSound(explosionSoundFilepathHandle);

	CreateVsimExamSpace(registry, assetManager, renderer);




    /*
     ============================================================
                        Entities under here
     ============================================================
    */

    const entt::entity cameraEntity = registry.create();
    registry.emplace<Components::CTransform>(cameraEntity, glm::vec3(-5.0f, 6.0f, 42.0f), glm::vec3(-20.0f, 0.0f, 0.0f));
    registry.emplace<Components::CActivatedCamera>(cameraEntity, 65.0f, false, glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f));


    //const entt::entity lampEntity = registry.create();
    //registry.emplace<Components::CTransform>(lampEntity, glm::vec3(0.0f, 15.0f, 5.0f), glm::zero<glm::vec3>());
    //registry.emplace<Components::CMesh>(lampEntity, sphereMeshFilepathHandle, lampMaterialFilepathHandle);
    //registry.emplace<Components::CLight>(lampEntity);



    {
		//entt::entity suzanneEntity = registry.create();
		//entt::entity suzanneEntity2 = Tools::CreateChild(registry, suzanneEntity);
		//
		//registry.emplace<Components::CTransform>(suzanneEntity, glm::vec3(0.0f), glm::vec3(2.0f, 2.0f, 0.0f), glm::vec3(1.0f));
		//registry.emplace<Components::CMesh>(suzanneEntity, suzanneMeshFilepathHandle, hundMaterialFilepathHandle);
		//registry.emplace<Components::CScript>(suzanneEntity, "Game/SurvivorLike/Suzanne.lua");
		//registry.emplace<Components::CVelocityRotation>(suzanneEntity, glm::vec3(0.5f, 0.f, 0.f), glm::vec3(0.f), glm::vec3(0.f), glm::vec3(0.f));
		//Debug::DrawDebugLine(registry, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 10.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f), 10.);
		//
		//registry.emplace<Components::CTransform>(suzanneEntity2, glm::vec3(0.0f, 3.f, 0.f), glm::vec3(0.0f, -1.0f, 2.0f), glm::vec3(1.0f));
		//registry.emplace<Components::CMesh>(suzanneEntity2, suzanneMeshFilepathHandle, hundMaterialFilepathHandle);
		//Debug::DrawDebugBox(registry, glm::vec3(0.0f, 3.0f, 0.f), glm::vec3(1.0f), glm::vec3(1.0f, 0.0f, 0.0f), 10.0);
		//Debug::DrawDebugSphere(registry, glm::vec3(0.0f, 3.0f, 0.0f), 2.0f, glm::vec3(1.0f, 0.0f, 0.0f), 10.0);
    }

    {
    //if (explosionData and explosionData->IsValid())
    //{
    //    /*
    //    registry.emplace<Components::SoundSource>(suzanneEntity, explosionData->GetBuffer(), true, 1.0f);
    //    registry.get<Components::SoundSource>(suzanneEntity).Play();
    //    */
    //}
    //else
    //{
    //    LOG(Level, Spurv::LogLevel::Warning, "Explosion sound failed to load");
    //}
    }






    {
    /*
    std::vector<glm::vec3> pointCloud = LoadPointsBinaries("Assets/BorrowedAssets/laz_binary.bin");
    Components::CTriangleTerrain terrain = LoadTriangleTerrainFromPointCloud(pointCloud);
    MeshData terrainMeshData = Tools::CreateMeshFromTriangleTerrain(terrain);
    const MeshFilepathHandle terrainMesh = assetManager.CreateMesh(terrainMeshData);

    const entt::entity terrainEntity = registry.create();

	// Triangle terrain to spline surface
	{
		Spurv::Components::CBSplineSurface splineSurface{ terrain };
		MeshData splineSurfaceMeshData{ Spurv::Components::CBSplineSurface::MakeMesh(splineSurface, "TerrainSplineSurface") };
		const MeshFilepathHandle splineSurfaceMesh = assetManager.CreateMesh(splineSurfaceMeshData);

		const entt::entity splineSurfaceEntity = registry.create();
		registry.emplace<Components::CBSplineSurface>(splineSurfaceEntity, std::move(splineSurface));

		registry.emplace<Components::CTransform>(splineSurfaceEntity, glm::vec3{ 20.f, 25.f, 80.f }, glm::zero<glm::vec3>(), glm::vec3(1.f));
		registry.emplace<Components::CMesh>(splineSurfaceEntity, splineSurfaceMesh, lampMaterialFilepathHandle);
	}
    */
    //registry.emplace<Components::CTriangleTerrain>(terrainEntity, std::move(terrain));
	//
    //registry.emplace<Components::CTransform>(terrainEntity, glm::vec3(0.0f), glm::zero<glm::vec3>());
    //registry.emplace<Components::CMesh>(terrainEntity, terrainMesh, lampMaterialFilepathHandle);
	//
    //auto physicsBallEntity = registry.create();
    //registry.emplace<Components::CPhysicsBall>(physicsBallEntity, 0.5f);
    //registry.emplace<Components::CTransform>(physicsBallEntity, glm::vec3{20.f, 15.f, 80.f}, glm::vec3(), glm::vec3(1.f));
    //registry.emplace<Components::CVelocityRotation>(physicsBallEntity);
    //registry.emplace<Components::CMesh>(physicsBallEntity, sphereMeshFilepathHandle, lampMaterialFilepathHandle);

    }



    /*
    // Test case spline surface
    {
        Spurv::Components::CBSplineSurface splineSurface{};
        MeshData splineSurfaceMeshData{Spurv::Components::CBSplineSurface::MakeMesh(splineSurface, "SplineTest")};
        CalculateNormals(splineSurfaceMeshData);
        const MeshFilepathHandle splineSurfaceMesh = assetManager.CreateMesh(splineSurfaceMeshData);

        const entt::entity splineSurfaceEntity = registry.create();
        registry.emplace<Components::CBSplineSurface>(splineSurfaceEntity, std::move(splineSurface));

        registry.emplace<Components::CTransform>(splineSurfaceEntity, glm::vec3{0.f, 0.f, 0.f}, glm::zero<glm::vec3>(), glm::vec3(10.f));
        registry.emplace<Components::CMesh>(splineSurfaceEntity, splineSurfaceMesh, lampMaterialFilepathHandle);
    }
    */

	



    //const std::vector<MaterialFilepathHandle> stressMaterials = {vikingMaterialFilepathHandle, brickMaterialFilepathHandle};
    // 101³ is the max amount the engine supports
    //SpawnInGrid(registry, assetManager, 15, 5.0f, suzanneMeshFilepathHandle, stressMaterials, true);


    //const std::vector<MaterialFilepathHandle> stressMaterials = {lampMaterialFilepathHandle, cubeMaterialFilepathHandle};
    //// 101³ is the max amount the engine supports
    //SpawnInGrid(registry, assetManager, 50, 5.0f, suzanneMeshFilepathHandle, stressMaterials);

    //// Moving light
    //{
    //    using namespace Spurv::Components;
    //    CTransform pathPoint1(glm::vec3(-10.f, 0.f, 0.f), glm::vec3(0.f, 0.f, 0.f));
    //    CTransform pathPoint2{{10.f, 0.f, 0.f}, {0.f, 0.f, 0.f}};
    //    std::vector<CTransform> path = {pathPoint1, pathPoint2};
    //    auto lightEntity = registry.create();
    //    registry.emplace<CLight>(lightEntity);
    //    registry.emplace<CTransform>(lightEntity, pathPoint1);
    //    registry.emplace<CLinearPath>(lightEntity, path);
    //}

	// Collision test level
	{
		//using namespace Spurv::Components;
		//entt::entity ball{ registry.create() };
		//entt::entity staticObject{ registry.create() };
		//registry.emplace<CPhysicsBall>(ball, 0.5f);
		//registry.emplace<CTransform>(ball, glm::vec3{ -10.f, 0.f, 32.5f }, glm::vec3{0.f}, glm::vec3{1.0f});
		//registry.emplace<CVelocityRotation>(ball, glm::vec3{ 3.f, 0.f, 0.f });
		//registry.emplace<CMesh>(ball, sphereMeshFilepathHandle, vikingMaterialFilepathHandle);
		//registry.emplace<CColliderType>(ball, EColliderType::Sphere);
		//registry.replace<CColliderSphere>(ball, 1.f);
		//
		//registry.emplace<CStaticPhysicsObject>(staticObject);
		//registry.emplace<CTransform>(staticObject, glm::vec3{ 0.f, 0.f, 32.5f }, glm::vec3{ 0.f }, glm::vec3{ 1.0f });
		//registry.emplace<CMesh>(staticObject, cubeMeshFilepathHandle, brickMaterialFilepathHandle);
		//registry.emplace<CColliderType>(staticObject, EColliderType::AABB);
		//registry.replace<CColliderAABB>(staticObject, glm::vec3{0.5f, 0.5f, 0.5f});
	}
}

void Spurv::LevelManager::SpawnInGrid(entt::registry &registry, const AssetManager &assetManager, const long int gridSizePerSide, const float spacing,
    const MeshFilepathHandle meshFilepathHandle, const std::vector<MaterialFilepathHandle>& materialFilepathHandles, bool b50PerLights)
{
    if (gridSizePerSide <= 0 or materialFilepathHandles.empty())
        return;

    const Rendering::Internal::Mesh* meshReference = assetManager.GetMesh(meshFilepathHandle);
    if (not meshReference or not meshReference->isValid())
        return;;

    const long int total = gridSizePerSide * gridSizePerSide * gridSizePerSide;
    const int materialCount = static_cast<int>(materialFilepathHandles.size());
    const float centre = static_cast<float>(gridSizePerSide - 1) * 0.5f;

    for (long int i = 0; i < total; i++)
    {
        long int x = i % gridSizePerSide;
        long int y = (i / gridSizePerSide) % gridSizePerSide;
        long int z = i / (gridSizePerSide * gridSizePerSide);

        const entt::entity currentNewEntity = registry.create();
        registry.emplace<Components::CTransform>(currentNewEntity, (glm::vec3(x, y, z) - glm::vec3(centre)) * spacing, glm::zero<glm::vec3>());
        registry.emplace<Components::CMesh>(currentNewEntity, meshFilepathHandle, materialFilepathHandles[ i % materialCount]);
        if (b50PerLights)
        {
            if ((x + y + z) % 2 == 0)
            {
                if (x == 0)
                    x += 1;
                if (y == 0)
                    y += 1;
                if (z == 0)
                    z += 1;

                registry.emplace<Components::CLight>(currentNewEntity,
                    glm::vec3(static_cast<float>(x)/gridSizePerSide, static_cast<float>(y)/gridSizePerSide, static_cast<float>(z)/gridSizePerSide),
                    13.0f);
            }
        }
    }

    const size_t meshesTotalVertexCount = meshReference -> GetIndexCount()  * total;
    LOG(Level, Spurv::LogLevel::Info, "Stress grid: {} actor, {} total vertex count, {} materials", total, meshesTotalVertexCount, materialCount);
}

void Spurv::LevelManager::CreateVsimExamSpace(entt::registry& registry, AssetManager& assetManager, Rendering::Renderer& renderer)
{
	const TextureFilepathHandle terrainTextureFilepathHandle = assetManager.LoadTexture("Assets/FrictionTerrain.png");
	const TextureFilepathHandle hundTextureFilepathHandle = assetManager.LoadTexture("Assets/hund.bmp");

	const MaterialFilepathHandle terrainMaterialFilepathHandle = assetManager.CreateMaterial(
		assetManager.GetShaderIndex("Phong"),
		terrainTextureFilepathHandle,
		"Assets/Materials/FrictionTerrain.material",
		glm::vec3(1.0f));

	const MaterialFilepathHandle lampMaterialFilepathHandle = assetManager.CreateMaterial(
		assetManager.GetShaderIndex("Basic"),
		hundTextureFilepathHandle,
		"Assets/Materials/LampMaterial.material",
		glm::vec3(1.0f));

	const MeshFilepathHandle cubeMeshFilepathHandle = assetManager.LoadMesh("engine:Cube");
	const MeshFilepathHandle sphereMeshFilepathHandle = assetManager.LoadMesh("engine:Sphere");
	{
	const entt::entity lampEntity = registry.create();
	registry.emplace<Components::CTransform>(lampEntity, glm::vec3(87.f/255.f, 7.0f/255.f, 98.3f/255.f), glm::zero<glm::vec3>());
	registry.emplace<Components::CMesh>(lampEntity, sphereMeshFilepathHandle, lampMaterialFilepathHandle);
	registry.emplace<Components::CLight>(lampEntity, glm::vec3(1.f), 395.f, 0.8f, 0.f);
	}

	{	// original from file
		std::vector<glm::vec3> pointCloud = LoadPointsFile("Assets/LAS/lasdatacombined.txt", {1.f/2.f, 1.f, 1.f/2.f});
		Components::CTriangleTerrain terrain = LoadTriangleTerrainFromPointCloud(pointCloud, 1, 40);

		glm::vec3 translate{ 0.0f, -50.f, 80.f };

		for(auto & point : pointCloud)
		{
			point += translate;
		}

		renderer.CreatePointCloud(pointCloud, assetManager.GetShaderIndex("Points"));

		{
			Rendering::Internal::MeshData terrainMeshData = Tools::CreateMeshFromTriangleTerrain(terrain, "textFileTerrain");
			const MeshFilepathHandle terrainMesh = assetManager.CreateMesh(terrainMeshData);

			const entt::entity terrainEntity = registry.create();
			//registry.emplace<Components::CTriangleTerrain>(terrainEntity, std::move(terrain));

			registry.emplace<Components::CTransform>(terrainEntity, translate, glm::zero<glm::vec3>());
			registry.emplace<Components::CMesh>(terrainEntity, terrainMesh, terrainMaterialFilepathHandle);
		}
	}

	{ // terrain from bin
		
		
		std::vector<glm::vec3> pointCloud = LoadPointsBinaries("Assets/BorrowedAssets/laz_binary.bin");
		Components::CTriangleTerrain terrain = LoadTriangleTerrainFromPointCloud(pointCloud, 1, 40);
	
		// Triangle terrain to spline surface
		{
			Spurv::Components::CBSplineSurface splineSurface{ terrain };
			Rendering::Internal::MeshData splineSurfaceMeshData{ Spurv::Components::CBSplineSurface::MakeMesh(splineSurface, "TerrainSplineSurface") };
			const MeshFilepathHandle splineSurfaceMesh = assetManager.CreateMesh(splineSurfaceMeshData);

			const entt::entity splineSurfaceEntity = registry.create();
			registry.emplace<Components::CBSplineSurface>(splineSurfaceEntity, std::move(splineSurface));

			registry.emplace<Components::CTransform>(splineSurfaceEntity, glm::vec3{ 120.f, 0.f, 120.f }, glm::zero<glm::vec3>(), glm::vec3(1.f));
			registry.emplace<Components::CMesh>(splineSurfaceEntity, splineSurfaceMesh, terrainMaterialFilepathHandle);
		}

		{
			Rendering::Internal::MeshData terrainMeshData = Tools::CreateMeshFromTriangleTerrain(terrain);
			const MeshFilepathHandle terrainMesh = assetManager.CreateMesh(terrainMeshData);

			const entt::entity terrainEntity = registry.create();
			registry.emplace<Components::CTriangleTerrain>(terrainEntity, std::move(terrain));

			registry.emplace<Components::CTransform>(terrainEntity, glm::vec3(0.0f), glm::zero<glm::vec3>());
			registry.emplace<Components::CMesh>(terrainEntity, terrainMesh, terrainMaterialFilepathHandle);
		}
		
		
		{
		auto physicsBallEntity = registry.create();
		registry.emplace<Components::CPhysicsBall>(physicsBallEntity, 0.5f);
		registry.emplace<Components::CTransform>(physicsBallEntity, glm::vec3{20.f, 30.7f, 80.f}, glm::vec3(), glm::vec3(1.f));
		registry.emplace<Components::CVelocityRotation>(physicsBallEntity);
		registry.emplace<Components::CMesh>(physicsBallEntity, sphereMeshFilepathHandle, lampMaterialFilepathHandle);
		}
	}

	// Test case spline surface
	{
		Spurv::Components::CBSplineSurface splineSurface{};
		Rendering::Internal::MeshData splineSurfaceMeshData{ Spurv::Components::CBSplineSurface::MakeMesh(splineSurface, "SplineTest") };
		CalculateNormals(splineSurfaceMeshData);
		const MeshFilepathHandle splineSurfaceMesh = assetManager.CreateMesh(splineSurfaceMeshData);

		const entt::entity splineSurfaceEntity = registry.create();
		registry.emplace<Components::CBSplineSurface>(splineSurfaceEntity, std::move(splineSurface));

		registry.emplace<Components::CTransform>(splineSurfaceEntity, glm::vec3{ -20.f, 0.f, 0.f }, glm::zero<glm::vec3>(), glm::vec3(10.f));
		registry.emplace<Components::CMesh>(splineSurfaceEntity, splineSurfaceMesh, lampMaterialFilepathHandle);
	}
}

void Spurv::LevelManager::ScanLevels(const std::string &folderPath)
{
    mLevelFolder = folderPath;
    mLevelPaths.clear();

    std::error_code errorCode;
    for (const std::filesystem::directory_entry& fileEntry : std::filesystem::directory_iterator(SPURV_SOURCE_DIR "/" + folderPath, errorCode))
    {
        if (fileEntry.path().extension() == ".level")
            mLevelPaths.push_back(folderPath + "/" + fileEntry.path().filename().string());
    }
    if (errorCode)
    {
        LOG(LevelManager, LogLevel::Error, "Error at path {}  -  Error code {}", folderPath, errorCode.message());
    }

    std::sort(mLevelPaths.begin(), mLevelPaths.end());
}


void Spurv::LevelManager::RequestLevel(const std::string &path)
{
    mPendingLevelPath = path;
}


void Spurv::LevelManager::ApplyPendingLevel(Rendering::Renderer &renderer, ECS& ecs)
{
    if (mPendingLevelPath.empty())
        return;

    const std::string levelPath = mPendingLevelPath;
    mPendingLevelPath.clear();

    if (not std::filesystem::exists(SPURV_SOURCE_DIR "/" + levelPath))
    {
        LOG(LevelManager, LogLevel::Error, "Could not find {}", levelPath);
        return;
    }

    ecs.registry.clear();
    ecs.registry.ctx().erase<Octree>();

    std::unique_ptr<Level> newLevel = std::make_unique<Level>();
    bool bSuccessfullyLoadedLevel = newLevel->Load(levelPath, ecs);

    renderer.BuildOctree(ecs.registry);

    if (bSuccessfullyLoadedLevel)
    {
        mCurrentLevel = std::move(newLevel);
    }
}


bool Spurv::LevelManager::SaveCurrentLevel(ECS& ecs)
{
    if (mCurrentLevel->GetPath().empty())
    {
        LOG(LevelManager, LogLevel::Warning, "No current level found. Use \033[4m SaveLevelAs \033[24m");
        return false;
    }
    const bool didLevelSaveCorrectly = GetCurrentLevel().Save(mCurrentLevel->GetPath(), ecs);
    if (not didLevelSaveCorrectly)
    {
        LOG(LevelManager, LogLevel::Error, "Error saving {}", mCurrentLevel->GetPath());
    }
    return didLevelSaveCorrectly;
}


bool Spurv::LevelManager::SaveLevelAs(const std::string &fileName, ECS& ecs)
{
    if (fileName.empty())
    {
        LOG(LevelManager, LogLevel::Warning, "No file name written for level");
        return false;
    }

    const std::string levelPath = mLevelFolder+"/"+fileName+".level";
    const bool didLevelSaveCorrectly = GetCurrentLevel().Save(levelPath, ecs);
    if (didLevelSaveCorrectly)
    {
        ScanLevels(mLevelFolder);
    }
    else
    {
        LOG(LevelManager, LogLevel::Error, "Error saving {}", levelPath);
    }
    return didLevelSaveCorrectly;
}

bool Spurv::LevelManager::RenameFile(const std::string &oldFileName, const std::string &newFileName)
{
    if (oldFileName.empty())
    {
        LOG(LevelManager, LogLevel::Warning, "No file name written for level to rename: {}", oldFileName);
        return false;
    }
    if (newFileName.empty())
    {
        LOG(LevelManager, LogLevel::Warning, "No new file name written for level: {}", newFileName);
        return false;
    }

    std::string newFilepath = mLevelFolder + "/" + newFileName + ".level";

    if (std::filesystem::exists(SPURV_SOURCE_DIR "/" + newFilepath))
    {
        LOG(LevelManager, LogLevel::Warning, "Level name already is in use: {}", newFileName);
        return false;
    }

    std::error_code renameErrorCode;
    std::filesystem::rename(    SPURV_SOURCE_DIR "/" + oldFileName,
                                SPURV_SOURCE_DIR "/" + newFilepath,
                                renameErrorCode);
    if (renameErrorCode)
    {
        LOG(LevelManager, LogLevel::Error, "Error renaming {} to {}. Error code is {}", oldFileName, newFileName, renameErrorCode.message());
        return false;
    }

    if (mCurrentLevel->GetPath() == oldFileName)
    {
        mCurrentLevel->SetPath(newFilepath);
    }

    ScanLevels(mLevelFolder);

    return true;
}


bool Spurv::LevelManager::DeleteLevel(const std::string &fileName)
{
    if (fileName.empty())
    {
        LOG(LevelManager, LogLevel::Warning, "No file name written for level");
        return false;
    }

    std::error_code deleteErrorCode;
    const bool bRemovedFile = std::filesystem::remove(SPURV_SOURCE_DIR "/" + fileName, deleteErrorCode);
    if (deleteErrorCode)
    {
        LOG(LevelManager, LogLevel::Error, "Error deleting {}. Error code is {}", fileName, deleteErrorCode.message());
        return false;
    }
    if (not bRemovedFile)
    {
        LOG(LevelManager, LogLevel::Error, "Failed to delete level: {}", fileName);
        return false;
    }


    return true;
}
