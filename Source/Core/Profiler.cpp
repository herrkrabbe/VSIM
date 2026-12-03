//
// Created by marti on 04/09/2026.
//

#include <cstdio>
#include <Core/Profiler.h>

#include <glad/gl.h>
void Spurv::Tools::GpuTimer::Init()
{
    glGenQueries(QueryCount, Queries);
}

void Spurv::Tools::GpuTimer::Shutdown()
{
    glDeleteQueries(QueryCount, Queries);
    for (unsigned int& query : Queries)
        query = 0;

    WriteIndex = 0;
    FramesIssued = 0;
}

void Spurv::Tools::GpuTimer::Begin()
{
    glBeginQuery(GL_TIME_ELAPSED, Queries[WriteIndex]);
}

void Spurv::Tools::GpuTimer::End()
{
    glEndQuery(GL_TIME_ELAPSED);

    const int readIndex = (WriteIndex + 1) % QueryCount;

    if (FramesIssued >= QueryCount)
    {
        GLint available = 0;
        glGetQueryObjectiv(Queries[readIndex], GL_QUERY_RESULT_AVAILABLE, &available);
        if (available)
        {
            GLuint64 nanoseconds = 0;
            glGetQueryObjectui64v(Queries[readIndex], GL_QUERY_RESULT, &nanoseconds);

            // 1 000 000.0
            LastMilliseconds = static_cast<double>(nanoseconds) / 1000000.0;
        }
    }

    WriteIndex = readIndex;
    FramesIssued++;
}



float Spurv::Tools::Profiler::ProfilerSamplerGetter(void* data, int Index)
{
    const RollingAverage* averageData = static_cast<const RollingAverage*>(data);
    return static_cast<float>(averageData->Samples[Index]);
}

void Spurv::Tools::Profiler::UpdateProfiler(float deltaTime)
{
    mCpuAverage.Push(mCpuMilliseconds);
    mUiRenderingAverage.Push(mUiRenderingMilliseconds);
    mSwapBufferAverage.Push(mSwapBufferMilliseconds);
    mGpuAverage.Push(mGpuTimer.GetMilliseconds());
    mFrameAverage.Push(deltaTime * 1000.0f);
}

void Spurv::Tools::Profiler::CloseProfiler()
{
    mGpuTimer.Shutdown();
}
