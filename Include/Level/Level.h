//
// Created by mhalden on 31/08/2026.
//

#ifndef SPURV_SCENE_H
#define SPURV_SCENE_H

#include <Level/Light.h>
#include <entt/entt.hpp>
#include <string>


namespace Spurv
{
class ECS;


class Level
{
private:
    std::string Path;

public:
    Level();

    void SetPath(const std::string& newPath);
    const std::string& GetPath() const {return Path;};

    bool Save(const std::string& filePath, ECS& ecs);
    bool Load(const std::string& filePath, ECS& ecs);

};

}
#endif //SPURV_SCENE_H
