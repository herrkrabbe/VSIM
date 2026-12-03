//
// Created by marti on 04/09/2026.
//

#ifndef SPURV_PROFILER_H
#define SPURV_PROFILER_H
#include "Timer.h"

namespace Spurv::Tools
{
struct RollingAverage
{
    static constexpr int Capacity = 480;

    double Samples[Capacity] = {};
    int Next = 0;
    int Count = 0;

    void Push(double Value)
    {
        Samples[Next] = Value;
        Next = (Next + 1) % Capacity;

        if (Count < Capacity)
            Count++;
    }

    double Average() const
    {
        if (Count == 0)
            return 0.0;

        double Sum = 0.0;
        for (int i = 0; i < Count; i++)
            Sum += Samples[i];

        return Sum / Count;
    }

    double Max() const
    {
        double max = 0.0;
        for (int i = 0; i < Count; i++)
            if (Samples[i] > max)
                max = Samples[i];

        return max;
    }

    void Reset()
    {
        Next = 0;
        Count = 0;
    }
};

class GpuTimer
{
private:
    static constexpr int QueryCount = 4;

    unsigned int Queries[QueryCount] = {};
    int WriteIndex = 0;
    int FramesIssued = 0;
    double LastMilliseconds = 0.0f;

public:
    void Init();
    void Shutdown();

    void Begin();
    void End();

    double GetMilliseconds() const { return LastMilliseconds; };
};




struct Profiler
{
public:
    Timer<double, std::ratio<1, 1000>> mProfilerTimer;
    GpuTimer mGpuTimer;

    RollingAverage mCpuAverage;
    RollingAverage mUiRenderingAverage;
    RollingAverage mSwapBufferAverage;
    RollingAverage mGpuAverage;
    RollingAverage mFrameAverage;

    double mUiRenderingMilliseconds = 0.0;
    double mSwapBufferMilliseconds = 0.0;
    double mCpuMilliseconds = 0.0;

public:
    static float ProfilerSamplerGetter(void* data, int Index);
    void UpdateProfiler(float deltaTime);
    void CloseProfiler();

};

}
#endif //SPURV_PROFILER_H
