//
// Created by marti on 14/10/2026.
//

#include <fstream>
#include <ECS/EngineSystems/SystemScripts.h>
#include <ECS/Components/CTransform.h>
#include <Core/Log.h>


template<typename Function>
void Spurv::SystemScripts::Bind(sol::table &spurv, const std::string &luaName, Function function,
    const std::string &parameters, const std::string &docs)
{
    spurv.set_function(luaName, function, this);
    mApiText += docs + "\n function spurv." + luaName + "(" + parameters + ") end \n";
    mApiFunctionCount++;
}


Spurv::SystemScripts::SystemScripts(entt::registry &registry)
    : Spurv::System("SystemScripts"), mRegistry(registry)
{
    mLua.open_libraries(sol::lib::base, sol::lib::math);

    sol::table spurv = mLua.create_named_table("spurv");

    Bind(spurv, "Log", &SystemScripts::LuaLog, "message", R"(
--- Logs a message. Can include variables
--- @param message to log)");
    Bind(spurv, "GetPosition", &SystemScripts::LuaGetPosition, "id", R"(
--- Gets the position of entity belonging to id
--- @param id integer entity to move
--- @return position on x,
--- @return position on y,
--- @return position on z)");
    Bind(spurv, "SetPosition", &SystemScripts::LuaSetPosition, "id, x, y, z", R"(
--- Sets the position of entity belonging to id
--- @param id integer entity to move
--- @param position on x,
--- @param position on y,
--- @param position on z)");
    Bind(spurv, "Destroy", &SystemScripts::LuaDestroy, "id", R"(
--- Destroys entity belonging to id
--- @param id integer entity to move)");

    WriteApiFile("Game/Scripts");
}

Spurv::SystemScripts::~SystemScripts()
{
    mRegistry.clear<Components::CScript>();
}

void Spurv::SystemScripts::Execute(entt::registry &reg, float const &dt)
{
    auto view = reg.view<Components::CScript const>();
    for (auto &&[entity, script] : view.each())
    {
        if (script.bDisabled)
            continue;

        if (not script.mScriptTable.valid())
        {
            LoadScript(entity, script, reg);
            if (script.bDisabled)
                continue;
        }


        sol::protected_function update = script.mScriptTable["Update"];
        if (not update.valid())
            continue;

        sol::protected_function_result updateResult = update(script.mScriptTable, entity, dt);
        if (not updateResult.valid())
        {
            sol::error error = updateResult;
            LOG(Scripts, LogLevel::Error, "{}", error.what());
            reg.patch<Components::CScript>(entity, [](auto& script){script.bDisabled = true;});
            continue;
        }
    }
}


void Spurv::SystemScripts::WriteApiFile(const std::string &folderPath)
{
    std::filesystem::create_directories(SPURV_SOURCE_DIR "/" + folderPath);
    std::ofstream file(SPURV_SOURCE_DIR "/" + folderPath + "/spurv_api.lua");
    if (not file.is_open())
    {
        LOG(Scripts, LogLevel::Error, "Could not save Lua API file to {}", folderPath);
        return;
    }

    file << "---@meta\n---Engine functions every script can call. Written by Spurv at startup, edits are overwritten.\nspurv = {}\n" << mApiText;
    LOG(Scripts, LogLevel::Info, "Successfully made API file for Lua for {} functions ", mApiFunctionCount);
}


void Spurv::SystemScripts::LoadScript(entt::entity entity, Components::CScript const & script, entt::registry& reg)
{
    sol::protected_function_result result = mLua.safe_script_file(SPURV_SOURCE_DIR "/" + script.mScriptFilePath, sol::script_pass_on_error);
    if (not result.valid())
    {
        sol::error error = result;
        LOG(Scripts, LogLevel::Error, "{}", error.what());
        reg.patch<Components::CScript>(entity, [](auto& script){script.bDisabled = true;});
        return;
    }

    if (result.get_type() != sol::type::table)
    {
        LOG(Scripts, LogLevel::Error, "{} must return a table", script.mScriptFilePath);
        reg.patch<Components::CScript>(entity, [](auto& script){script.bDisabled = true;});
        return;
    }

    reg.patch<Components::CScript>(entity, [&result](auto& script){script.mScriptTable = result;});

    sol::protected_function start = script.mScriptTable["Start"];
    if (not start.valid())
        return;

    sol::protected_function_result startResult = start(script.mScriptTable, entity);
    if (not startResult.valid())
    {
        sol::error error = startResult;
        LOG(Scripts, LogLevel::Error, "{}", error.what());
        reg.patch<Components::CScript>(entity, [](auto& script){script.bDisabled = true;});
        return;
    }
}





void Spurv::SystemScripts::LuaLog(const std::string &message)
{
    LOG(Scripts, LogLevel::Game, "{}", message);
}

std::tuple<float, float, float> Spurv::SystemScripts::LuaGetPosition(entt::entity entity)
{
    const glm::vec3& entityPosition = mRegistry.get<Components::CTransform>(entity).mTranslate;
    return {entityPosition.x, entityPosition.y, entityPosition.z};
}

void Spurv::SystemScripts::LuaSetPosition(entt::entity entity, float x, float y, float z)
{
    mRegistry.patch<Components::CTransform>(entity, [&x, &y, &z](auto& transform){
        transform.mTranslate.x = x;
        transform.mTranslate.y = y;
        transform.mTranslate.z = z;
    });
}

void Spurv::SystemScripts::LuaDestroy(entt::entity entity)
{
    mRegistry.emplace_or_replace<Components::CDestroyTag>(entity);
}
