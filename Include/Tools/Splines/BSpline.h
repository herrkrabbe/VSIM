#ifndef BSPLINE_H
#define BSPLINE_H

namespace Spurv::Tools
{
    namespace BSpline
    {
    inline size_t FindKnotInterval(float const t, size_t const degree, std::vector<float> const & knotVector)
    {
        size_t minVectorLength{2+degree};
        if(knotVector.size() < minVectorLength)
        {
            throw("knot vector was too small");
        }
        size_t n{knotVector.size()-1-degree};
        size_t indexOfLastControlPointInInterval{n-1};
        while(t < knotVector.at(indexOfLastControlPointInInterval) && indexOfLastControlPointInInterval>degree)
        {
            --indexOfLastControlPointInInterval;
        }
        return indexOfLastControlPointInInterval;
    }
    }
    namespace BSplineSurcace
    {

    }
}

#endif // BSPLINE_H
