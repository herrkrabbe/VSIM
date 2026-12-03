#ifndef CTRIANGLETERRAIN_H
#define CTRIANGLETERRAIN_H
#include <vector>
#include <nlohmann_json/json.hpp>
namespace Spurv::Components
{
//struct CBSplineSurface;
struct CTriangleTerrain
{
    CTriangleTerrain(const CTriangleTerrain &) = default;
    CTriangleTerrain(CTriangleTerrain &&) = default;
    CTriangleTerrain &operator=(const CTriangleTerrain &) = delete;
    CTriangleTerrain &operator=(CTriangleTerrain &&) = delete;
	CTriangleTerrain(int mNumVerticesX, int mNumVerticesZ,
		std::vector<float> mHeightValues)
		: mNumVerticesX(mNumVerticesX), mNumVerticesZ(mNumVerticesZ),
		mHeightValues(std::move(mHeightValues)),
		mFrictionXEnd(mNumVerticesX / 2), mFrictionYEnd( mNumVerticesZ / 2 )
	{};
    CTriangleTerrain() = default;
	//CTriangleTerrain(CBSplineSurface const & spline);
    int const mNumVerticesX{};
    int const mNumVerticesZ{};
    std::vector<float> mHeightValues{};
	int const mFrictionXEnd{};
	int const mFrictionYEnd{};
	float mFrictionStandard{0.3f};
	float mFrictionHigh{0.5f};
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CTriangleTerrain, mNumVerticesX, mNumVerticesZ,
                                   mHeightValues);
};

inline void from_json(const nlohmann::json& json, CTriangleTerrain& terrain)
{
    const_cast<int&>(terrain.mNumVerticesX) = json["mNumVerticesX"].get<int>();
    const_cast<int&>(terrain.mNumVerticesZ) = json["mNumVerticesZ"].get<int>();
    terrain.mHeightValues = json["mHeightValues"].get<std::vector<float>>();
}

}
#endif // CTRIANGLETERRAIN_H
