#version 410 core

out vec2 vUv;
out vec3 vCameraDirection;

uniform mat4 uView;
uniform mat4 uProjection;

void main() {
    vec2 position;
    if (gl_VertexID == 0) {
        position = vec2(-1.0, -1.0);
    } else if (gl_VertexID == 1) {
        position = vec2(3.0, -1.0);
    } else {
        position = vec2(-1.0, 3.0);
    }
    vUv = position * 0.5 + 0.5;

    // Keep the fullscreen triangle in clip space while deriving a world-space
    // ray for the background pass. The same camera uniforms are therefore
    // already meaningful when this program grows into the scene passes.
    vec4 clipPosition = vec4(position, 0.0, 1.0);
    vec4 viewPosition = inverse(uProjection) * clipPosition;
    viewPosition /= max(abs(viewPosition.w), 0.0001);
    vCameraDirection = normalize((inverse(uView) * vec4(viewPosition.xyz, 0.0)).xyz);
    gl_Position = vec4(position, 0.0, 1.0);
}
