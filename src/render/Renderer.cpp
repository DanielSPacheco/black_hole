#include "render/Renderer.hpp"

#include "render/Camera.hpp"
#include "simulation/SimulationState.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <vector>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

namespace black_hole::render {

namespace {
void resetTransientRenderState();
}  // namespace

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize(GLFWwindow* window) {
    shutdown();
    if (window == nullptr) {
        return false;
    }

    window_ = window;
    glGenVertexArrays(1, &fullscreenVao_);
    glGenBuffers(1, &fullscreenVbo_);
    glGenVertexArrays(1, &geometryVao_);
    glGenBuffers(1, &geometryVbo_);
    glBindVertexArray(fullscreenVao_);
    glBindBuffer(GL_ARRAY_BUFFER, fullscreenVbo_);
    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    if (!fullscreenProgram_.load(std::filesystem::path("shaders/fullscreen.vert"),
                                 std::filesystem::path("shaders/fullscreen.frag"))) {
        shutdown();
        return false;
    }
    if (!spaceTimeProgram_.load("shaders/space_time.vert", "shaders/space_time.frag") ||
        !diskProgram_.load("shaders/disk.vert", "shaders/disk.frag") ||
        !horizonProgram_.load("shaders/horizon.vert", "shaders/horizon.frag") ||
        !lensingProgram_.load("shaders/lensing.vert", "shaders/lensing.frag")) {
        shutdown();
        return false;
    }

    initialized_ = true;
    glEnable(GL_PROGRAM_POINT_SIZE);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glClearColor(0.006F, 0.002F, 0.012F, 1.0F);
    return true;
}

void Renderer::resize(int width, int height) {
    width_ = std::max(width, 1);
    height_ = std::max(height, 1);
    if (initialized_) {
        glViewport(0, 0, width_, height_);
    }
}

void Renderer::render(const simulation::SimulationState& state, const Camera& camera) {
    if (!initialized_) {
        return;
    }

    resetTransientRenderState();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    fullscreenProgram_.use();
    const GLuint program = fullscreenProgram_.id();
    const GLint timeLocation = glGetUniformLocation(program, "uTime");
    const GLint resolutionLocation = glGetUniformLocation(program, "uResolution");
    const GLint viewLocation = glGetUniformLocation(program, "uView");
    const GLint projectionLocation = glGetUniformLocation(program, "uProjection");
    if (timeLocation >= 0) {
        glUniform1f(timeLocation, static_cast<float>(state.elapsedSeconds()));
    }
    if (resolutionLocation >= 0) {
        glUniform2f(resolutionLocation, static_cast<float>(width_), static_cast<float>(height_));
    }
    if (viewLocation >= 0) {
        glUniformMatrix4fv(viewLocation, 1, GL_FALSE, glm::value_ptr(camera.viewMatrix()));
    }
    if (projectionLocation >= 0) {
        const float aspect = static_cast<float>(width_) / static_cast<float>(height_);
        glUniformMatrix4fv(projectionLocation, 1, GL_FALSE,
                           glm::value_ptr(camera.projectionMatrix(aspect)));
    }

    glBindVertexArray(fullscreenVao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glUseProgram(0);

    switch (state.viewMode()) {
    case simulation::ViewMode::SpaceTime:
        renderSpaceTime(state, camera);
        break;
    case simulation::ViewMode::AccretionDisk:
        renderAccretionDisk(state, camera);
        break;
    case simulation::ViewMode::Lensing:
        renderLensing(state, camera);
        break;
    }
}

namespace {

void resetTransientRenderState() {
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glBlendFunc(GL_ONE, GL_ZERO);
}

void setCameraUniforms(GLuint program, const Camera& camera, int width, int height) {
    const GLint view = glGetUniformLocation(program, "uView");
    const GLint projection = glGetUniformLocation(program, "uProjection");
    if (view >= 0) {
        glUniformMatrix4fv(view, 1, GL_FALSE, glm::value_ptr(camera.viewMatrix()));
    }
    if (projection >= 0) {
        const float aspect = static_cast<float>(width) / static_cast<float>(height);
        glUniformMatrix4fv(projection, 1, GL_FALSE,
                           glm::value_ptr(camera.projectionMatrix(aspect)));
    }
    const GLint resolution = glGetUniformLocation(program, "uResolution");
    if (resolution >= 0) {
        glUniform2f(resolution, static_cast<float>(width), static_cast<float>(height));
    }
}

}  // namespace

void Renderer::renderSpaceTime(const simulation::SimulationState& state, const Camera& camera) {
    const int resolution = state.spaceTimeGrid().resolution();

    std::vector<float> vertices;
    vertices.reserve(state.spaceTimeGrid().vertices().size() * 4);
    float throatX = 0.0F;
    float throatY = 0.0F;
    float throatZ = 0.0F;
    for (const auto& vertex : state.spaceTimeGrid().vertices()) {
        const auto x = static_cast<float>(vertex.position.x);
        const auto y = static_cast<float>(vertex.position.y);
        const auto z = static_cast<float>(vertex.position.z);
        if (y < throatY) {
            throatX = x;
            throatY = y;
            throatZ = z;
        }
        vertices.insert(vertices.end(), {x, y, z, static_cast<float>(vertex.normalizedRadius)});
    }

    if (spaceTimeGridEbo_ == 0) {
        glGenBuffers(1, &spaceTimeGridEbo_);
    }
    if (spaceTimeGridEboResolution_ != resolution) {
        std::vector<std::uint32_t> indices;
        indices.reserve(static_cast<std::size_t>(resolution) * (resolution - 1) * 4);
        for (int row = 0; row < resolution; ++row) {
            for (int column = 0; column + 1 < resolution; ++column) {
                const auto current = static_cast<std::uint32_t>(row * resolution + column);
                indices.push_back(current);
                indices.push_back(current + 1);
            }
        }
        for (int column = 0; column < resolution; ++column) {
            for (int row = 0; row + 1 < resolution; ++row) {
                const auto current = static_cast<std::uint32_t>(row * resolution + column);
                indices.push_back(current);
                indices.push_back(current + static_cast<std::uint32_t>(resolution));
            }
        }
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, spaceTimeGridEbo_);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     static_cast<GLsizeiptr>(indices.size() * sizeof(std::uint32_t)),
                     indices.data(), GL_STATIC_DRAW);
        spaceTimeGridEboResolution_ = resolution;
        spaceTimeGridEboIndexCount_ = static_cast<unsigned int>(indices.size());
    }

    glBindVertexArray(geometryVao_);
    glBindBuffer(GL_ARRAY_BUFFER, geometryVbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
                 vertices.data(), GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          reinterpret_cast<void*>(3 * sizeof(float)));
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, spaceTimeGridEbo_);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    spaceTimeProgram_.use();
    setCameraUniforms(spaceTimeProgram_.id(), camera, width_, height_);
    glDrawElements(GL_LINES, static_cast<GLsizei>(spaceTimeGridEboIndexCount_), GL_UNSIGNED_INT,
                   nullptr);
    glUseProgram(0);

    const float horizonVertex[] = {throatX, throatY, throatZ};
    glBindBuffer(GL_ARRAY_BUFFER, geometryVbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(horizonVertex), horizonVertex, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glDisable(GL_DEPTH_TEST);
    horizonProgram_.use();
    setCameraUniforms(horizonProgram_.id(), camera, width_, height_);
    const GLint horizonRadius = glGetUniformLocation(horizonProgram_.id(), "uHorizonRadius");
    if (horizonRadius >= 0) {
        glUniform1f(horizonRadius, static_cast<float>(state.blackHole().schwarzschildRadius()));
    }
    const GLint viewportHeight = glGetUniformLocation(horizonProgram_.id(), "uViewportHeight");
    if (viewportHeight >= 0) {
        glUniform1f(viewportHeight, static_cast<float>(height_));
    }
    glDrawArrays(GL_POINTS, 0, 1);
    glUseProgram(0);
    glBindVertexArray(0);
    resetTransientRenderState();
}

void Renderer::renderAccretionDisk(const simulation::SimulationState& state, const Camera& camera) {
    std::vector<float> vertices;
    vertices.reserve(state.particleSystem().particles().size() * 5);
    for (const auto& particle : state.particleSystem().particles()) {
        vertices.insert(vertices.end(), {static_cast<float>(particle.position.x),
                                         static_cast<float>(particle.position.y),
                                         static_cast<float>(particle.position.z),
                                         static_cast<float>(particle.temperature),
                                         static_cast<float>(particle.brightness)});
    }
    glBindVertexArray(geometryVao_);
    glBindBuffer(GL_ARRAY_BUFFER, geometryVbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
                 vertices.data(), GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                          reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                          reinterpret_cast<void*>(4 * sizeof(float)));
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    diskProgram_.use();
    setCameraUniforms(diskProgram_.id(), camera, width_, height_);
    const GLint time = glGetUniformLocation(diskProgram_.id(), "uTime");
    if (time >= 0) glUniform1f(time, static_cast<float>(state.elapsedSeconds()));
    const GLint horizon = glGetUniformLocation(diskProgram_.id(), "uHorizonRadius");
    if (horizon >= 0) {
        glUniform1f(horizon, static_cast<float>(state.blackHole().schwarzschildRadius()));
    }
    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(vertices.size() / 5));
    glUseProgram(0);

    const float horizonVertex[] = {0.0F, 0.0F, 0.0F};
    glBindBuffer(GL_ARRAY_BUFFER, geometryVbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(horizonVertex), horizonVertex, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    horizonProgram_.use();
    setCameraUniforms(horizonProgram_.id(), camera, width_, height_);
    const GLint horizonRadius = glGetUniformLocation(horizonProgram_.id(), "uHorizonRadius");
    if (horizonRadius >= 0) {
        glUniform1f(horizonRadius, static_cast<float>(state.blackHole().schwarzschildRadius()));
    }
    const GLint viewportHeight = glGetUniformLocation(horizonProgram_.id(), "uViewportHeight");
    if (viewportHeight >= 0) {
        glUniform1f(viewportHeight, static_cast<float>(height_));
    }
    glDrawArrays(GL_POINTS, 0, 1);
    glUseProgram(0);
    glBindVertexArray(0);
    resetTransientRenderState();
}

void Renderer::renderLensing(const simulation::SimulationState& state, const Camera& camera) {
    const float horizonRadius = static_cast<float>(state.blackHole().schwarzschildRadius());

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    lensingProgram_.use();
    setCameraUniforms(lensingProgram_.id(), camera, width_, height_);
    const GLint cameraPos = glGetUniformLocation(lensingProgram_.id(), "uCameraPos");
    if (cameraPos >= 0) {
        const glm::vec3 eye = camera.position();
        glUniform3f(cameraPos, eye.x, eye.y, eye.z);
    }
    const GLint horizon = glGetUniformLocation(lensingProgram_.id(), "uHorizonRadius");
    if (horizon >= 0) {
        glUniform1f(horizon, horizonRadius);
    }
    const GLint diskInner = glGetUniformLocation(lensingProgram_.id(), "uDiskInnerRadius");
    if (diskInner >= 0) {
        glUniform1f(diskInner, horizonRadius * 1.25F);
    }
    const GLint diskOuter = glGetUniformLocation(lensingProgram_.id(), "uDiskOuterRadius");
    if (diskOuter >= 0) {
        glUniform1f(diskOuter, horizonRadius * 10.0F);
    }
    glBindVertexArray(fullscreenVao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glUseProgram(0);
    resetTransientRenderState();
}

void Renderer::shutdown() {
    if (fullscreenVbo_ != 0) {
        glDeleteBuffers(1, &fullscreenVbo_);
        fullscreenVbo_ = 0;
    }
    if (fullscreenVao_ != 0) {
        glDeleteVertexArrays(1, &fullscreenVao_);
        fullscreenVao_ = 0;
    }
    if (geometryVbo_ != 0) {
        glDeleteBuffers(1, &geometryVbo_);
        geometryVbo_ = 0;
    }
    if (geometryVao_ != 0) {
        glDeleteVertexArrays(1, &geometryVao_);
        geometryVao_ = 0;
    }
    if (spaceTimeGridEbo_ != 0) {
        glDeleteBuffers(1, &spaceTimeGridEbo_);
        spaceTimeGridEbo_ = 0;
    }
    spaceTimeGridEboResolution_ = 0;
    spaceTimeGridEboIndexCount_ = 0;
    fullscreenProgram_.destroy();
    spaceTimeProgram_.destroy();
    diskProgram_.destroy();
    horizonProgram_.destroy();
    lensingProgram_.destroy();
    window_ = nullptr;
    initialized_ = false;
}

}  // namespace black_hole::render
