#include "simulation/ParticleSystem.hpp"

#include "core/AppConfig.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <random>

namespace black_hole::simulation {
namespace {

constexpr double kTwoPi = 6.28318530717958647692;
constexpr double kInnerOrbitMultiplier = 1.25;
constexpr double kOuterOrbitMultiplier = 10.0;
constexpr double kMaximumOrbitalSpeedFraction = 0.25;
constexpr double kMaximumUpdateSeconds = 0.25;

double orbitalSpeed(const BlackHole& hole, double radius) {
    const double safeRadius = std::max(radius, hole.schwarzschildRadius());
    const double newtonianSpeed = std::sqrt(config::kGravitationalConstant * hole.mass() / safeRadius);
    return std::min(newtonianSpeed, config::kSpeedOfLight * kMaximumOrbitalSpeedFraction);
}

bool finitePositive(double value) {
    return std::isfinite(value) && value > 0.0;
}

}  // namespace

ParticleSystem::ParticleSystem(std::size_t particleCount)
    : particleCount_(std::min<std::size_t>(particleCount, static_cast<std::size_t>(config::kMaxParticles))) {}

void ParticleSystem::reset(std::uint32_t seed) {
    std::mt19937 generator(seed);
    std::uniform_real_distribution<double> phaseDistribution(0.0, kTwoPi);
    std::uniform_real_distribution<double> orbitDistribution(kInnerOrbitMultiplier, kOuterOrbitMultiplier);
    std::uniform_real_distribution<double> verticalDistribution(-0.035, 0.035);

    particles_.clear();
    orbitMultipliers_.clear();
    phases_.clear();
    verticalOffsets_.clear();
    particles_.reserve(particleCount_);
    orbitMultipliers_.reserve(particleCount_);
    phases_.reserve(particleCount_);
    verticalOffsets_.reserve(particleCount_);

    const BlackHole defaultHole;
    const double horizon = defaultHole.schwarzschildRadius();
    for (std::size_t index = 0; index < particleCount_; ++index) {
        const double multiplier = orbitDistribution(generator);
        const double phase = phaseDistribution(generator);
        const double verticalOffset = verticalDistribution(generator);
        const double radius = multiplier * horizon;
        const double speed = orbitalSpeed(defaultHole, radius);

        particles_.push_back({
            {radius * std::cos(phase), verticalOffset * horizon, radius * std::sin(phase)},
            {-speed * std::sin(phase), 0.0, speed * std::cos(phase)},
            radius,
            2500.0 + (9500.0 / multiplier),
            0.35 + (1.0 / multiplier),
        });
        orbitMultipliers_.push_back(multiplier);
        phases_.push_back(phase);
        verticalOffsets_.push_back(verticalOffset);
    }
}

void ParticleSystem::update(double dt, const BlackHole& hole, bool gravityEnabled) {
    if (!gravityEnabled || !finitePositive(dt)) {
        return;
    }

    const double safeDt = std::min(dt, kMaximumUpdateSeconds);
    const double horizon = hole.schwarzschildRadius();
    const Vector3& center = hole.position();
    for (std::size_t index = 0; index < particles_.size(); ++index) {
        const double radius = std::max(horizon, orbitMultipliers_[index] * horizon);
        const double speed = orbitalSpeed(hole, radius);
        const double angularVelocity = speed / radius;

        phases_[index] = std::fmod(phases_[index] + angularVelocity * safeDt, kTwoPi);
        if (phases_[index] < 0.0 || !std::isfinite(phases_[index])) {
            phases_[index] = 0.0;
        }

        const double phase = phases_[index];
        Particle& particle = particles_[index];
        particle.position = {
            center.x + radius * std::cos(phase),
            center.y + verticalOffsets_[index] * horizon,
            center.z + radius * std::sin(phase),
        };
        particle.velocity = {-speed * std::sin(phase), 0.0, speed * std::cos(phase)};
        particle.radius = radius;
    }
}

const std::vector<Particle>& ParticleSystem::particles() const {
    return particles_;
}

}  // namespace black_hole::simulation
