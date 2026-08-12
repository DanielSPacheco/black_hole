#!/bin/sh

set -eu

require_file() {
    if [ ! -f "$1" ]; then
        echo "FAIL: missing required file: $1" >&2
        exit 1
    fi
}

require_pattern() {
    pattern=$1
    file=$2
    if ! rg -q -- "$pattern" "$file"; then
        echo "FAIL: expected '$pattern' in $file" >&2
        exit 1
    fi
}

require_file README.md
require_file docs/architecture.md
require_file legacy/black_hole_prototype.cpp
require_file task-7-report.md

if [ -e black_hole.cpp ]; then
    echo "FAIL: black_hole.cpp must be preserved only under legacy/" >&2
    exit 1
fi

if rg -q 'legacy/|black_hole\.cpp' CMakeLists.txt; then
    echo "FAIL: CMakeLists.txt must not include legacy prototype sources" >&2
    exit 1
fi

require_pattern 'cmake -S \. -B build' README.md
require_pattern 'cmake --build build' README.md
require_pattern 'ctest --test-dir build --output-on-failure' README.md
require_pattern 'OpenGL 4\.1' README.md
require_pattern 'FixedClock' docs/architecture.md
require_pattern 'SimulationState' docs/architecture.md
require_pattern 'Renderer' docs/architecture.md
require_pattern 'Overlay/Window' docs/architecture.md
require_pattern 'protótipo original' legacy/black_hole_prototype.cpp

for shader in shaders/*.vert shaders/*.frag; do
    require_pattern '^#version 410 core$' "$shader"
    require_pattern 'void main\(\)' "$shader"
done

echo 'Task 7 static checks passed.'
