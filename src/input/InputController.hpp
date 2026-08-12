#pragma once

struct GLFWwindow;

namespace black_hole::render {
class Camera;
}

namespace black_hole::simulation {
class SimulationState;
}

namespace black_hole::input {

class InputController {
public:
    void attach(GLFWwindow* window);
    void process(simulation::SimulationState& simulation, render::Camera& camera);

private:
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int modifiers);
    static void cursorPositionCallback(GLFWwindow* window, double x, double y);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int modifiers);
    static void scrollCallback(GLFWwindow* window, double xOffset, double yOffset);

    void handleKey(int key, int action);
    void handleCursorPosition(double x, double y);
    void handleMouseButton(int button, int action);
    void handleScroll(double yOffset);

    GLFWwindow* window_ = nullptr;
    bool zoomInPressed_ = false;
    bool zoomOutPressed_ = false;
    bool leftButtonPressed_ = false;
    bool hasCursorPosition_ = false;
    double cursorX_ = 0.0;
    double cursorY_ = 0.0;
    float pendingOrbitX_ = 0.0F;
    float pendingOrbitY_ = 0.0F;
    float pendingZoom_ = 0.0F;
    bool resetRequested_ = false;
    bool pauseToggleRequested_ = false;
    bool gravityToggleRequested_ = false;
    int requestedViewMode_ = 0;
};

}  // namespace black_hole::input
