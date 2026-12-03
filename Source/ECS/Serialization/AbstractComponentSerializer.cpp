#include <ECS/Serialization/AbstractComponentSerializer.h>
#include <string>

Spurv::AbstractComponentSerializer::AbstractComponentSerializer(std::string name)
:
    mName{name}
{

}

/*
Spurv::AbstractComponentSerializer::AbstractComponentSerializer(const AbstractComponentSerializer & other) : mName{other.mName}
{
}

Spurv::AbstractComponentSerializer::AbstractComponentSerializer(AbstractComponentSerializer &&other)
    :
    mName{std::move(other.mName)}
{
}

Spurv::AbstractComponentSerializer & Spurv::AbstractComponentSerializer::operator=(const Spurv::AbstractComponentSerializer & other)
{
    mName = other.mName;
    return *this;
}

Spurv::AbstractComponentSerializer & Spurv::AbstractComponentSerializer::operator=(Spurv::AbstractComponentSerializer && other)
{
    mName.clear();
    mName = std::move(other.mName);
    return *this;
}
*/

nlohmann::json Spurv::AbstractComponentSerializer::Serialize(const entt::registry &reg, const entt::entity &entity)
{
    return WriteJsonFromRegistry(reg, entity);
}

void Spurv::AbstractComponentSerializer::Deserialize(entt::registry &reg, entt::entity &entity, const nlohmann::json &json)
{
    WriteRegistryFromJson(reg, entity, json);
}