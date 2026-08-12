#pragma once

#include <glm/glm.hpp>

namespace black_hole::render {

class Camera {
public:
    explicit Camera(float horizonRadius = 1.0F,
                    float farDistance = 1000.0F);

    void setHorizonRadius(float horizonRadius);
    void setFarDistance(float farDistance);

    void orbit(float dx, float dy);
    void zoom(float amount);

    glm::mat4 viewMatrix() const;
    glm::mat4 projectionMatrix(float aspect) const;

    const glm::vec3& target() const;
    glm::vec3 position() const;
    float radius() const;
    float minimumRadius() const;
    float farDistance() const;
    float elevation() const;

private:
    void clampRadius();

    glm::vec3 target_;
    float horizonRadius_;
    float farDistance_;
    float radius_;
    float azimuthRadians_ = 0.0F;
    float elevationRadians_ = 0.35F;
};

}  // namespace black_hole::render
