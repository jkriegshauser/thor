#include "../time_util.h"

#include "../atomic_integer.h"

#define WIN32_EXTRA_LEAN 1
#include <Windows.h>

#pragma comment(lib, "winmm.lib")

namespace
{
    // Number of 100ns increments from 1/1/1601 to 1/1/1970. This is because seconds_now() is based on
    // 1/1/1970 whereas GetSystemTimeAsFileTime gives us 100ns increments since 1/1/1601.
    const uint64 EpochAdjustment = 116444736000000000ULL;

    static thor::atomic_integer<uint64> ms_val(0);
    static thor::atomic_integer<DWORD>  ms_last(0);

    uint64 get_frequency()
    {
        LARGE_INTEGER li;
        ::QueryPerformanceFrequency(&li);
        return li.QuadPart;
    }
    
    static uint64 frequency = get_frequency();
}

namespace thor
{

namespace time
{

seconds seconds_now() THOR_NOTHROW
{
    static DWORD lastUpdateTick = 0;
    static uint64 lastTime = 0;
    if ((::GetTickCount() - lastUpdateTick) > 10)
    {
        THOR_COMPILETIME_ASSERT(sizeof(FILETIME) == sizeof(uint64), InvalidAssumption);
        ::GetSystemTimeAsFileTime((LPFILETIME)&lastTime);
        lastTime -= EpochAdjustment;
        lastTime /= 10000000ULL; // Convert 100ns units to seconds
    }
    return seconds(lastTime);
}

milliseconds milliseconds_now() THOR_NOTHROW
{
    DWORD l, now = timeGetTime();

    // Atomically set last=now where l contains the last known value of last
    do {
        l = ms_last.get();
    } while (ms_last.compare_exchange(now, l) != l);

    if (l == 0)
    {
        // First call; set timer resolution high
        timeBeginPeriod(1);
    }

    ms_val += (now - l);
    return milliseconds(ms_val.get());
}

microseconds microseconds_now() THOR_NOTHROW
{
    LARGE_INTEGER li;
    ::QueryPerformanceCounter(&li);

    uint64 high = li.HighPart * 1000000ULL;
    uint64 low = li.LowPart * 1000000ULL;
    uint64 val = ((high / frequency) << 32) + ((((high % frequency) << 32) + low) / frequency);
    return microseconds(val);
}

nanoseconds nanoseconds_now() THOR_NOTHROW
{
    LARGE_INTEGER li;
    ::QueryPerformanceCounter(&li);

    uint64 high = li.HighPart * 1000000000ULL;
    uint64 low = li.LowPart * 1000000000ULL;
    uint64 val = ((high / frequency) << 32) + ((((high % frequency) << 32) + low) / frequency);
    return nanoseconds(val);
}

}

}