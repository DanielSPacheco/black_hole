#pragma once

#include "render/ShaderProgram.hpp"

struct GLFWwindow;

namespace black_hole::render {
class Camera;
}

namespace black_hole::simulation {
class SimulationState;
}

namespace black_hole::render {

class Renderer {
public:
    Renderer() = default;
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool initialize(GLFWwindow* window);
    void resize(int width, int height);
    void render(const simulation::SimulationState& state, const Camera& camera);
    void renderSpaceTime(const simulation::SimulationState& state, const Camera& camera);
    void renderAccretionDisk(const simulation::SimulationState& state, const Camera& camera);
    void renderLensing(const simulation::SimulationState& state, const Camera& camera);
    void shutdown();

private:
    GLFWwindow* window_ = nullptr;
    unsigned int fullscreenVao_ = 0;
    unsigned int fullscreenVbo_ = 0;
    unsigned int geometryVao_ = 0;
    unsigned int geometryVbo_ = 0;
    unsigned int spaceTimeGridEbo_ = 0;
    int spaceTimeGridEboResolution_ = 0;
    unsigned int spaceTimeGridEboIndexCount_ = 0;
    ShaderProgram fullscreenProgram_;
    ShaderProgram spaceTimeProgram_;
    ShaderProgram diskProgram_;
    ShaderProgram horizonProgram_;
    ShaderProgram lensingProgram_;
    int width_ = 1;
    int height_ = 1;
    bool initialized_ = false;
};

}  // namespace black_hole::render
