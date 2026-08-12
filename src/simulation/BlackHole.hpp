#pragma once

namespace black_hole::simulation {

struct Vector3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

class BlackHole {
public:
    BlackHole();
    BlackHole(Vector3 position, double mass, double spinFactor);

    const Vector3& position() const;
    double mass() const;
    double spinFactor() const;
    double schwarzschildRadius() const;
    double normalizedRadius(double distance) const;

private:
    Vector3 position_;
    double mass_;
    double spinFactor_;
};

}  // namespace black_hole::simulation
