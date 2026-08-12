#version 410 core

in vec2 vUv;
in vec3 vCameraDirection;
layout(location = 0) out vec4 fragColor;

uniform float uTime;
uniform vec2 uResolution;

void main() {
    vec2 centered = (vUv - vec2(0.5)) * uResolution / min(uResolution.x, uResolution.y);
    float vignette = 1.0 - smoothstep(0.45, 1.35, length(centered));
    float pulse = 0.5 + 0.5 * sin(uTime * 0.25);
    vec3 base = vec3(0.006, 0.002, 0.014);
    vec3 violet = vec3(0.025, 0.006, 0.055) * (0.5 + 0.5 * pulse);
    float cameraGlow = 0.5 + 0.5 * clamp(vCameraDirection.y, -1.0, 1.0);
    fragColor = vec4(base + violet * vignette * (0.85 + 0.15 * cameraGlow), 1.0);
}
