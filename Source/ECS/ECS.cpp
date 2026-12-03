#include <ECS/ECS.h>
#include <ECS/Components.h>
#include <ECS/Serialization/TempaltedComponentSerializer.h>
#include <Core/Log.h>
#include <Tools/ComponentUtilities.h>
#include <iostream>

namespace {
	inline void SetupComponentReflection(Spurv::ECS & ecs)
	{
		{
			//RegisterComponent<>("");
			using namespace Spurv::Components;
			using namespace entt::literals;
			entt::meta_factory<glm::vec3>()
				.type("vec3"_hs, "vec3")
				.data<&glm::vec3::x>("x"_hs, "x")
				.data<&glm::vec3::y>("y"_hs, "y")
				.data<&glm::vec3::z>("z"_hs, "z");

			ecs.RegisterComponent<CActivatedCamera>("CActivatedCamera")
				.type("CActivatedCamera"_hs, "CActivatedCamera")
				.data<&CActivatedCamera::mFOV>("mFOV"_hs, "mFOV")
				.data<&CActivatedCamera::bInheritParentRotation>("bInheritParentRotation"_hs, "bInheritParentRotation")
				.data<&CActivatedCamera::mUpVector>("mUpVector"_hs, "mUpVector")
				.data<&CActivatedCamera::mForwardVector>("mForwardVector"_hs, "mForwardVector");

			ecs.RegisterComponent<CBSplineSurface>("CBSplineSurface")
				.type("CBSplineSurface"_hs, "CBSplineSurface")
				.data<&CBSplineSurface::mNumControlPointsU>("mNumControlPointsU"_hs, "mNumControlPointsU")
				.data<&CBSplineSurface::mNumControlPointsV>("mNumControlPointsV"_hs, "mNumControlPointsV")
				.data<&CBSplineSurface::mDegreeU>("mDegreeU"_hs, "mDegreeU")
				.data<&CBSplineSurface::mDegreeV>("mDegreeV"_hs, "mDegreeV")
				.data<&CBSplineSurface::mHU>("mHU"_hs, "mHU")
				.data<&CBSplineSurface::mHV>("mHV"_hs, "mHV")
				.data<&CBSplineSurface::mKnotVectorU>("mKnotVectorU"_hs, "mKnotVectorU")
				.data<&CBSplineSurface::mKnotVectorV>("mKnotVectorV"_hs, "mKnotVectorV")
				.data<&CBSplineSurface::mControlPoints>("mControlPoints"_hs, "mControlPoints");
				//.data<&CBSplineSurface::mKnotVectorU>("mKnotVectorU"_hs, "mKnotVectorU")
				//.data<&CBSplineSurface::mKnotVectorV>("mKnotVectorV"_hs, "mKnotVectorV")
				//.data<&CBSplineSurface::mControlPoints>("mControlPoints"_hs, "mControlPoints");

			//ecs.RegisterComponent<CChild>("CChild"); //special case. do not add
			entt::meta_factory<CChild>()
				.type("CChild"_hs, "CChild")
				.data<&CChild::mParent>("mParent"_hs, "mParent");


			ecs.RegisterComponent<CColliderAABB>("CColliderAABB")
				.type("CColliderAABB"_hs, "CColliderAABB")
				.data<&CColliderAABB::mHalfExtent>("mHalfExtent"_hs, "mHalfExtent");

			ecs.RegisterComponent<CColliderOBB>("CColliderOBB")
				.type("CColliderOBB"_hs, "CColliderOBB")
				.data<&CColliderOBB::mHalfExtent>("mHalfExtent"_hs, "mHalfExtent");

			ecs.RegisterComponent<CColliderSphere>("CColliderSphere")
				.type("CColliderSphere"_hs, "CColliderSphere")
				.data<&CColliderSphere::mRadius>("mRadius"_hs, "mRadius");

			ecs.RegisterComponent<CLight>("CLight")
				.type("CLight"_hs, "CLight")
				.data<&CLight::mColour>("mColour"_hs, "mColour");

			ecs.RegisterComponent<CLinearPath>("CLinearPath")
				.type("CLinearPath"_hs, "CLinearPath")
				.data<&CLinearPath::mPath>("mPath"_hs, "mPath");

			//ecs.RegisterComponent<CMesh>("CMesh"); // Has its own serializer
			
			//ecs.RegisterComponent<CParent>("CParent"); //special case. do not add
			entt::meta_factory<CParent>()
				.type("CParent"_hs, "CParent")
				.data<&CParent::mChildren>("mChildren"_hs, "mChildren");

			ecs.RegisterComponent<CPhysicsBall>("CPhysicsBall")
				.type("CPhysicsBall"_hs, "CPhysicsBall")
				.data<&CPhysicsBall::mRadius>("mRadius"_hs, "mRadius");

			ecs.RegisterComponent<CPlayerTag>("CPlayerTag")
				.type("CPlayerTag"_hs, "CPlayerTag")
				.data<&CPlayerTag::mFillerValue>("mFillerValue"_hs, "mFillerValue");

			ecs.RegisterComponent<CScript>("CScript"); //not working

			ecs.RegisterComponent<CStaticPhysicsObject>("CStaticPhysicsObject");

			ecs.RegisterComponent<CTransform>("CTransform")
				.type("CTransform"_hs, "CTransform")
				.data<&CTransform::mTranslate>("mTranslate"_hs, "mTranslate")
				.data<&CTransform::mPitchYawRoll>("mPitchYawRoll"_hs, "mPitchYawRoll")
				.data<&CTransform::mScale>("mScale"_hs, "mScale");

			ecs.RegisterComponent<CTriangleTerrain>("CTriangleTerrain")
				.type("CTriangleTerrain"_hs, "CTriangleTerrain")
				.data<&CTriangleTerrain::mNumVerticesX>("mNumVerticesX"_hs, "mNumVerticesX")
				.data<&CTriangleTerrain::mNumVerticesZ>("mNumVerticesZ"_hs, "mNumVerticesZ")
				.data<&CTriangleTerrain::mHeightValues>("mHeightValues"_hs, "mHeightValues");

			ecs.RegisterComponent<CVelocityRotation>("CVelocityRotation")
				.type("CVelocityRotation"_hs, "CVelocityRotation")
				.data<&CVelocityRotation::mVelocity>("mVelocity"_hs, "mVelocity")
				.data<&CVelocityRotation::mAngularVelocity>("mAngularVelocity"_hs, "mAngularVelocity")
				.data<&CVelocityRotation::mAcceleration>("mAcceleration"_hs, "mAcceleration")
				.data<&CVelocityRotation::mAngularAcceleration>("mAngularAcceleration"_hs, "mAngularAcceleration");


		}
	}

	struct CRecalculateDoneTag
	{

	};

	void RecalculateTransformSingleEntity(entt::registry & reg, entt::entity self, Spurv::Components::CTransform const & selfTransform)
	{
		using namespace Spurv::Components;
		bool needsRecalculation{ reg.all_of<CDirtyTag>(self) && !reg.all_of<CRecalculateDoneTag>(self)};
		if (!needsRecalculation)
		{
			return;
		}
		CChild* selfChildComponent{ reg.try_get<CChild>(self) };
		if (!selfChildComponent)
		{
			selfTransform.RecalculateTransform();
			reg.emplace<CRecalculateDoneTag>(self);
			return;
		}
		
		entt::entity parent{ selfChildComponent->mParent };
		CTransform* parentTransform{ reg.try_get<CTransform>(parent) };
		if (!parentTransform)
		{
			selfTransform.RecalculateTransform();
			reg.emplace<CRecalculateDoneTag>(self);
			return;
		}
		RecalculateTransformSingleEntity(reg, parent, *parentTransform);
		selfTransform.RecalculateTransform(parentTransform->GetPreviousTransform());
		reg.emplace<CRecalculateDoneTag>(self);
	}
}

Spurv::ECS::ECS()
{

	SetupComponentReflection(*this);
}

Spurv::ECS::~ECS() {}

void Spurv::ECS::UpdatePhysics(const float &dt)
{
    for(auto& sys : mSystemsPhysics)
    {
        sys.second->Execute(registry, dt);
    }
}

void Spurv::ECS::UpdatePostPhysics(const float &dt)
{
    for(auto& sys : mSystemsPostPhysics)
    {
        sys.second->Execute(registry, dt);
    }
}

void Spurv::ECS::UpdateDirtyTransform()
{
	auto transformUpdateView = registry.view<Components::CDirtyTag const, Components::CTransform const>();
	for (auto&& [entity, transform] : transformUpdateView.each())
	{
		RecalculateTransformSingleEntity(registry, entity, transform);
	}
	registry.clear<CRecalculateDoneTag>();
	registry.clear<Components::CDirtyTag>();
}

void Spurv::ECS::UpdateCollisionDetection(const float &dt)
{
    for(auto& sys : mSystemsCollisionDetection)
    {
        sys.second->Execute(registry, dt);
    }
}

void Spurv::ECS::UpdateCollisionHandling(const float &dt)
{
    for(auto& sys : mSystemsCollisionHandling)
    {
        sys.second->Execute(registry, dt);
    }
}

void Spurv::ECS::UpdatePreRender(const float &dt)
{
    for(auto& sys : mSystemsPreRender)
    {
        sys.second->Execute(registry, dt);
    }
}

void Spurv::ECS::UpdateCleanup()
{
	for (auto& sys : mSystemsCleanup)
	{
		sys.second->Execute(registry, 0.f);
	}
}

void Spurv::ECS::UpdateDestroyEntities()
{
    auto view = registry.view<Components::CDestroyTag const>();
    std::vector<entt::entity> entitiesToDestroy;
    for(auto e : view) //not by reference because we explicitly want a copy of the entity
    {
        //specific destruction for Parent and children
        auto * childComponent = registry.try_get<Components::CChild>(e);
        if(childComponent)
        {
            entt::entity nullentity{entt::null};
            Tools::Reparent(registry, nullentity, e);
        }
        auto * parentcomponent = registry.try_get<Components::CParent>(e);
        if(parentcomponent)
        {
            auto childTree = Tools::GetSelfAndChildrenTree(registry, e);
            entitiesToDestroy.insert(entitiesToDestroy.end(), childTree.begin(), childTree.end());
            continue;
        }
        //explicitly want a copy of
        entitiesToDestroy.push_back(e);
    }
    for(auto &e : entitiesToDestroy)
    {
        if(!registry.valid(e)) continue;
        registry.destroy(e);
    }
}

nlohmann::json Spurv::ECS::Serialize()
{
    nlohmann::json json = Serialize(registry);
    // auto text = json.dump();
    // LOG(Serialize, LogLevel::Info, "{}", text);
    return json;
}

nlohmann::json Spurv::ECS::Serialize(const entt::registry &reg)
{
    nlohmann::json json;

    auto allEntitiesView = reg.view<entt::entity>(entt::exclude<Components::CChild>);
    for(auto entity : allEntitiesView)
    {
        nlohmann::json entity_json = SerializeEntity(entity, reg);
        if(entity_json.empty()) continue;
        json["Entities"].push_back(entity_json);
    }

    for (auto &serializer : mSerializableComponents)
        serializer.second->AfterSerialization(json);

    return json;
}

void Spurv::ECS::Deserialize(const nlohmann::json &json)
{
    Deserialize(json, registry);
}

void Spurv::ECS::Deserialize(const nlohmann::json &json, entt::registry &reg)
{
    reg.clear();

    for (auto &serializer : mSerializableComponents)
        serializer.second->BeforeDeserialization(json);

    auto entities = json["Entities"].items();
    for(auto& [index, entity] : entities)
    {
        // std::string str{entity.dump(3)};
        // std::cout << str << std::endl;
        DeserializeEntity(entity, reg);

    }
}

nlohmann::json Spurv::ECS::SerializeEntity(const entt::entity &entity, const entt::registry &reg)
{
    nlohmann::json json = nlohmann::json::object();
    for(auto& componentSerializer : mSerializableComponents)
    {
        nlohmann::json componentJson = componentSerializer.second->Serialize(reg, entity);
        if(componentJson.empty()) continue;
        // https://stackoverflow.com/a/73530558 for the double initialiser list
        json[componentSerializer.first] = componentJson;
    }
    Components::CParent const * parentComponent = reg.try_get<Components::CParent>(entity);
    if(parentComponent)
    {
        nlohmann::json childrenArray = nlohmann::json::array();
        for(entt::entity const & child : parentComponent->mChildren)
        {
            nlohmann::json childJson = SerializeEntity(child, reg);
            if(childJson.empty()) continue;
            childrenArray.push_back(childJson);
        }
        if (!childrenArray.empty())
        {
            json["Children"] = childrenArray;
        }
    }

    return json;
}

entt::entity Spurv::ECS::DeserializeEntity(nlohmann::json const & json, entt::registry & reg)
{
    if(json.empty())
    {
        return entt::null;
    }
    entt::entity entity{reg.create()};
    auto componentsJson = json.items();
    for(auto& [componentName, componentContent] : componentsJson)
    {
        // std::cout << "componentName: " << componentName << ", componentContent: " << componentContent << std::endl;
        if(componentName == "Children")
        {
            auto children = json["Children"].items();
            for(auto& [index, childJson] : children)
            {
                entt::entity child{DeserializeEntity(childJson, reg)};
                if(child == entt::null)
                {
                    continue;
                }
                Tools::Reparent(reg, entity, child);
            }
            continue;
        }
        bool canDeserializeComponent = mSerializableComponents.contains(componentName);
        if(!canDeserializeComponent)
        {
            continue;
        }
        mSerializableComponents.at(componentName)->Deserialize(reg, entity, componentContent);
    }
    return entity;
}

void Spurv::ECS::AddSystemPhysics(std::unique_ptr<System> sys)
{
    mSystemsPhysics.insert_or_assign(sys->GetName(), std::move(sys));
}

void Spurv::ECS::AddSystemPostPhysics(std::unique_ptr<System> sys)
{
    mSystemsPostPhysics.insert_or_assign(sys->GetName(), std::move(sys));
}

void Spurv::ECS::AddSystemCollisionDetection(std::unique_ptr<System> sys)
{
    mSystemsCollisionDetection.insert_or_assign(sys->GetName(), std::move(sys));
}

void Spurv::ECS::AddSystemCollisionHandling(std::unique_ptr<System> sys)
{
    mSystemsCollisionHandling.insert_or_assign(sys->GetName(), std::move(sys));
}

void Spurv::ECS::AddSystemPreRender(std::unique_ptr<System> sys)
{
    mSystemsPreRender.insert_or_assign(sys->GetName(), std::move(sys));
}

void Spurv::ECS::AddSystemCleanup(std::unique_ptr<Spurv::System> sys)
{
	mSystemsCleanup.insert_or_assign(sys->GetName(), std::move(sys));
}


