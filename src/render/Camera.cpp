#include "render/Camera.hpp"

#include <algorithm>
#include <cmath>

#include <glm/gtc/matrix_transform.hpp>

namespace black_hole::render {
namespace {

constexpr float kMinimumHorizonRadius = 0.001F;
constexpr float kMinimumElevationRadians = -1.52079633F;
constexpr float kMaximumElevationRadians = 1.52079633F;
constexpr float kOrbitSensitivity = 0.01F;
constexpr float kFieldOfViewDegrees = 45.0F;

float positiveOr(float value, float fallback) {
    return std::isfinite(value) && value > 0.0F ? value : fallback;
}

}  // namespace

Camera::Camera(float horizonRadius, float farDistance)
    : target_(0.0F),
      horizonRadius_(positiveOr(horizonRadius, kMinimumHorizonRadius)),
      farDistance_(positiveOr(farDistance, 1000.0F)),
      radius_(16.0F * horizonRadius_) {
    farDistance_ = std::max(farDistance_, minimumRadius());
    clampRadius();
}

void Camera::setHorizonRadius(float horizonRadius) {
    horizonRadius_ = positiveOr(horizonRadius, kMinimumHorizonRadius);
    farDistance_ = std::max(farDistance_, minimumRadius());
    clampRadius();
}

void Camera::setFarDistance(float farDistance) {
    farDistance_ = std::max(positiveOr(farDistance, farDistance_), minimumRadius());
    clampRadius();
}

void Camera::orbit(float dx, float dy) {
    if (!std::isfinite(dx) || !std::isfinite(dy)) {
        return;
    }

    azimuthRadians_ += dx * kOrbitSensitivity;
    elevationRadians_ = std::clamp(elevationRadians_ - dy * kOrbitSensitivity,
                                    kMinimumElevationRadians,
                                    kMaximumElevationRadians);
}

void Camera::zoom(float amount) {
    if (!std::isfinite(amount)) {
        return;
    }

    radius_ -= amount;
    clampRadius();
}

glm::mat4 Camera::viewMatrix() const {
    return glm::lookAt(position(), target_, glm::vec3(0.0F, 1.0F, 0.0F));
}

glm::mat4 Camera::projectionMatrix(float aspect) const {
    const float safeAspect = std::isfinite(aspect) && aspect > 0.0F ? aspect : 1.0F;
    const float nearDistance = std::max(0.01F, horizonRadius_ * 0.1F);
    return glm::perspective(glm::radians(kFieldOfViewDegrees), safeAspect, nearDistance, farDistance_);
}

const glm::vec3& Camera::target() const {
    return target_;
}

glm::vec3 Camera::position() const {
    const float horizontalRadius = radius_ * std::cos(elevationRadians_);
    return target_ + glm::vec3(horizontalRadius * std::sin(azimuthRadians_),
                                radius_ * std::sin(elevationRadians_),
                                horizontalRadius * std::cos(azimuthRadians_));
}

float Camera::radius() const {
    return radius_;
}

float Camera::minimumRadius() const {
    return 3.0F * horizonRadius_;
}

float Camera::farDistance() const {
    return farDistance_;
}

float Camera::elevation() const {
    return elevationRadians_;
}

void Camera::clampRadius() {
    radius_ = std::clamp(radius_, minimumRadius(), farDistance_);
}

}  // namespace black_hole::render
