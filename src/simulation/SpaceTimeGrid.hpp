#pragma once

#include "simulation/BlackHole.hpp"

#include <vector>

namespace black_hole::simulation {

struct GridVertex {
    Vector3 position;
    double normalizedRadius = 1.0;
};

class SpaceTimeGrid {
public:
    explicit SpaceTimeGrid(int resolution = 65, double extentInHorizonRadii = 12.0);

    void rebuild(const BlackHole& hole);
    const std::vector<GridVertex>& vertices() const;
    int resolution() const;

private:
    int resolution_;
    double extentInHorizonRadii_;
    std::vector<GridVertex> vertices_;
};

}  // namespace black_hole::simulation
