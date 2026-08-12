#!/bin/sh

set -eu

fail() {
    echo "FAIL: $1" >&2
    exit 1
}

grep -q 'GLFW_CONTEXT_VERSION_MINOR, 1' src/main.cpp || fail 'main must request OpenGL 4.1'
grep -q 'OpenGL 4.1' src/main.cpp || fail 'startup error must mention OpenGL 4.1'
grep -q 'OpenGL 4.1' README.md || fail 'README must document OpenGL 4.1'

for shader in shaders/*.vert shaders/*.frag; do
    grep -q '^#version 410 core$' "$shader" || fail "$shader must target GLSL 4.10"
done

echo 'macOS OpenGL 4.1 compatibility checks passed.'
