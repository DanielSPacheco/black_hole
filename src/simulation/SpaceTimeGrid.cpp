#include "simulation/SpaceTimeGrid.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace black_hole::simulation {
namespace {

constexpr double kDefaultExtentInHorizonRadii = 12.0;
constexpr double kMaximumExtentInHorizonRadii = 1024.0;
constexpr double kDeformationStrength = 1.25;

double saturatingAdd(double left, double right) {
    const double maximum = std::numeric_limits<double>::max();
    if (right > 0.0 && left > maximum - right) {
        return maximum;
    }
    if (right < 0.0 && left < -maximum - right) {
        return -maximum;
    }
    return left + right;
}

}  // namespace

SpaceTimeGrid::SpaceTimeGrid(int resolution, double extentInHorizonRadii)
    : resolution_(std::max(2, resolution)),
      extentInHorizonRadii_(std::isfinite(extentInHorizonRadii) && extentInHorizonRadii > 0.0
                                  ? std::min(extentInHorizonRadii, kMaximumExtentInHorizonRadii)
                                  : kDefaultExtentInHorizonRadii) {}

void SpaceTimeGrid::rebuild(const BlackHole& hole) {
    const double horizon = hole.schwarzschildRadius();
    const double extent = extentInHorizonRadii_ * horizon;
    const double spacing = (2.0 * extent) / static_cast<double>(resolution_ - 1);
    const Vector3& center = hole.position();

    vertices_.clear();
    vertices_.reserve(static_cast<std::size_t>(resolution_) * static_cast<std::size_t>(resolution_));
    for (int row = 0; row < resolution_; ++row) {
        for (int column = 0; column < resolution_; ++column) {
            const double localX = -extent + spacing * static_cast<double>(column);
            const double localZ = -extent + spacing * static_cast<double>(row);
            const double normalizedRadius = hole.normalizedRadius(std::hypot(localX, localZ));
            const double displacement =
                -horizon * kDeformationStrength / (1.0 + normalizedRadius * normalizedRadius);
            vertices_.push_back(
                {{saturatingAdd(center.x, localX),
                  saturatingAdd(center.y, displacement),
                  saturatingAdd(center.z, localZ)},
                 normalizedRadius});
        }
    }
}

const std::vector<GridVertex>& SpaceTimeGrid::vertices() const {
    return vertices_;
}

int SpaceTimeGrid::resolution() const {
    return resolution_;
}

}  // namespace black_hole::simulation
