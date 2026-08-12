#version 410 core

in vec3 vRayDirection;
out vec4 outColor;

uniform vec3 uCameraPos;
uniform float uHorizonRadius;
uniform float uDiskInnerRadius;
uniform float uDiskOuterRadius;

// Deflects a photon path through the equatorial plane of a Schwarzschild
// black hole using the conserved-angular-momentum approximation of the
// geodesic equation (d2u/dphi2 + u = 1.5*rs*u^2), marched in units where the
// event horizon radius is 1. This is a light-weight stand-in for full
// geodesic integration that still produces an accurate photon sphere and
// photon-ring lensing of the accretion disk.
vec3 diskColor(float radiusInHorizons) {
    float innerNorm = uDiskInnerRadius / uHorizonRadius;
    float outerNorm = uDiskOuterRadius / uHorizonRadius;
    float t = clamp((radiusInHorizons - innerNorm) / (outerNorm - innerNorm), 0.0, 1.0);
    vec3 hot = vec3(1.0, 0.96, 0.88);
    vec3 mid = vec3(1.0, 0.55, 0.12);
    vec3 cool = vec3(0.55, 0.07, 0.02);
    vec3 color = mix(hot, mid, smoothstep(0.0, 0.35, t));
    color = mix(color, cool, smoothstep(0.35, 1.0, t));
    float falloff = pow(1.0 - t, 1.6);
    return color * (0.5 + 2.2 * falloff);
}

void main() {
    float rs = max(uHorizonRadius, 0.0001);
    vec3 pos = uCameraPos / rs;
    vec3 dir = normalize(vRayDirection);

    vec3 angularMomentum = cross(pos, dir);
    float h2 = dot(angularMomentum, angularMomentum);

    float innerNorm = uDiskInnerRadius / rs;
    float outerNorm = uDiskOuterRadius / rs;

    bool hit = false;
    vec3 hitColor = vec3(0.0);

    const int kMaxSteps = 220;
    for (int i = 0; i < kMaxSteps; ++i) {
        float r2 = dot(pos, pos);
        if (r2 < 1.0) {
            hit = true;
            hitColor = vec3(0.0);
            break;
        }
        if (r2 > 3600.0) {
            break;
        }

        float dt = clamp(0.05 * sqrt(r2), 0.02, 0.6);
        vec3 accel = -1.5 * h2 * pos / pow(r2, 2.5);
        vec3 newDir = normalize(dir + accel * dt);
        vec3 newPos = pos + newDir * dt;

        if (sign(pos.y) != sign(newPos.y)) {
            float crossFraction = pos.y / (pos.y - newPos.y);
            vec3 crossPos = mix(pos, newPos, crossFraction);
            float diskRadius = length(vec2(crossPos.x, crossPos.z));
            if (diskRadius >= innerNorm && diskRadius <= outerNorm) {
                hit = true;
                hitColor = diskColor(diskRadius);
                break;
            }
        }

        pos = newPos;
        dir = newDir;
    }

    if (!hit) {
        discard;
    }
    outColor = vec4(hitColor, 1.0);
}
