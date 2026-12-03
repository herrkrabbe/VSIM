#ifndef ECS_H
#define ECS_H
#include <entt/entt.hpp>

#include "System.h"
#include <memory>
#include <map> //ordered map instead of unordered for iteration performance
#include <unordered_map>

#include <ECS/Serialization/AbstractComponentSerializer.h>
#include <ECS/Serialization/TempaltedComponentSerializer.h>
namespace Spurv

{
class ECS
{
public:
    entt::registry registry;
private:
    std::map<std::string, std::unique_ptr<Spurv::System>> mSystemsPhysics;
    std::map<std::string, std::unique_ptr<Spurv::System>> mSystemsPostPhysics;
    std::map<std::string, std::unique_ptr<Spurv::System>> mSystemsCollisionDetection;
    std::map<std::string, std::unique_ptr<Spurv::System>> mSystemsCollisionHandling;
    std::map<std::string, std::unique_ptr<Spurv::System>> mSystemsPreRender;
	std::map<std::string, std::unique_ptr<Spurv::System>> mSystemsCleanup;
    std::unordered_map<std::string, std::unique_ptr<Spurv::AbstractComponentSerializer>> mSerializableComponents;
public:
    ECS();
    ~ECS();


    void UpdatePhysics(float const &  dt);
    void UpdatePostPhysics(float const &  dt);
	void UpdateDirtyTransform();
    void UpdateCollisionDetection(float const &  dt);
    void UpdateCollisionHandling(float const &  dt);
    void UpdatePreRender(float const &  dt);
	void UpdateCleanup();
    void UpdateDestroyEntities();
	

    void AddSystemPhysics           (std::unique_ptr<Spurv::System> sys);
    void AddSystemPostPhysics       (std::unique_ptr<Spurv::System> sys);
    void AddSystemCollisionDetection(std::unique_ptr<Spurv::System> sys);
    void AddSystemCollisionHandling (std::unique_ptr<Spurv::System> sys);
    void AddSystemPreRender         (std::unique_ptr<Spurv::System> sys);
	void AddSystemCleanup			(std::unique_ptr<Spurv::System> sys);

    template <typename Type>
	entt::meta_factory<Type> RegisterComponent(std::string name)
    {
        mSerializableComponents.insert_or_assign(name, std::move(std::make_unique<Spurv::TempaltedComponentSerializer<Type>>(name)));
		return entt::meta_factory<Type>{};
    }
    void RegisterSerialization(std::unique_ptr<AbstractComponentSerializer>& serializer)
    {
        mSerializableComponents.insert_or_assign(serializer->mName, std::move(serializer));
    }

    nlohmann::json Serialize();
    nlohmann::json Serialize(entt::registry const & reg);
    void Deserialize(nlohmann::json const & json);
    void Deserialize(nlohmann::json const & json, entt::registry & reg);
private:
    nlohmann::json SerializeEntity(entt::entity const & entity, entt::registry const & reg);
    entt::entity DeserializeEntity(nlohmann::json const & json, entt::registry & reg);

    //void SaveToFile(const std::string& filePath)
};
}
#endif // ECS_H
