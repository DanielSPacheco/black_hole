#version 410 core

out vec3 vRayDirection;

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

    vec4 clipPosition = vec4(position, 0.0, 1.0);
    vec4 viewPosition = inverse(uProjection) * clipPosition;
    viewPosition /= max(abs(viewPosition.w), 0.0001);
    vRayDirection = normalize((inverse(uView) * vec4(viewPosition.xyz, 0.0)).xyz);
    gl_Position = vec4(position, 0.0, 1.0);
}
