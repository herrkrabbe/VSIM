#include <ECS/Components/Terrain/CBSplineSurface.h>
#include <ECS/Components/Terrain/CTriangleTerrain.h>
#include <ECS/Components/Rendering/CMesh.h>
#include <Tools/Splines/BSpline.h>

#include <Core/Log.h>
#include <format>

namespace
{
constexpr std::vector<glm::vec3> GetTestControlPoints()
{
    std::vector<glm::vec3> returnVal{};
    for(size_t i{0}; i<4; ++i)
    {
        returnVal.push_back(glm::vec3{i, 0.f, 0.f});
    }
    returnVal.push_back(glm::vec3{0.f, 0.f, 1.f});
    returnVal.push_back(glm::vec3{1.f, 2.f, 1.f});
    returnVal.push_back(glm::vec3{2.f, 2.f, 1.f});
    returnVal.push_back(glm::vec3{3.f, 0.f, 1.f});
    for(size_t i{0}; i<4; ++i)
    {
        returnVal.push_back(glm::vec3{i, 0.f, 2.f});
    }
    return returnVal;
}


}

Spurv::Components::CBSplineSurface::CBSplineSurface()
:
    mNumControlPointsU{4}, mNumControlPointsV{3}, mDegreeU{2}, mDegreeV{2}, mHU{0.1f}, mHV{0.1f},
    mKnotVectorU{0, 0, 0, 1, 2, 2, 2},
    mKnotVectorV{0, 0, 0, 1, 1, 1},
    mControlPoints{GetTestControlPoints()}
{
}

Spurv::Components::CBSplineSurface::CBSplineSurface(size_t numControlPointsU, size_t numControlPointsV, size_t degreeU, size_t degreeV, float hu, float hv, std::vector<float>& knotVectorU, std::vector<float>& knotVectorV, std::vector<glm::vec3>& controlPoints)
	: mNumControlPointsU{ numControlPointsU }, mNumControlPointsV{ numControlPointsV }, mDegreeU{ degreeU }, mDegreeV{ degreeV },
	mHU{ hu }, mHV{ hv }, mKnotVectorU{ knotVectorU }, mKnotVectorV{ knotVectorV }, mControlPoints{ controlPoints }
{
}



Spurv::Components::CBSplineSurface::CBSplineSurface(const CTriangleTerrain &terrain)
	:
	mNumControlPointsU{ (size_t)terrain.mNumVerticesX }, mNumControlPointsV{ (size_t)terrain.mNumVerticesZ },
	mDegreeU{2}, mDegreeV{ 2 }, mHU{ 0.1f }, mHV{ 0.1f }, 
	mKnotVectorU{},
	mKnotVectorV{}, 
	mControlPoints{}
{
	mControlPoints.resize((size_t)terrain.mNumVerticesX * (size_t)terrain.mNumVerticesZ);
	mKnotVectorU.reserve(mNumControlPointsU+3);
	mKnotVectorV.reserve(mNumControlPointsV+3);


	{
		mKnotVectorU.push_back(0.f); mKnotVectorU.push_back(0.f); mKnotVectorU.push_back(0.f);
		float u{1.f};
		for(; u< mNumControlPointsU-2; ++u)
		{
			mKnotVectorU.push_back(u);
		}
		mKnotVectorU.push_back(u); mKnotVectorU.push_back(u); mKnotVectorU.push_back(u);
	}
	{
		mKnotVectorV.push_back(0.f); mKnotVectorV.push_back(0.f); mKnotVectorV.push_back(0.f);
		float v{ 1.f };
		for (; v < mNumControlPointsV - 2; ++v)
		{
			mKnotVectorV.push_back(v);
		}
		mKnotVectorV.push_back(v); mKnotVectorV.push_back(v); mKnotVectorV.push_back(v);
	}

	for(size_t j{0}; j < mNumControlPointsV; ++j)
	{
		for (size_t i{ 0 }; i < mNumControlPointsU; ++i)
		{
			size_t index{ i + mNumControlPointsU * j };
			float x{(float)i};
			float z{ (float)j };
			float y{terrain.mHeightValues.at(index)};
			mControlPoints.at(index) = glm::vec3{x, y, z};
		}
	}
	//LOG(SplineSurface, LogLevel::Info, "Completed constructor");
}

Spurv::Rendering::Internal::MeshData Spurv::Components::CBSplineSurface::MakeMesh(const CBSplineSurface &surface, std::string name)
{
    size_t const numIntervalsU{CalculateNumberOfIntervals(surface.mNumControlPointsU, surface.mDegreeU, surface.mHU)}; //TODO
    size_t const numIntervalsV{CalculateNumberOfIntervals(surface.mNumControlPointsV, surface.mDegreeV, surface.mHV)}; //TODO

    size_t const numPointsU{numIntervalsU+1};
    size_t const numPointsV{numIntervalsV+1};

    std::vector<Rendering::Internal::Vertex> vertexArray(numPointsU*numPointsV, glm::vec3(0.0f));
    std::vector<unsigned int> indexArray(numPointsU*numPointsV*6);

    float x{};
    float z{};
	for (size_t j{ 0 }; j < numPointsV; ++j)
    {
		z = j * surface.mHV;
		auto const startControlPointIntervalV{ Tools::BSpline::FindKnotInterval(z, surface.mDegreeV, surface.mKnotVectorV) };
		for (size_t i{ 0 }; i < numPointsU; ++i)
        {
			x = i * surface.mHU;
			auto const startControlPointIntervalU{ Tools::BSpline::FindKnotInterval(x, surface.mDegreeU, surface.mKnotVectorU) };
            auto const coefficientPair = surface.XYZ_Weights_For_UV_In_Interval(x, z, startControlPointIntervalU, startControlPointIntervalV);
            glm::vec3 point{surface.EvaluateBiquadratic(startControlPointIntervalU, startControlPointIntervalV, coefficientPair.first, coefficientPair.second)};
			vertexArray.at(i + numPointsU*j) = Spurv::Rendering::Internal::Vertex{point, glm::vec3{0.f}, glm::vec2{(float)i/(float)(numPointsU-1), (float)j / (float)(numPointsV-1)}};
        }
    }

    {
        size_t bottomLeft{};
        size_t bottomRight{};
        size_t topRight{};
        size_t topLeft{};
        size_t index{};
		for (size_t j{ 0 }; j < numIntervalsV; ++j)
        {
			for (size_t i{ 0 }; i < numIntervalsU; ++i)
            {
                bottomLeft = i+ numPointsU *j;
                bottomRight = i+1+ numPointsU *j;
                topLeft = i+ numPointsU *(j+1);
                topRight = i+1+numPointsU*(j+1);

                index = bottomLeft*6;
                indexArray.at(index) = bottomLeft;
                indexArray.at(index+1) = topLeft;
                indexArray.at(index+2) = topRight;

                indexArray.at(index+3) = bottomLeft;
                indexArray.at(index+4) = topRight;
                indexArray.at(index+5) = bottomRight;

                //LOG(SplineSurface, LogLevel::Info, "Make triangle One\n\tIndices: {}, {}, {}\n\tVertices: ({}, {}, {}), ({}, {}, {}), ({}, {}, {})",
                //    bottomLeft, topLeft, topRight,
				//	vertexArray.at(bottomLeft).Position.x, vertexArray.at(bottomLeft).Position.y, vertexArray.at(bottomLeft).Position.z,
				//	vertexArray.at(topLeft).Position.x, vertexArray.at(topLeft).Position.y, vertexArray.at(topLeft).Position.z,
				//	vertexArray.at(topRight).Position.x, vertexArray.at(topRight).Position.y, vertexArray.at(topRight).Position.z);
				//LOG(SplineSurface, LogLevel::Info, "Make triangle Two\n\tIndices: {}, {}, {}\n\tVertices: ({}, {}, {}), ({}, {}, {}), ({}, {}, {})",
				//	bottomLeft, topLeft, bottomRight,
				//	vertexArray.at(bottomLeft).Position.x, vertexArray.at(bottomLeft).Position.y, vertexArray.at(bottomLeft).Position.z,
				//	vertexArray.at(topLeft).Position.x, vertexArray.at(topLeft).Position.y, vertexArray.at(topLeft).Position.z,
				//	vertexArray.at(bottomRight).Position.x, vertexArray.at(bottomRight).Position.y, vertexArray.at(bottomRight).Position.z);
            }
        }
    }

    Rendering::Internal::MeshData terrainMeshData = {vertexArray, indexArray, name};
	Rendering::Internal::CalculateNormals(terrainMeshData);
    return terrainMeshData;
}

Spurv::Rendering::Internal::MeshData Spurv::Components::CBSplineSurface::MakeMesh(const CTriangleTerrain &terrain, std::string name)
{
    return MakeMesh(Spurv::Components::CBSplineSurface{terrain}, name);
}

//Spurv::Components::CTriangleTerrain Spurv::Components::CBSplineSurface::ToTriangleTerrain() const
//{
//	size_t const numIntervalsU{ CalculateNumberOfIntervals(mNumControlPointsU, mDegreeU, mHU) }; //TODO
//	size_t const numIntervalsV{ CalculateNumberOfIntervals(mNumControlPointsV, mDegreeV, mHV) }; //TODO
//
//	size_t const numPointsU{ numIntervalsU + 1 };
//	size_t const numPointsV{ numIntervalsV + 1 };
//
//	std::vector<Rendering::Internal::Vertex> vertexArray(numPointsU * numPointsV, glm::vec3(0.0f));
//
//	float x{};
//	float z{};
//	for (size_t j{ 0 }; j < numPointsV; ++j)
//	{
//		z = j * mHV;
//		auto const startControlPointIntervalV{ Tools::BSpline::FindKnotInterval(z, mDegreeV, mKnotVectorV) };
//		for (size_t i{ 0 }; i < numPointsU; ++i)
//		{
//			x = i * mHU;
//			auto const startControlPointIntervalU{ Tools::BSpline::FindKnotInterval(x, mDegreeU, mKnotVectorU) };
//			auto const coefficientPair = XYZ_Weights_For_UV_In_Interval(x, z, startControlPointIntervalU, startControlPointIntervalV);
//			glm::vec3 point{ EvaluateBiquadratic(startControlPointIntervalU, startControlPointIntervalV, coefficientPair.first, coefficientPair.second) };
//			vertexArray.at(i + numPointsU * j) = Spurv::Rendering::Internal::Vertex{ point, glm::vec3{0.f}, glm::vec2{(float)i / (float)(numPointsU - 1), (float)j / (float)(numPointsV - 1)} };
//		}
//	}
//	return CTriangleTerrain{numPointsU, numPointsV, };
//}

size_t Spurv::Components::CBSplineSurface::CalculateNumberOfIntervals(size_t const numControlPoints, size_t const degree, float const interval)
{
	if (numControlPoints < degree)
	{
		throw;
	}
	auto one{ numControlPoints - degree };
	//auto one{numControlPoints-1};
	auto two{ static_cast<float>(one) };
	auto three{ two / interval };
	auto four{ floor(three) };
	auto five{ static_cast<size_t>(four) };
	return five;
}


std::pair<glm::vec3, glm::vec3> Spurv::Components::CBSplineSurface::XYZ_Weights_For_UV_In_Interval(const float currentU, const float currentV,
    const int indexOfLastControlPointInIntervalU, const int indexOfLastControlPointInIntervalV) const
{
    float value_T_For_Lerp1_U = (currentU - mKnotVectorU[indexOfLastControlPointInIntervalU-1]) /
        (mKnotVectorU[indexOfLastControlPointInIntervalU+1] - mKnotVectorU[indexOfLastControlPointInIntervalU-1]);

    float value_T_For_Lerp2_U = (currentU - mKnotVectorU[indexOfLastControlPointInIntervalU]) /
        (mKnotVectorU[indexOfLastControlPointInIntervalU+2] - mKnotVectorU[indexOfLastControlPointInIntervalU]);

    float value_To_C1_From_B1_U = 1 - value_T_For_Lerp1_U;
    float value_To_C2_From_B1_U = value_T_For_Lerp1_U;
    float value_To_C2_From_B2_U = 1 - value_T_For_Lerp2_U;
    float value_To_C3_From_B2_U = value_T_For_Lerp2_U;



    float value_T_For_Lerp3_U = (currentU - mKnotVectorU[indexOfLastControlPointInIntervalU]) /
        (mKnotVectorU[indexOfLastControlPointInIntervalU+1] - mKnotVectorU[indexOfLastControlPointInIntervalU]);

    float value_To_B1_From_A1_U = 1 - value_T_For_Lerp3_U;
    float value_To_B2_From_A1_U = value_T_For_Lerp3_U;

    float value_C1_Weight_U = value_To_C1_From_B1_U * value_To_B1_From_A1_U;
    float value_C2_Weight_U = value_To_C2_From_B1_U * value_To_B1_From_A1_U   +   value_To_C2_From_B2_U * value_To_B2_From_A1_U;
    float value_C3_Weight_U = value_To_C3_From_B2_U * value_To_B2_From_A1_U;

    glm::vec3 weight_From_C1_to_C3_U = {value_C1_Weight_U, value_C2_Weight_U, value_C3_Weight_U};




    float value_T_For_Lerp1_V = (currentV - mKnotVectorV[indexOfLastControlPointInIntervalV-1]) /
        (mKnotVectorV[indexOfLastControlPointInIntervalV+1] - mKnotVectorV[indexOfLastControlPointInIntervalV-1]);

    float value_T_For_Lerp2_V = (currentV - mKnotVectorV[indexOfLastControlPointInIntervalV]) /
        (mKnotVectorV[indexOfLastControlPointInIntervalV+2] - mKnotVectorV[indexOfLastControlPointInIntervalV]);


    float value_To_C1_From_B1_V = 1 - value_T_For_Lerp1_V;
    float value_To_C2_From_B1_V = value_T_For_Lerp1_V;
    float value_To_C2_From_B2_V = 1 - value_T_For_Lerp2_V;
    float value_To_C3_From_B2_V = value_T_For_Lerp2_V;



    float value_T_For_Lerp3_V = (currentV - mKnotVectorV[indexOfLastControlPointInIntervalV]) /
        (mKnotVectorV[indexOfLastControlPointInIntervalV+1] - mKnotVectorV[indexOfLastControlPointInIntervalV]);

    float value_To_B1_From_A1_V = 1 - value_T_For_Lerp3_V;
    float value_To_B2_From_A1_V = value_T_For_Lerp3_V;

    float value_C1_Weight_V = value_To_C1_From_B1_V * value_To_B1_From_A1_V;
    float value_C2_Weight_V = value_To_C2_From_B1_V * value_To_B1_From_A1_V   +   value_To_C2_From_B2_V * value_To_B2_From_A1_V;
    float value_C3_Weight_V = value_To_C3_From_B2_V * value_To_B2_From_A1_V;



    glm::vec3 weight_From_C1_to_C3_V = {value_C1_Weight_V, value_C2_Weight_V, value_C3_Weight_V};


    return {weight_From_C1_to_C3_U, weight_From_C1_to_C3_V};
}

glm::vec3 Spurv::Components::CBSplineSurface::EvaluateBiquadratic(const size_t startControlPointIntervalU, const size_t startControlPointIntervalV, const glm::vec3 &bu, const glm::vec3 &bv) const
{
    glm::vec3 result{0.f};
	glm::mat3 weights{{bu.x * bv.x, bu.x * bv.y, bu.x * bv.z}, {bu.y * bv.x, bu.y * bv.y, bu.y * bv.z}, {bu.z * bv.x, bu.z * bv.y, bu.z * bv.z}};
   
	size_t const indexOfFirstControlPointInIntervalU{ startControlPointIntervalU -2};
	size_t const indexOfFirstControlPointInIntervalV{ startControlPointIntervalV -2};
   
	for (size_t j{ 0 }; j < 3; ++j)
	{
		size_t const indexControlPointV{ indexOfFirstControlPointInIntervalV + j };
		for (size_t i{ 0 }; i < 3; ++i)
		{
			size_t const indexControlPointU{ indexOfFirstControlPointInIntervalU + i };
			size_t const index{indexControlPointU + mNumControlPointsU*indexControlPointV};
			//if(index >= 0)
			//{
			//	LOG(SplineSurface, LogLevel::Info, "Control point index: {}, indexControlPointU: {}, indexControlPointV: {}", index, indexControlPointU, indexControlPointV);
			//}
			
   
           auto const & controlPoint = mControlPoints.at(index);
           auto const value = weights[i][j] * controlPoint;
           result += value;
		}
	}
	return result;
}

