#pragma once

#include "simulation/BlackHole.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace black_hole::simulation {

struct Particle {
    Vector3 position;
    Vector3 velocity;
    double radius = 0.0;
    double temperature = 0.0;
    double brightness = 0.0;
};

class ParticleSystem {
public:
    explicit ParticleSystem(std::size_t particleCount = 512);

    void reset(std::uint32_t seed);
    void update(double dt, const BlackHole& hole, bool gravityEnabled);
    const std::vector<Particle>& particles() const;

private:
    std::size_t particleCount_;
    std::vector<Particle> particles_;
    std::vector<double> orbitMultipliers_;
    std::vector<double> phases_;
    std::vector<double> verticalOffsets_;
};

}  // namespace black_hole::simulation
