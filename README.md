# Interactive Black Hole Simulation

Desktop application in C++17 and OpenGL for exploring three educational
visualizations of a black hole. The physics is deliberately approximate: the
application prioritizes readability and interaction over an exact numerical
solution to general relativity.

## Requirements

- macOS with Homebrew, CMake, GLFW, GLEW, and GLM;
- C++17 compiler;
- GPU/driver with OpenGL 4.1 core profile;
- CMake 3.16 or newer.

To install the tools on macOS with Homebrew:

```sh
brew install cmake glfw glew glm
```

> The application uses OpenGL 4.1, which is compatible with the traditional
> limit of the native macOS driver. On recent macOS versions or hardware
> without support, a compatible driver or another platform will be required.

## Build and test

From the project root directory:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The default build generates `black_hole_app` and `black_hole_core_tests`. The
CTest tests include the window-independent core and the static verification of
Task 7.

To launch the application after a successful build:

```sh
./build/black_hole_app
```

## Controls

| Input | Action |
| --- | --- |
| `1` | spacetime mode |
| `2` | accretion disk mode |
| `3` | gravitational lensing mode |
| `R` | restores the deterministic initial state |
| `Space` | pauses/resumes the simulation |
| `G` | enables/disables the visual gravity of particles |
| `W` / `S` | moves the camera closer / farther away |
| left button + drag | orbits the camera around the center |
| scroll | fine zoom |
| `Esc` | closes the window |

## Modes

- **Spacetime:** displays a deformed grid around the horizon.
- **Accretion disk:** displays deterministic particles in approximate orbits
  and the dark horizon.
- **Gravitational lensing:** performs per-pixel ray marching, bending the light
  from the accretion disk around the horizon and forming the photon ring.

All three modes use the same `SimulationState`; switching modes does not reset
the mass, particles, grid, clock, or paused state.

## Physics and mathematics

All formulas below are the ones actually used in the code (`src/simulation/`
and `shaders/`), not a generic description of general relativity.

**Schwarzschild radius** (`BlackHole::schwarzschildRadius`) defines the event
horizon from the mass `M`:

```
r_s = 2GM / c²
```

All other distances in the app (grid extent, disk orbits, ray-marching step)
are expressed as multiples of `r_s`.

**Spacetime grid** (`SpaceTimeGrid::rebuild`) does not solve the Schwarzschild
metric; it uses an approximate well that remains stable for any distance `d`
from the center:

```
y(d) = -r_s · 1.25 / (1 + (d / r_s)²)
```

This produces the visual curvature of the “funnel” without numerical
singularity near the horizon—the actual curve of a Schwarzschild embedding
diagram grows with `√r`, but that form would require clipping near the horizon
to avoid diverging.

**Accretion disk** (`ParticleSystem`) distributes particles between `1.25 r_s`
and `10 r_s` from the center, with Newtonian (non-relativistic) orbital speed,
limited to a fraction of the speed of light to avoid unrealistic values near
the horizon:

```
v(r) = min(√(GM / r), 0.25 c)
```

The visual temperature of each particle is `2500 + 9500 / m` (K), where `m` is
the orbital-radius multiplier (`r = m · r_s`)—the closer to the horizon, the
hotter and whiter; the farther away, the cooler and redder. This is a
simplified approximation (`∝ 1/r`) of the actual temperature profile of an
accretion disk (Shakura–Sunyaev, `∝ r^-3/4`), chosen for visual clarity rather
than astrophysical accuracy.

**Gravitational lensing** (`shaders/lensing.frag`) performs ray marching for
each pixel, curving the ray direction at every step:

```
a = -1.5 · h² · p / |p|⁵
```

where `p` is the ray position (in units of `r_s`, meaning `r_s = 1`) and `h =
p × v` is the photon's specific angular momentum, conserved along the path.
This is the vector form of the photon-orbit equation in the Schwarzschild
metric (`d²u/dφ² + u = 1.5 r_s u²`, with `u = 1/r`), integrated step by step
instead of solved analytically. It is accurate enough to reproduce the photon
sphere at `r = 1.5 r_s` and the duplicated “ring” of the disk shown in the
screenshot below—without requiring compute shaders or full 4D geodesic
integration.

## Physical limitations

- The Kerr metric is not solved; spin is only an educational parameter.
- Orbits, grid deformation, and gravitational lensing use stable, bounded
  functions for visualization, not exact relativistic integration.
- The horizon, shadow, and disk brightness are visual choices, not calibrated
  astrophysical measurements.
- Fixed time improves consistency across frame rates, but does not make the
  simulation a scientific tool.
- Rendering uses approximations compatible with OpenGL 4.1; compute shaders
  are not required in the first version.

## Structure

```text
src/core/        fixed clock and configuration
src/input/       keyboard, mouse, and scroll callbacks
src/simulation/  physics state independent of GLFW/OpenGL
src/render/      camera, GLSL programs, and OpenGL renderer
src/ui/          diagnostic overlay
shaders/         GLSL 4.10 shaders
tests/           core tests and static checks
docs/            architecture and supporting documentation
legacy/          original monolithic prototype, outside the build
```

See [the architecture](docs/architecture.md) for the flow between these
modules.

## Media

### Spacetime (`1`)

![Deformed spacetime grid around the horizon](docs/media/space-time-grid.png)

The grid shows the visual curvature described in
[Physics and mathematics](#physics-and-mathematics): each line approaches the
horizon following `y(d) = -r_s · 1.25 / (1 + (d / r_s)²)`. The black point in
the center is the event horizon.

### Accretion disk (`2`)

![Particles orbiting the horizon, colored by temperature](docs/media/accretion-disk.png)

Each point is a `ParticleSystem` particle orbiting between `1.25 r_s` and
`10 r_s` at Newtonian speed. The color comes from the approximate temperature
`2500 + 9500 / m`: particles near the horizon (to the left and right of the
center in this screenshot) tend toward white/yellow; those farther away tend
to red.

### Gravitational lensing (`3`)

![Accretion disk bent by gravitational lensing, with a visible photon ring around the horizon](docs/media/gravitational-lensing.png)

Result of the ray marching in `shaders/lensing.frag`: the disk's light is bent
by gravity and crosses the disk plane more than once before escaping, forming
the photon ring around the black horizon shadow—the same visual effect as
geodesic black-hole renderers (e.g.
[kavan010/black_hole](https://github.com/kavan010/black_hole)), obtained here
without compute shaders to maintain OpenGL 4.1 compatibility on macOS.

## Original prototype

The initial monolithic file has been preserved in recoverable form at
`legacy/black_hole_prototype.cpp`. It is a historical reference and is not
compiled by CMake; the maintained implementation is in `src/`.
