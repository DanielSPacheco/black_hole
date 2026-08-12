#pragma once

namespace black_hole::render {
class Camera;
}

namespace black_hole::simulation {
class SimulationState;
}

namespace black_hole::ui {

class Overlay {
public:
    void draw(const simulation::SimulationState& simulation,
              const render::Camera& camera,
              double fps);

private:
    double lastLogSeconds_ = -1.0;
};

}  // namespace black_hole::ui
