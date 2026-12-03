//
// Created by marti on 14/10/2026.
//

#ifndef SPURV_SYSTEMSCRIPTS_H
#define SPURV_SYSTEMSCRIPTS_H

#include <ECS/System.h>
#include <sol/sol.hpp>
#include <string>

namespace Spurv
{

class SystemScripts: public System
{
public:
    SystemScripts(entt::registry& registry);
    ~SystemScripts() override;

    void Execute(entt::registry &reg, float const &dt) override;
    void WriteApiFile(const std::string& folderPath);

private:
    template <typename Function>
    void Bind(sol::table& spurv, const std::string& luaName, Function function, const std::string& parameters, const std::string& docs);
    void LoadScript(entt::entity entity, Components::CScript const & script, entt::registry& reg);

    void LuaLog(const std::string& message);
    std::tuple<float, float, float> LuaGetPosition(entt::entity entity);
    void LuaSetPosition(entt::entity entity, float x, float y, float z);
    void LuaDestroy(entt::entity entity);

private:
    entt::registry &mRegistry;
    sol::state mLua;

    std::string mApiText;
    int mApiFunctionCount = 0;
};

}


#endif //SPURV_SYSTEMSCRIPTS_H
