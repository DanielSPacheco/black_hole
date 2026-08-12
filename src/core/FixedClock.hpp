#pragma once

namespace black_hole::core {

class FixedClock {
public:
    static constexpr double kMaximumFrameSeconds = 0.25;

    void advance(double frameSeconds);
    int consumeSteps();
    double interpolation() const;

private:
    double accumulatorSeconds_ = 0.0;
};

}  // namespace black_hole::core
