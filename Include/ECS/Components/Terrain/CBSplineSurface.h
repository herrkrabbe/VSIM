#ifndef CBSPLINESURFACE_H
#define CBSPLINESURFACE_H

#include <vector>
#include <glm/glm.hpp>
#include <Tools/GlmJson.h>
#include <nlohmann_json/json.hpp>
#include <Asset/MeshData.h>



namespace Spurv::Components
{
struct CTriangleTerrain;

struct CBSplineSurface
{
    size_t mNumControlPointsU{0};
    size_t mNumControlPointsV{0};
    size_t mDegreeU{2};
    size_t mDegreeV{2};
    float mHU{0.1f};
    float mHV{0.1f};

    std::vector<float> mKnotVectorU{};
    std::vector<float> mKnotVectorV{};
    std::vector<glm::vec3> mControlPoints{};



public:
    CBSplineSurface();
	CBSplineSurface(
		size_t numControlPointsU, size_t numControlPointsV, size_t degreeU, size_t degreeV, float hu,
		float hv, std::vector<float> & knotVectorU, std::vector<float> & knotVectorV, std::vector<glm::vec3> & controlPoints );
    CBSplineSurface(CTriangleTerrain const & terrain);
    static Rendering::Internal::MeshData MakeMesh(CBSplineSurface const & surface, std::string name = "");
    static Rendering::Internal::MeshData MakeMesh(CTriangleTerrain const & terrain, std::string name = "");
	//Spurv::Components::CTriangleTerrain ToTriangleTerrain() const ;
	

	NLOHMANN_DEFINE_TYPE_INTRUSIVE(CBSplineSurface, mNumControlPointsU, mNumControlPointsV, mDegreeU, mDegreeV, mHU, mHV, mKnotVectorU, mKnotVectorV, mControlPoints);

private:
	friend CTriangleTerrain;
	static size_t CalculateNumberOfIntervals(size_t const numControlPoints, size_t const degree, float const interval);
    /**
     * Called B2 in the book
     * @return X, Y, Z weights for U and V respectively
     */
    std::pair<glm::vec3, glm::vec3> XYZ_Weights_For_UV_In_Interval(float const currentU, float const currentV,
                                       int const indexOfLastControlPointInIntervalU, int const indexOfLastControlPointInIntervalV) const;
    glm::vec3 EvaluateBiquadratic(size_t const startControlPointIntervalU, size_t const startControlPointIntervalV, glm::vec3 const & bu, glm::vec3 const & bv) const;
	
};
}



#endif // CBSPLINESURFACE_H
