#version 410 core

out vec4 outColor;

void main() {
    vec2 point = gl_PointCoord * 2.0 - 1.0;
    if (dot(point, point) > 1.0) {
        discard;
    }
    outColor = vec4(0.0, 0.0, 0.0, 1.0);
}
