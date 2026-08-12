#include "core/AppConfig.hpp"
#include "core/FixedClock.hpp"

#include <cassert>
#include <cmath>
#include <limits>

namespace {

constexpr double kTolerance = 1.0e-12;

bool approximatelyEqual(double left, double right) {
    return std::abs(left - right) <= kTolerance;
}

}  // namespace

int main() {
    black_hole::core::FixedClock clock;

    clock.advance(1.0 / 60.0);
    assert(clock.consumeSteps() == 2);
    assert(approximatelyEqual(clock.interpolation(), 0.0));

    clock.advance(1.5 * black_hole::config::kFixedStepSeconds);
    assert(clock.consumeSteps() == 1);
    assert(approximatelyEqual(clock.interpolation(), 0.5));

    clock.advance(1.0);
    assert(clock.consumeSteps() == 30);
    assert(approximatelyEqual(clock.interpolation(), 0.5));

    clock.advance(std::numeric_limits<double>::quiet_NaN());
    clock.advance(-1.0);
    assert(clock.consumeSteps() == 0);
    assert(std::isfinite(clock.interpolation()));

    return 0;
}
