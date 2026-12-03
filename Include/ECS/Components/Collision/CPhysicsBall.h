#ifndef CPHYSICSBALL_H
#define CPHYSICSBALL_H
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{

enum class EPhysicsBallState
{
	Ground
	, Air
};

NLOHMANN_JSON_SERIALIZE_ENUM(EPhysicsBallState,
							 {
								  {EPhysicsBallState::Ground, "Ground"}
								  , {EPhysicsBallState::Air, "Air"}
							 }
);

struct CPhysicsBall
{
    float mRadius{1.f};
	float mMass{ 1.f };
	EPhysicsBallState eState{ EPhysicsBallState::Ground };
	NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(CPhysicsBall, mRadius, mMass, eState);
};

}
#endif // CPHYSICSBALL_H
