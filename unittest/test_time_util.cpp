#include "test_common.h"

#include "../time_util.h"
#include "../system.h"

using namespace thor::time;

TEST(time_util, initial)
{
    seconds now_s = seconds_now();
    milliseconds now_ms = milliseconds_now();
    microseconds now_us = microseconds_now();
    nanoseconds now_ns = nanoseconds_now();
    thor::system::sleep(1000);
    seconds later_s = seconds_now();
    milliseconds later_ms = milliseconds_now();
    microseconds later_us = microseconds_now();
    nanoseconds later_ns = nanoseconds_now();
    EXPECT_TRUE(later_s == seconds_adjust(now_s, 1)) << "Elapsed (sec): " << seconds_diff(now_s, later_s);
    EXPECT_TRUE(later_ms > milliseconds_adjust(now_ms, 950) &&
                later_ms < milliseconds_adjust(now_ms, 1050)) << "Elapsed (msec): " << milliseconds_diff(now_ms, later_ms);
    EXPECT_TRUE(later_us > microseconds(now_us.cvalue() + 950000) &&
                later_us < microseconds(now_us.cvalue() + 1050000)) << "Elapsed (usec): " << microseconds_diff(now_us, later_us);
    EXPECT_TRUE(later_ns > nanoseconds(now_ns.cvalue() + 950000000) &&
                later_ns < nanoseconds(now_ns.cvalue() + 1050000000)) << "Elapsed (nsec): " << nanoseconds_diff(now_ns, later_ns);
}