#pragma once

#include "simulation/BlackHole.hpp"
#include "simulation/ParticleSystem.hpp"
#include "simulation/SpaceTimeGrid.hpp"

namespace black_hole::simulation {

enum class ViewMode { SpaceTime, AccretionDisk, Lensing };

class SimulationState {
public:
    SimulationState();

    void reset();
    void updateFixedStep();
    void setViewMode(ViewMode mode);
    ViewMode viewMode() const;

    void setPaused(bool paused);
    void togglePaused();
    bool paused() const;
    void setGravityEnabled(bool gravityEnabled);
    void toggleGravityEnabled();
    bool gravityEnabled() const;
    double elapsedSeconds() const;

    const BlackHole& blackHole() const;
    const ParticleSystem& particleSystem() const;
    const SpaceTimeGrid& spaceTimeGrid() const;

private:
    BlackHole blackHole_;
    ParticleSystem particleSystem_;
    SpaceTimeGrid spaceTimeGrid_;
    bool paused_ = false;
    bool gravityEnabled_ = true;
    double elapsedSeconds_ = 0.0;
    ViewMode viewMode_ = ViewMode::SpaceTime;
};

}  // namespace black_hole::simulation
