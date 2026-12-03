#ifndef TEMPALTEDCOMPONENTSERIALIZER_H
#define TEMPALTEDCOMPONENTSERIALIZER_H
#include "AbstractComponentSerializer.h"
namespace Spurv
{
template <typename Type>
class TempaltedComponentSerializer : public AbstractComponentSerializer
{

    // AbstractComponentSerializer interface
public:
    TempaltedComponentSerializer(std::string name);
    ~TempaltedComponentSerializer() = default;

    /*
    TempaltedComponentSerializer(const TempaltedComponentSerializer<Type> & other);
    TempaltedComponentSerializer(TempaltedComponentSerializer<Type> && other);
    TempaltedComponentSerializer<Type> & operator=(const TempaltedComponentSerializer<Type> & other);
    TempaltedComponentSerializer<Type> & operator=(TempaltedComponentSerializer<Type> &&other);
    */

    nlohmann::json WriteJsonFromRegistry(const entt::registry &reg, const entt::entity &entity) override;
    void WriteRegistryFromJson(entt::registry &reg, entt::entity &entity, const nlohmann::json &json) override;

};

/*
template<typename Type>
inline TempaltedComponentSerializer<Type>::TempaltedComponentSerializer(const TempaltedComponentSerializer<Type> & other)
    : AbstractComponentSerializer(other)
{

}

template<typename Type>
inline TempaltedComponentSerializer<Type>::TempaltedComponentSerializer(TempaltedComponentSerializer<Type> &&other)
    : AbstractComponentSerializer(std::move(other))
{

}

template<typename Type>
inline TempaltedComponentSerializer<Type> &TempaltedComponentSerializer<Type>::operator=(const TempaltedComponentSerializer<Type> &other)
{
    AbstractComponentSerializer::operator=(other);
    return *this;
}
template <typename Type>
inline TempaltedComponentSerializer<Type> & TempaltedComponentSerializer<Type>::operator=(TempaltedComponentSerializer<Type> &&other)
{
    AbstractComponentSerializer::operator=(std::move(other));
    return *this;
}
*/
template<typename Type>
inline TempaltedComponentSerializer<Type>::TempaltedComponentSerializer(std::string name) : AbstractComponentSerializer(name)
{

}


template<typename Type>
inline nlohmann::json TempaltedComponentSerializer<Type>::WriteJsonFromRegistry(const entt::registry &reg, const entt::entity &entity)
{
    nlohmann::json json = nlohmann::json::object();
    Type const * component = reg.try_get<Type>(entity);
    if(component)
    {
        //this works because of the components' intrusive macro
        json = *component;
    }

    return json;
}


template<typename Type>
inline void TempaltedComponentSerializer<Type>::WriteRegistryFromJson(entt::registry &reg, entt::entity &entity, const nlohmann::json &json)
{
    Type component{json.get<Type>()};
    reg.emplace<Type>(entity, component);
}

}
#endif // TEMPALTEDCOMPONENTSERIALIZER_H
