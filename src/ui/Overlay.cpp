#include "ui/Overlay.hpp"

#include "render/Camera.hpp"
#include "simulation/SimulationState.hpp"

#include <iomanip>
#include <iostream>

namespace black_hole::ui {
namespace {

const char* viewModeName(simulation::ViewMode mode) {
    switch (mode) {
    case simulation::ViewMode::SpaceTime:
        return "space-time";
    case simulation::ViewMode::AccretionDisk:
        return "accretion-disk";
    case simulation::ViewMode::Lensing:
        return "lensing";
    }
    return "unknown";
}

}  // namespace

void Overlay::draw(const simulation::SimulationState& simulation,
                   const render::Camera& camera,
                   double fps) {
    (void)camera;

    // There is no text renderer in the current application layer. Keep the
    // overlay useful as a lightweight diagnostic without producing one line
    // of log output per rendered frame.
    const double elapsed = simulation.elapsedSeconds();
    if (lastLogSeconds_ >= 0.0 && elapsed - lastLogSeconds_ < 1.0) {
        return;
    }
    lastLogSeconds_ = elapsed;

    std::clog << std::fixed << std::setprecision(1)
              << "[overlay] mode=" << viewModeName(simulation.viewMode())
              << " state=" << (simulation.paused() ? "paused" : "running")
              << " fps=" << fps
              << " mass_1e30kg=" << simulation.blackHole().mass() / 1.0e30
              << " schwarzschild_radius="
              << simulation.blackHole().schwarzschildRadius()
              << " controls=[1/2/3 view, space pause, G gravity, R reset, "
                 "W/S zoom, drag orbit, scroll zoom, Esc quit]"
              << '\n';
}

}  // namespace black_hole::ui
