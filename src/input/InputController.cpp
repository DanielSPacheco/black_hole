#include "input/InputController.hpp"

#include "render/Camera.hpp"
#include "simulation/SimulationState.hpp"

#include <GLFW/glfw3.h>

#include <cmath>

namespace black_hole::input {
namespace {

constexpr float kKeyboardZoomAmount = 0.25F;
constexpr float kScrollZoomAmount = 0.1F;

InputController* controllerFor(GLFWwindow* window) {
    return static_cast<InputController*>(glfwGetWindowUserPointer(window));
}

}  // namespace

void InputController::attach(GLFWwindow* window) {
    window_ = window;
    if (window_ == nullptr) {
        return;
    }

    glfwSetWindowUserPointer(window_, this);
    glfwSetKeyCallback(window_, keyCallback);
    glfwSetCursorPosCallback(window_, cursorPositionCallback);
    glfwSetMouseButtonCallback(window_, mouseButtonCallback);
    glfwSetScrollCallback(window_, scrollCallback);
}

void InputController::process(simulation::SimulationState& simulation, render::Camera& camera) {
    if (resetRequested_) {
        simulation.reset();
        resetRequested_ = false;
    }
    if (pauseToggleRequested_) {
        simulation.togglePaused();
        pauseToggleRequested_ = false;
    }
    if (gravityToggleRequested_) {
        simulation.toggleGravityEnabled();
        gravityToggleRequested_ = false;
    }

    switch (requestedViewMode_) {
        case 1:
            simulation.setViewMode(simulation::ViewMode::SpaceTime);
            break;
        case 2:
            simulation.setViewMode(simulation::ViewMode::AccretionDisk);
            break;
        case 3:
            simulation.setViewMode(simulation::ViewMode::Lensing);
            break;
        default:
            break;
    }
    requestedViewMode_ = 0;

    const float keyboardZoom = (zoomInPressed_ ? kKeyboardZoomAmount : 0.0F) -
                               (zoomOutPressed_ ? kKeyboardZoomAmount : 0.0F);
    camera.orbit(pendingOrbitX_, pendingOrbitY_);
    camera.zoom(keyboardZoom + pendingZoom_);
    pendingOrbitX_ = 0.0F;
    pendingOrbitY_ = 0.0F;
    pendingZoom_ = 0.0F;
}

void InputController::keyCallback(GLFWwindow* window, int key, int, int action, int) {
    if (InputController* controller = controllerFor(window)) {
        controller->handleKey(key, action);
    }
}

void InputController::cursorPositionCallback(GLFWwindow* window, double x, double y) {
    if (InputController* controller = controllerFor(window)) {
        controller->handleCursorPosition(x, y);
    }
}

void InputController::mouseButtonCallback(GLFWwindow* window, int button, int action, int) {
    if (InputController* controller = controllerFor(window)) {
        controller->handleMouseButton(button, action);
    }
}

void InputController::scrollCallback(GLFWwindow* window, double, double yOffset) {
    if (InputController* controller = controllerFor(window)) {
        controller->handleScroll(yOffset);
    }
}

void InputController::handleKey(int key, int action) {
    const bool pressed = action == GLFW_PRESS || action == GLFW_REPEAT;
    const bool released = action == GLFW_RELEASE;

    if (key == GLFW_KEY_W) {
        zoomInPressed_ = pressed ? true : (released ? false : zoomInPressed_);
        return;
    }
    if (key == GLFW_KEY_S) {
        zoomOutPressed_ = pressed ? true : (released ? false : zoomOutPressed_);
        return;
    }
    if (!pressed || action == GLFW_REPEAT) {
        return;
    }

    switch (key) {
        case GLFW_KEY_1:
            requestedViewMode_ = 1;
            break;
        case GLFW_KEY_2:
            requestedViewMode_ = 2;
            break;
        case GLFW_KEY_3:
            requestedViewMode_ = 3;
            break;
        case GLFW_KEY_R:
            resetRequested_ = true;
            break;
        case GLFW_KEY_SPACE:
            pauseToggleRequested_ = true;
            break;
        case GLFW_KEY_G:
            gravityToggleRequested_ = true;
            break;
        case GLFW_KEY_ESCAPE:
            if (window_ != nullptr) {
                glfwSetWindowShouldClose(window_, GLFW_TRUE);
            }
            break;
        default:
            break;
    }
}

void InputController::handleCursorPosition(double x, double y) {
    if (!std::isfinite(x) || !std::isfinite(y)) {
        return;
    }

    if (hasCursorPosition_ && leftButtonPressed_) {
        pendingOrbitX_ += static_cast<float>(x - cursorX_);
        pendingOrbitY_ += static_cast<float>(y - cursorY_);
    }
    cursorX_ = x;
    cursorY_ = y;
    hasCursorPosition_ = true;
}

void InputController::handleMouseButton(int button, int action) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        leftButtonPressed_ = action != GLFW_RELEASE;
    }
}

void InputController::handleScroll(double yOffset) {
    if (std::isfinite(yOffset)) {
        pendingZoom_ += static_cast<float>(yOffset) * kScrollZoomAmount;
    }
}

}  // namespace black_hole::input
