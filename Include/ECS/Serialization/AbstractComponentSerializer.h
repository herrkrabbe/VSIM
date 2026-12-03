#ifndef ABSTRACTCOMPONENTSERIALIZER_H
#define ABSTRACTCOMPONENTSERIALIZER_H

#include <nlohmann_json/json.hpp>
#include <entt/entt.hpp>
#include <string>

namespace Spurv
{
class AbstractComponentSerializer
{
public:
    std::string mName;

protected:
    AbstractComponentSerializer(std::string name);
    /*
    AbstractComponentSerializer(const AbstractComponentSerializer & other);
    AbstractComponentSerializer(AbstractComponentSerializer && other);
    AbstractComponentSerializer & operator=(const AbstractComponentSerializer & other);
    AbstractComponentSerializer & operator=(AbstractComponentSerializer && other);
    */
public:
    virtual ~AbstractComponentSerializer() = default;

    nlohmann::json Serialize(entt::registry const & reg, entt::entity const & entity);
    virtual void AfterSerialization(nlohmann::json & json) {}

    virtual void BeforeDeserialization(nlohmann::json const & json) {}
    void Deserialize(entt::registry & reg, entt::entity & entity, nlohmann::json const & json);

protected:
    virtual nlohmann::json WriteJsonFromRegistry(entt::registry const & reg, entt::entity const & entity) = 0;
    virtual void WriteRegistryFromJson(entt::registry & reg, entt::entity & entity, nlohmann::json const & json) = 0;
};
}
#endif // ABSTRACTCOMPONENTSERIALIZER_H
