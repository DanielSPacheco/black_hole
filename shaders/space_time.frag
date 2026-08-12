#version 410 core

in float vRadius;
out vec4 outColor;

void main() {
    float fade = 1.0 - smoothstep(4.0, 12.0, vRadius);
    outColor = vec4(0.18, 0.42, 0.85, 0.72 * fade + 0.12);
}
