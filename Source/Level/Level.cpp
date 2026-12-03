///
// Created by mhalden on 31/08/2026.
//

#include <Level/Level.h>

#include <fstream>
#include <Core/Log.h>
#include <Core/Timer.h>
#include <ECS/ECS.h>


Spurv::Level::Level()
{

}

void Spurv::Level::SetPath(const std::string& newPath)
{
    if (newPath.empty())
    {
        LOG(Level, LogLevel::Error, "Empty path provided");
        return;
    }

    Path = newPath;
}

bool Spurv::Level::Save(const std::string &filePath, ECS& ecs)
{
    Tools::Timer<float, std::milli> saveTimer;

     nlohmann::json jsonContent = ecs.Serialize();



    std::ofstream file(SPURV_SOURCE_DIR "/" + filePath);
    if (not file.is_open())
        return false;
    file << jsonContent.dump();

    Path = filePath;

    LOG(Level, LogLevel::Info, "Saved {} amount of entities into level in: {}.  Took {:.4}ms",
        jsonContent["Entities"].size(),
        filePath,
        saveTimer.Tick().count());
    return true;
}




bool Spurv::Level::Load(const std::string &filePath, ECS& ecs)
{
    Tools::Timer<float, std::milli> loadTimer;
    Tools::Timer<float, std::milli> totalLoadTimer;

    std::ifstream file(SPURV_SOURCE_DIR "/" + filePath);
    if (not file.is_open())
    {
        LOG(Level, LogLevel::Error, "No level: {}",  filePath);
        return false;
    }

    nlohmann::json jsonContent = nlohmann::json::parse(file, nullptr, false);
    if (jsonContent.is_discarded())
    {
        LOG(Level, LogLevel::Error, "Could not open level: {}",  filePath);
        return false;
    }
    if (not jsonContent.contains("Entities"))
    {
        LOG(Level, LogLevel::Error, "No entities to load in level: {}",  filePath);
        return false;
    }
    LOG(Level, LogLevel::Info, "Opened {}.  Took {:.4}ms.   Now loading assets", filePath, loadTimer.Tick().count());


    ecs.Deserialize(jsonContent);

    Path = filePath;

    LOG(Level, LogLevel::Info, "Loaded {} amount of entities from level: {}", jsonContent["Entities"].size(), filePath);
    LOG(Level, LogLevel::Info, "Loaded {}.  Took {:.4}ms, and {:.4}ms in total", filePath, loadTimer.Tick().count(), totalLoadTimer.Tick().count());

    return true;
}