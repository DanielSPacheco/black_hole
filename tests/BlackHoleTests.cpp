#include "core/AppConfig.hpp"
#include "core/FixedClock.hpp"
#include "simulation/BlackHole.hpp"
#include "simulation/ParticleSystem.hpp"
#include "simulation/SimulationState.hpp"
#include "simulation/SpaceTimeGrid.hpp"

#include <cmath>
#include <iostream>
#include <limits>

namespace {

bool check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        return false;
    }
    return true;
}

bool approximatelyEqual(double actual, double expected, double relativeTolerance) {
    const double scale = std::max(std::abs(actual), std::abs(expected));
    return std::abs(actual - expected) <= relativeTolerance * scale;
}

bool finite(const black_hole::simulation::Vector3& value) {
    return std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z);
}

bool sameVector(const black_hole::simulation::Vector3& left,
                const black_hole::simulation::Vector3& right) {
    return left.x == right.x && left.y == right.y && left.z == right.z;
}

bool sameParticle(const black_hole::simulation::Particle& left,
                  const black_hole::simulation::Particle& right) {
    return sameVector(left.position, right.position) && sameVector(left.velocity, right.velocity) &&
           left.radius == right.radius && left.temperature == right.temperature &&
           left.brightness == right.brightness;
}

bool sameGridVertex(const black_hole::simulation::GridVertex& left,
                    const black_hole::simulation::GridVertex& right) {
    return sameVector(left.position, right.position) && left.normalizedRadius == right.normalizedRadius;
}

}  // namespace

int main() {
    using namespace black_hole::config;
    using black_hole::core::FixedClock;
    using black_hole::simulation::BlackHole;
    using black_hole::simulation::ParticleSystem;
    using black_hole::simulation::SimulationState;
    using black_hole::simulation::SpaceTimeGrid;
    using black_hole::simulation::Vector3;
    using black_hole::simulation::ViewMode;

    bool passed = true;
    passed = check(kSpeedOfLight > 0.0, "speed of light must be positive") && passed;
    passed = check(kGravitationalConstant > 0.0, "gravitational constant must be positive") && passed;
    passed = check(kFixedStepSeconds < 1.0 / 60.0, "fixed step must be smaller than 1/60 second") && passed;
    passed = check(kMaxParticles == 4096, "maximum particle count must be 4096") && passed;

    FixedClock fixedClock;
    fixedClock.advance(1.0 / 60.0);
    passed = check(fixedClock.consumeSteps() == 2,
                   "a 1/60-second frame must provide two 1/120-second simulation steps") &&
             passed;
    passed = check(fixedClock.consumeSteps() == 0,
                   "consuming fixed steps must remove whole steps from the accumulator") &&
             passed;
    passed = check(approximatelyEqual(fixedClock.interpolation(), 0.0, 1.0e-12),
                   "an exact fixed-step frame must leave no interpolation fraction") &&
             passed;

    fixedClock.advance(1.0);
    passed = check(fixedClock.consumeSteps() == 30,
                   "a long frame must be capped at 0.25 seconds instead of accumulating indefinitely") &&
             passed;
    passed = check(approximatelyEqual(fixedClock.interpolation(), 0.0, 1.0e-12),
                   "a capped frame containing whole steps must leave no interpolation fraction") &&
             passed;

    const BlackHole knownMassHole(Vector3{}, 1.0e30, 0.0);
    passed = check(
                 approximatelyEqual(knownMassHole.schwarzschildRadius(), 1485.2320538237, 1.0e-12),
                 "Schwarzschild radius must equal 2GM/c^2 for a known mass") &&
             passed;
    passed = check(std::isfinite(knownMassHole.normalizedRadius(0.0)),
                   "normalized radius at zero distance must remain finite") &&
             passed;
    passed = check(knownMassHole.normalizedRadius(0.0) == 1.0,
                   "normalized radius must clamp zero distance at the horizon") &&
             passed;

    const BlackHole extremeMassHole(Vector3{}, std::numeric_limits<double>::max(), 0.0);
    passed = check(std::isfinite(extremeMassHole.schwarzschildRadius()) &&
                       extremeMassHole.schwarzschildRadius() > 0.0,
                   "Schwarzschild radius must remain finite for an extreme finite mass") &&
             passed;

    ParticleSystem firstSystem(16);
    ParticleSystem secondSystem(16);
    firstSystem.reset(0xC0FFEEu);
    secondSystem.reset(0xC0FFEEu);
    passed = check(!firstSystem.particles().empty(), "particle reset must populate the disk") && passed;
    passed = check(sameVector(firstSystem.particles().front().position,
                              secondSystem.particles().front().position),
                   "the same seed must reproduce the first particle position") &&
             passed;
    passed = check(sameVector(firstSystem.particles().back().position,
                              secondSystem.particles().back().position),
                   "the same seed must reproduce particle positions across the disk") &&
             passed;

    ParticleSystem stableOrbitSystem(16);
    stableOrbitSystem.reset(0xABCD1234u);
    const BlackHole defaultHole;
    const double initialOrbitRadius = std::hypot(stableOrbitSystem.particles().front().position.x,
                                                 stableOrbitSystem.particles().front().position.z);
    for (int step = 0; step < 480; ++step) {
        stableOrbitSystem.update(kFixedStepSeconds, defaultHole, true);
    }
    const auto& stableParticle = stableOrbitSystem.particles().front();
    const double updatedOrbitRadius = std::hypot(stableParticle.position.x, stableParticle.position.z);
    passed = check(approximatelyEqual(updatedOrbitRadius, initialOrbitRadius, 1.0e-12),
                   "a circular particle orbit must retain its radial distance") &&
             passed;

    const double horizon = knownMassHole.schwarzschildRadius();
    for (int step = 0; step < 240; ++step) {
        firstSystem.update(kFixedStepSeconds, knownMassHole, true);
    }
    for (const auto& particle : firstSystem.particles()) {
        const double planarDistance = std::hypot(particle.position.x, particle.position.z);
        passed = check(finite(particle.position) && finite(particle.velocity),
                       "orbital updates must keep particle state finite") &&
                 passed;
        passed = check(planarDistance >= horizon,
                       "orbital updates must not move particles inside the horizon") &&
                 passed;
    }

    const double largestFinite = std::numeric_limits<double>::max();
    const BlackHole extremeInputHole(Vector3{largestFinite, largestFinite, largestFinite}, largestFinite, 0.0);
    ParticleSystem extremeInputParticles(16);
    extremeInputParticles.reset(0x12345678u);
    extremeInputParticles.update(kFixedStepSeconds, extremeInputHole, true);
    for (const auto& particle : extremeInputParticles.particles()) {
        passed = check(finite(particle.position) && finite(particle.velocity) &&
                           std::isfinite(particle.radius),
                       "extreme finite inputs must not produce non-finite particle state") &&
                 passed;
    }

    ParticleSystem boundedStepSystem(1);
    ParticleSystem referenceStepSystem(1);
    boundedStepSystem.reset(0xCAFEBABEu);
    referenceStepSystem.reset(0xCAFEBABEu);
    boundedStepSystem.update(largestFinite, defaultHole, true);
    referenceStepSystem.update(0.25, defaultHole, true);
    passed = check(sameParticle(boundedStepSystem.particles().front(), referenceStepSystem.particles().front()),
                   "an extreme finite particle delta must be capped instead of overflowing the orbit phase") &&
             passed;

    SpaceTimeGrid grid(9, 6.0);
    grid.rebuild(knownMassHole);
    passed = check(grid.vertices().size() == 81, "grid rebuild must produce a square vertex grid") && passed;
    for (const auto& vertex : grid.vertices()) {
        passed = check(finite(vertex.position), "grid deformation must remain finite") && passed;
    }
    const auto& centerVertex = grid.vertices().at(40);
    const auto& cornerVertex = grid.vertices().front();
    passed = check(centerVertex.position.y < cornerVertex.position.y,
                   "grid deformation must deepen toward the event horizon") &&
             passed;

    SpaceTimeGrid extremeInputGrid(9, 12.0);
    extremeInputGrid.rebuild(extremeInputHole);
    for (const auto& vertex : extremeInputGrid.vertices()) {
        passed = check(finite(vertex.position) && std::isfinite(vertex.normalizedRadius),
                       "extreme finite inputs must not produce non-finite grid vertices") &&
                 passed;
    }

    SpaceTimeGrid extremeScaleGrid(9, largestFinite);
    extremeScaleGrid.rebuild(knownMassHole);
    for (const auto& vertex : extremeScaleGrid.vertices()) {
        passed = check(finite(vertex.position) && std::isfinite(vertex.normalizedRadius),
                       "an extreme finite grid scale must be limited to finite vertices") &&
                 passed;
    }

    SimulationState state;
    state.setViewMode(ViewMode::Lensing);
    passed = check(state.viewMode() == ViewMode::Lensing, "simulation state must retain the selected view mode") &&
             passed;
    state.reset();
    passed = check(state.viewMode() == ViewMode::SpaceTime, "reset must restore the default view mode") && passed;
    passed = check(state.elapsedSeconds() == 0.0, "reset must clear elapsed simulation time") && passed;
    state.togglePaused();
    passed = check(state.paused(), "pause command must invert the paused state") && passed;
    state.toggleGravityEnabled();
    passed = check(!state.gravityEnabled(), "gravity command must invert the gravity state") && passed;

    SimulationState resetReference;
    state.setPaused(true);
    state.setGravityEnabled(false);
    state.setViewMode(ViewMode::AccretionDisk);
    state.updateFixedStep();
    state.reset();
    passed = check(!state.paused(), "reset must clear the paused state") && passed;
    passed = check(state.gravityEnabled(), "reset must restore gravity") && passed;
    passed = check(state.particleSystem().particles().size() == resetReference.particleSystem().particles().size(),
                   "reset must restore the particle count") &&
             passed;
    for (std::size_t index = 0; index < state.particleSystem().particles().size(); ++index) {
        passed = check(sameParticle(state.particleSystem().particles().at(index),
                                    resetReference.particleSystem().particles().at(index)),
                       "reset must restore deterministic particle state") &&
                 passed;
    }
    passed = check(state.spaceTimeGrid().vertices().size() == resetReference.spaceTimeGrid().vertices().size(),
                   "reset must restore the grid size") &&
             passed;
    for (std::size_t index = 0; index < state.spaceTimeGrid().vertices().size(); ++index) {
        passed = check(sameGridVertex(state.spaceTimeGrid().vertices().at(index),
                                      resetReference.spaceTimeGrid().vertices().at(index)),
                       "reset must restore deterministic grid state") &&
                 passed;
    }

    if (passed) {
        std::cout << "All BlackHoleTests checks passed\n";
    }
    return passed ? 0 : 1;
}
