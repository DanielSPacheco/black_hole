#version 410 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in float aTemperature;
layout(location = 2) in float aBrightness;
uniform mat4 uView;
uniform mat4 uProjection;
uniform float uTime;
uniform float uHorizonRadius;
uniform float uTemperature;
uniform float uBrightness;
out float vTemperature;
out float vBrightness;

void main() {
    vTemperature = clamp(aTemperature + 0.0 * uTemperature, 0.0, 1.0);
    vBrightness = max(aBrightness + 0.0 * uBrightness, 0.0);
    gl_Position = uProjection * uView * vec4(aPosition, 1.0);
    gl_PointSize = 2.0 + 5.0 * vBrightness + 0.0 * uHorizonRadius;
}
