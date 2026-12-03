#ifndef TIMER_H
#define TIMER_H
#include <chrono>
namespace Spurv::Tools
{
// T can be for example std::chrono::
template <typename T, typename ratio>
class Timer
{
    typedef std::chrono::duration<T, ratio> dur;
public:
    Timer() : mPreviousDuration(dur::zero()), mPreviousTime(std::chrono::steady_clock::now())
    {

    }
    Timer(float TickMultiplier) : mTickMultiplier(TickMultiplier), mPreviousDuration(dur::zero()), mPreviousTime(std::chrono::steady_clock::now())
    {
    }

    void Reset()
    {
        mPreviousDuration = dur::zero();
        mPreviousTime = std::chrono::steady_clock::now();
    }

    dur const & Tick()
    {
        std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();;
        mPreviousDuration = std::chrono::duration_cast<dur>(now - mPreviousTime) * mTickMultiplier;
        mPreviousTime = now;
        return mPreviousDuration;
    }

    inline std::chrono::steady_clock::time_point const & GetPreviousTime() {return mPreviousTime;}
    inline dur const & GetPreviousDuration() {return mPreviousDuration;}


    float mTickMultiplier{1.0};
private:
    std::chrono::steady_clock::time_point mPreviousTime;
    dur mPreviousDuration;
};
}
#endif // TIMER_H
