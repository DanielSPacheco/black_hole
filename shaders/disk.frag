#version 410 core

in float vTemperature;
in float vBrightness;
out vec4 outColor;

void main() {
    vec2 point = gl_PointCoord * 2.0 - 1.0;
    float glow = 1.0 - smoothstep(0.0, 1.0, dot(point, point));
    float brightnessMask = smoothstep(0.18, 0.42, vBrightness);
    if (brightnessMask <= 0.0 || glow <= 0.0) {
        discard;
    }
    vec3 cool = vec3(0.18, 0.35, 1.0);
    vec3 hot = vec3(1.0, 0.24, 0.03);
    outColor = vec4(mix(cool, hot, vTemperature), glow * vBrightness * brightnessMask);
}
