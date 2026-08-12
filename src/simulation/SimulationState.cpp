#include "simulation/SimulationState.hpp"

#include "core/AppConfig.hpp"

namespace black_hole::simulation {
namespace {

constexpr std::uint32_t kResetSeed = 0xB10C0DEu;

}  // namespace

SimulationState::SimulationState() {
    reset();
}

void SimulationState::reset() {
    blackHole_ = BlackHole{};
    particleSystem_.reset(kResetSeed);
    spaceTimeGrid_.rebuild(blackHole_);
    paused_ = false;
    gravityEnabled_ = true;
    elapsedSeconds_ = 0.0;
    viewMode_ = ViewMode::SpaceTime;
}

void SimulationState::updateFixedStep() {
    if (paused_) {
        return;
    }

    particleSystem_.update(config::kFixedStepSeconds, blackHole_, gravityEnabled_);
    elapsedSeconds_ += config::kFixedStepSeconds;
}

void SimulationState::setViewMode(ViewMode mode) {
    viewMode_ = mode;
}

ViewMode SimulationState::viewMode() const {
    return viewMode_;
}

void SimulationState::setPaused(bool paused) {
    paused_ = paused;
}

void SimulationState::togglePaused() {
    paused_ = !paused_;
}

bool SimulationState::paused() const {
    return paused_;
}

void SimulationState::setGravityEnabled(bool gravityEnabled) {
    gravityEnabled_ = gravityEnabled;
}

void SimulationState::toggleGravityEnabled() {
    gravityEnabled_ = !gravityEnabled_;
}

bool SimulationState::gravityEnabled() const {
    return gravityEnabled_;
}

double SimulationState::elapsedSeconds() const {
    return elapsedSeconds_;
}

const BlackHole& SimulationState::blackHole() const {
    return blackHole_;
}

const ParticleSystem& SimulationState::particleSystem() const {
    return particleSystem_;
}

const SpaceTimeGrid& SimulationState::spaceTimeGrid() const {
    return spaceTimeGrid_;
}

}  // namespace black_hole::simulation
