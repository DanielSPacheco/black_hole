#!/bin/sh

set -eu

if grep -q 'const vec2 positions\[3\] = vec2\[3\](' shaders/fullscreen.vert; then
    echo 'FAIL: fullscreen vertex shader uses a GLSL 4.30 array initializer' >&2
    exit 1
fi

grep -q 'gl_VertexID == 0' shaders/fullscreen.vert || {
    echo 'FAIL: fullscreen vertex shader needs a GLSL 4.10-compatible vertex selection' >&2
    exit 1
}

echo 'GLSL 4.10 Apple compatibility checks passed.'
