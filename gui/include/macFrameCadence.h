#pragma once
#include <cmath>
#include <cstdint>

namespace p5m::display {

// Only predict after a stable pattern of originals and copies.
// Require a longer run for 60 to avoid switching on every few frames
// when the source oscillates between 50 and 57 fps.
class FrameCadence {
    unsigned history = 0, count = 0;
    std::int64_t previous = 0;
public:
    void observe(bool copy, std::int64_t pts, std::int64_t duration)
    {
        const double delta = double(pts) - double(previous);
        if (count && (delta < 0.75 * duration || delta > 1.25 * duration))
            count = history = 0;
        previous = pts;
        history = ((history << 1) | unsigned(copy)) & 0xffff;
        if (count < 16) ++count;
    }
    bool replaceCopy() const
    {
        if (count >= 6 && (history & 63) == 0b010101) return true;
        // A steady 20 fps game sends two copies per original.
        const unsigned lastNine = history & 511;
        return count >= 9 && (lastNine == 0b011011011 || lastNine == 0b101101101);
    }
    bool fullRate() const { return count == 16 && history == 0; }
};

// PS5 copies are small and can finish arriving right after a large
// original. In immediate mode space predictions from that original,
// never from the last prediction (no accumulating delay). Zero requests
// ordinary immediate presentation. The next original is always immediate.
inline double predictionTarget(double submit, double originalSubmit,
                               double originalShown, double estimatedDelay,
                               double fps, unsigned slot)
{
    if (!(fps >= 59 && fps <= 61) || slot < 1 || slot > 2 ||
        !(originalSubmit > 0 && submit >= originalSubmit) ||
        !(estimatedDelay >= 0 && estimatedDelay < 1.0 / fps))
        return 0;
    const double period = 1.0 / fps;
    const double anchor = originalShown >= originalSubmit
        ? originalShown : originalSubmit + estimatedDelay;
    const double target = anchor + slot * period;
    // Do not carry a stalled original into the next pair.
    if (anchor - originalSubmit >= period ||
        target <= submit + estimatedDelay + 0.00025 ||
        target > submit + period + estimatedDelay)
        return 0;
    return target;
}

// A prediction is expendable. Never queue it behind a newer original,
// after a missed callback, or when ProMotion is actually running at 60.
struct HalfStep {
    std::uint64_t source = 0;
    double target = 0;
    bool due(std::uint64_t current, double nextTarget, double fps) const
    {
        const double step = (nextTarget - target) * fps;
        return source && current == source && std::isfinite(step)
            && step >= 0.35 && step <= 0.65;
    }
    static bool supported(double fps, double displayHz)
    {
        return fps >= 59 && fps <= 61 && std::abs(displayHz / fps - 2) < 0.04;
    }
};
}
