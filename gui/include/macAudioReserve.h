#pragma once

#include <algorithm>
#include <cmath>

namespace p5m::audio {

// A short burst can be absorbed, unlike a long outage. Round upward to
// the same 2.5 ms steps used when giving latency back.
inline double afterUnderrun(double target, double gap)
{
    if (gap > target + 30.0) return target;
    const double needed = std::ceil((gap + 2.5) / 2.5) * 2.5;
    return std::min(80.0, std::max(target + 5.0, needed));
}

// Require three *new* clean windows for each reduction. Don't cut
// below the packet spacing we still see on this connection.
inline double afterWindow(double target, double block, double gap, bool spare, unsigned &clean)
{
    const double next = target - 2.5;
    if (!spare || next < std::max(block, gap + 2.5)) {
        clean = 0;
        return target;
    }
    if (++clean < 3) return target;
    clean = 0;
    return next;
}
}
