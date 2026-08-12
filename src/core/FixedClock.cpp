#include "core/FixedClock.hpp"

#include "core/AppConfig.hpp"

#include <algorithm>
#include <cmath>

namespace black_hole::core {

void FixedClock::advance(double frameSeconds) {
    if (!std::isfinite(frameSeconds) || frameSeconds <= 0.0) {
        return;
    }

    accumulatorSeconds_ += std::min(frameSeconds, kMaximumFrameSeconds);
}

int FixedClock::consumeSteps() {
    const int steps = static_cast<int>(accumulatorSeconds_ / config::kFixedStepSeconds);
    accumulatorSeconds_ -= static_cast<double>(steps) * config::kFixedStepSeconds;
    if (std::abs(accumulatorSeconds_) < config::kFixedStepSeconds * 1.0e-12) {
        accumulatorSeconds_ = 0.0;
    }
    return steps;
}

double FixedClock::interpolation() const {
    return std::clamp(accumulatorSeconds_ / config::kFixedStepSeconds, 0.0, 1.0);
}

}  // namespace black_hole::core
