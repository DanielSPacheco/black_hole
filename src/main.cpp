#include "core/FixedClock.hpp"
#include "input/InputController.hpp"
#include "render/Camera.hpp"
#include "render/Renderer.hpp"
#include "simulation/SimulationState.hpp"
#include "ui/Overlay.hpp"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>

namespace {

black_hole::render::Renderer* gRenderer = nullptr;

void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    if (gRenderer != nullptr) {
        gRenderer->resize(width, height);
    }
}

}  // namespace

int main() {
    if (glfwInit() != GLFW_TRUE) {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Black Hole Simulation", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Failed to create an OpenGL 4.1 window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    const GLenum glewStatus = glewInit();
    glGetError();  // GLEW may leave a harmless core-profile error during setup.
    if (glewStatus != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW: "
                  << reinterpret_cast<const char*>(glewGetErrorString(glewStatus))
                  << '\n';
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    std::clog << "OpenGL vendor: "
              << reinterpret_cast<const char*>(glGetString(GL_VENDOR)) << '\n'
              << "OpenGL renderer: "
              << reinterpret_cast<const char*>(glGetString(GL_RENDERER)) << '\n'
              << "OpenGL version: "
              << reinterpret_cast<const char*>(glGetString(GL_VERSION)) << '\n';

    black_hole::simulation::SimulationState simulation;
    const auto horizonRadius =
        static_cast<float>(simulation.blackHole().schwarzschildRadius());
    black_hole::render::Camera camera(horizonRadius, 40.0F * horizonRadius);
    black_hole::input::InputController input;
    black_hole::render::Renderer renderer;
    black_hole::ui::Overlay overlay;

    gRenderer = &renderer;
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    input.attach(window);

    if (!renderer.initialize(window)) {
        std::cerr << "Failed to initialize renderer\n";
        gRenderer = nullptr;
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    int framebufferWidth = 1;
    int framebufferHeight = 1;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    renderer.resize(framebufferWidth, framebufferHeight);

    black_hole::core::FixedClock fixedClock;
    double previousTime = glfwGetTime();
    while (glfwWindowShouldClose(window) == GLFW_FALSE) {
        glfwPollEvents();

        const double currentTime = glfwGetTime();
        const double frameSeconds = currentTime - previousTime;
        previousTime = currentTime;
        fixedClock.advance(frameSeconds);

        input.process(simulation, camera);
        for (int step = fixedClock.consumeSteps(); step > 0; --step) {
            simulation.updateFixedStep();
        }

        renderer.render(simulation, camera);
        const double fps = frameSeconds > 0.0 ? 1.0 / frameSeconds : 0.0;
        overlay.draw(simulation, camera, fps);
        glfwSwapBuffers(window);
    }

    renderer.shutdown();
    gRenderer = nullptr;
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
