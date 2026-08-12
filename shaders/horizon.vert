#version 410 core

layout(location = 0) in vec3 aPosition;
uniform mat4 uView;
uniform mat4 uProjection;
uniform float uHorizonRadius;
uniform float uViewportHeight;

void main() {
    vec4 clipPosition = uProjection * uView * vec4(aPosition, 1.0);
    gl_Position = clipPosition;
    float clipW = max(abs(clipPosition.w), 0.0001);
    gl_PointSize = max(1.0, uHorizonRadius * uProjection[1][1] * uViewportHeight / clipW);
}
