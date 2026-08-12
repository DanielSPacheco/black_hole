#include "simulation/BlackHole.hpp"

#include "core/AppConfig.hpp"

#include <algorithm>
#include <cmath>

namespace black_hole::simulation {
namespace {

constexpr double kDefaultMass = 8.0e30;
constexpr double kMinimumMass = 1.0;

double finiteOr(double value, double fallback) {
    return std::isfinite(value) ? value : fallback;
}

}  // namespace

BlackHole::BlackHole() : BlackHole(Vector3{}, kDefaultMass, 0.0) {}

BlackHole::BlackHole(Vector3 position, double mass, double spinFactor)
    : position_{finiteOr(position.x, 0.0), finiteOr(position.y, 0.0), finiteOr(position.z, 0.0)},
      mass_(std::max(kMinimumMass, finiteOr(mass, kDefaultMass))),
      spinFactor_(std::clamp(finiteOr(spinFactor, 0.0), -1.0, 1.0)) {}

const Vector3& BlackHole::position() const {
    return position_;
}

double BlackHole::mass() const {
    return mass_;
}

double BlackHole::spinFactor() const {
    return spinFactor_;
}

double BlackHole::schwarzschildRadius() const {
    const double lightSpeedSquared = config::kSpeedOfLight * config::kSpeedOfLight;
    return (2.0 * config::kGravitationalConstant * mass_) / lightSpeedSquared;
}

double BlackHole::normalizedRadius(double distance) const {
    const double horizon = schwarzschildRadius();
    const double safeDistance = std::max(horizon, std::abs(finiteOr(distance, horizon)));
    return safeDistance / horizon;
}

}  // namespace black_hole::simulation
