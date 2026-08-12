#!/bin/sh

set -eu

require_pattern() {
    pattern=$1
    file=$2
    if ! rg -q -- "$pattern" "$file"; then
        echo "FAIL: expected '$pattern' in $file" >&2
        exit 1
    fi
}

for shader in \
    shaders/space_time.vert shaders/space_time.frag \
    shaders/disk.vert shaders/disk.frag \
    shaders/lensing.vert shaders/lensing.frag \
    shaders/horizon.vert shaders/horizon.frag; do
    if [ ! -f "$shader" ]; then
        echo "FAIL: missing $shader" >&2
        exit 1
    fi
done

require_pattern 'renderSpaceTime' src/render/Renderer.hpp
require_pattern 'renderAccretionDisk' src/render/Renderer.hpp
require_pattern 'renderLensing' src/render/Renderer.hpp
require_pattern 'spaceTimeGrid\(\)' src/render/Renderer.cpp
require_pattern 'particleSystem\(\)' src/render/Renderer.cpp
require_pattern 'blackHole\(\)' src/render/Renderer.cpp
require_pattern 'GL_LINES' src/render/Renderer.cpp
require_pattern 'GL_POINTS' src/render/Renderer.cpp
require_pattern 'GL_BLEND' src/render/Renderer.cpp
require_pattern 'uMaxDisplacement' shaders/lensing.vert
require_pattern 'uTemperature' shaders/disk.vert
require_pattern 'uBrightness' shaders/disk.vert
require_pattern 'generateDeterministicStarField' src/render/Renderer.cpp
require_pattern 'kLensingStarSeed' src/render/Renderer.cpp
require_pattern 'lensingStars_' src/render/Renderer.hpp
require_pattern 'horizonProgram_' src/render/Renderer.hpp
require_pattern 'horizonProgram_\.load' src/render/Renderer.cpp
require_pattern 'uHorizonRadius' shaders/horizon.vert
require_pattern 'outColor = vec4\(0\.0, 0\.0, 0\.0, 1\.0\)' shaders/horizon.frag
require_pattern 'brightnessMask' shaders/disk.frag
require_pattern 'discard' shaders/disk.frag
require_pattern 'resetTransientRenderState' src/render/Renderer.cpp

reset_count=$(rg -c 'resetTransientRenderState\(\);' src/render/Renderer.cpp)
if [ "$reset_count" -lt 3 ]; then
    echo "FAIL: each render mode must reset transient OpenGL state" >&2
    exit 1
fi
