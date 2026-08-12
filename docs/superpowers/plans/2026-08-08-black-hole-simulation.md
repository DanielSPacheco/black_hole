# Black Hole Simulation Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Construir uma aplicação desktop modular em C++/OpenGL para explorar três visualizações educativas de um buraco negro com teclado e mouse.

**Architecture:** A simulação será independente de GLFW e OpenGL e exporá estado físico, partículas e malha. Uma camada de renderização OpenGL consumirá esse estado para desenhar os modos `SPACE_TIME`, `ACCRETION_DISK` e `LENSING`; a aplicação coordenará tempo fixo, input, câmera e overlay.

**Tech Stack:** C++17, CMake, OpenGL 4.3, GLFW, GLEW, GLM e shaders GLSL, com testes CTest para o núcleo sem janela gráfica.

## Global Constraints

- A primeira validação será no macOS, mantendo a estrutura adaptável para Linux.
- OpenGL 4.3 é requisito inicial por causa dos compute shaders.
- A simulação não dependerá diretamente de GLFW ou OpenGL.
- A física será uma aproximação educativa inspirada em um buraco negro de Kerr, não uma solução relativística exata.
- A simulação usará tempo fixo.
- Não incluir binários de dependências no repositório.
- Os modos compartilharão o mesmo estado físico do buraco negro.

## File Map

- Create: `CMakeLists.txt` — build da aplicação e dos testes.
- Create: `src/main.cpp` — inicialização e loop principal.
- Create: `src/core/AppConfig.hpp` — constantes e configuração da aplicação.
- Create: `src/core/FixedClock.hpp` — acumulador de tempo fixo.
- Create: `src/simulation/BlackHole.hpp/.cpp` — massa, raio de Schwarzschild e propriedades normalizadas.
- Create: `src/simulation/ParticleSystem.hpp/.cpp` — partículas, órbitas e atualização gravitacional aproximada.
- Create: `src/simulation/SpaceTimeGrid.hpp/.cpp` — vértices da malha deformada.
- Create: `src/simulation/SimulationState.hpp/.cpp` — estado compartilhado e modos.
- Create: `src/render/ShaderProgram.hpp/.cpp` — compilação, linkagem e uniforms.
- Create: `src/render/Renderer.hpp/.cpp` — recursos OpenGL e despacho dos modos.
- Create: `src/render/Camera.hpp/.cpp` — órbita, zoom e limites.
- Create: `src/input/InputController.hpp/.cpp` — teclado, mouse e comandos.
- Create: `src/ui/Overlay.hpp/.cpp` — overlay mínimo de estado e atalhos.
- Create: `shaders/space_time.vert`, `shaders/space_time.frag` — malha deformada.
- Create: `shaders/disk.vert`, `shaders/disk.frag` — disco e partículas luminosas.
- Create: `shaders/lensing.vert`, `shaders/lensing.frag` — estrelas e desvio visual.
- Create: `shaders/fullscreen.vert`, `shaders/fullscreen.frag` — composição e fundo.
- Create: `tests/BlackHoleTests.cpp` — testes do núcleo físico.
- Create: `README.md` — build, controles, arquitetura, limitações e mídia.
- Create: `docs/architecture.md` — diagrama e fluxo da aplicação.
- Delete after migration: `black_hole.cpp` — protótipo monolítico substituído pelos módulos.

### Task 1: Establish the CMake project and testable core target

**Files:**
- Create: `CMakeLists.txt`
- Create: `src/core/AppConfig.hpp`
- Create: `tests/BlackHoleTests.cpp`

**Interfaces:**
- Produces CMake targets `black_hole_app`, `black_hole_core_tests` and CTest registration.
- `AppConfig.hpp` provides `constexpr double kSpeedOfLight`, `constexpr double kGravitationalConstant`, `constexpr double kFixedStepSeconds` and `constexpr int kMaxParticles`.

- [ ] **Step 1: Define the build targets and dependency discovery**

  Configure C++17, `find_package(OpenGL REQUIRED)`, GLFW, GLEW and GLM, add `src` to the application target, and add a separate test target that compiles without creating a window.

- [ ] **Step 2: Add the core constants**

  Set `kSpeedOfLight = 299792458.0`, `kGravitationalConstant = 6.67430e-11`, `kFixedStepSeconds = 1.0 / 120.0` and `kMaxParticles = 4096`.

- [ ] **Step 3: Add a smoke test and configure CTest**

  Test that `kSpeedOfLight > 0.0`, `kGravitationalConstant > 0.0` and the fixed step is smaller than `1.0 / 60.0`.

- [ ] **Step 4: Configure and run the test target**

  Run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug` followed by `ctest --test-dir build --output-on-failure`.

### Task 2: Implement the black-hole simulation model

**Files:**
- Create: `src/simulation/BlackHole.hpp/.cpp`
- Create: `src/simulation/ParticleSystem.hpp/.cpp`
- Create: `src/simulation/SpaceTimeGrid.hpp/.cpp`
- Create: `src/simulation/SimulationState.hpp/.cpp`
- Modify: `tests/BlackHoleTests.cpp`

**Interfaces:**
- `class BlackHole { double schwarzschildRadius() const; double normalizedRadius(double distance) const; }`
- `class ParticleSystem { void reset(uint32_t seed); void update(double dt, const BlackHole& hole, bool gravityEnabled); const std::vector<Particle>& particles() const; }`
- `class SpaceTimeGrid { void rebuild(const BlackHole& hole); const std::vector<GridVertex>& vertices() const; }`
- `enum class ViewMode { SpaceTime, AccretionDisk, Lensing };`
- `class SimulationState { void reset(); void updateFixedStep(); void setViewMode(ViewMode); ViewMode viewMode() const; }`

- [ ] **Step 1: Write physical invariant tests**

  Assert that a known mass produces `2GM/c²` within a small relative tolerance, that distance `0` is clamped safely, and that a reset produces the same first particle positions for the same seed.

- [ ] **Step 2: Implement `BlackHole`**

  Store position, mass and spin factor. Compute `2.0 * G * mass / (c * c)` in SI units, and normalize distances with a lower bound at the event-horizon radius.

- [ ] **Step 3: Implement deterministic particles**

  Generate disk particles from a seeded random generator. Store position, velocity, radius, temperature and brightness. Update angular position using a stable approximate orbital velocity and clamp particles at the inner horizon boundary.

- [ ] **Step 4: Implement the deformed grid**

  Generate a configurable square grid in the XZ plane. Set the vertical displacement using a finite radial falloff that remains finite at the center and increases toward the horizon.

- [ ] **Step 5: Implement shared `SimulationState`**

  Own one `BlackHole`, one `ParticleSystem`, one `SpaceTimeGrid`, pause state, gravity flag, elapsed simulation time and current `ViewMode`. `reset()` must restore all of them deterministically.

- [ ] **Step 6: Run core tests**

  Run `cmake --build build --target black_hole_core_tests` and `ctest --test-dir build --output-on-failure`.

### Task 3: Add fixed time and camera/input behavior

**Files:**
- Create: `src/core/FixedClock.hpp/.cpp`
- Create: `src/render/Camera.hpp/.cpp`
- Create: `src/input/InputController.hpp/.cpp`
- Modify: `src/simulation/SimulationState.hpp/.cpp`
- Modify: `tests/BlackHoleTests.cpp`

**Interfaces:**
- `class FixedClock { void advance(double frameSeconds); int consumeSteps(); double interpolation() const; }`
- `class Camera { void orbit(float dx, float dy); void zoom(float amount); glm::mat4 viewMatrix() const; glm::mat4 projectionMatrix(float aspect) const; }`
- `class InputController { void attach(GLFWwindow*); void process(SimulationState&, Camera&); }`

- [ ] **Step 1: Test fixed-step accumulation**

  Feed `1.0 / 60.0` seconds and assert two `1.0 / 120.0` simulation steps; feed a large frame duration and assert the accumulator is capped to prevent a spiral of death.

- [ ] **Step 2: Implement `FixedClock`**

  Accumulate frame time, cap each frame to `0.25` seconds, expose whole fixed steps, and retain the fractional interpolation value.

- [ ] **Step 3: Implement bounded orbital camera**

  Keep a target at the black-hole origin, clamp elevation away from the poles, clamp radius between `3.0 * horizonRadius` and a configurable far distance, and generate view/projection matrices with GLM.

- [ ] **Step 4: Implement input mappings**

  Map `1/2/3` to view modes, `R` to reset, Space to pause, `G` to gravity, `W/S` to zoom, left-drag to orbit, scroll to fine zoom and Escape to close the window.

- [ ] **Step 5: Run tests and compile the input layer**

  Run `ctest --test-dir build --output-on-failure` and `cmake --build build --target black_hole_app` after the renderer target exists.

### Task 4: Implement shader and renderer foundations

**Files:**
- Create: `src/render/ShaderProgram.hpp/.cpp`
- Create: `src/render/Renderer.hpp/.cpp`
- Create: `shaders/fullscreen.vert`
- Create: `shaders/fullscreen.frag`

**Interfaces:**
- `class ShaderProgram { bool load(const std::filesystem::path& vertex, const std::filesystem::path& fragment); bool loadCompute(const std::filesystem::path& compute); void use() const; }`
- `class Renderer { bool initialize(GLFWwindow*); void resize(int width, int height); void render(const SimulationState&, const Camera&); void shutdown(); }`

- [ ] **Step 1: Implement shader compilation diagnostics**

  Compile each shader, report the complete info log with the file path, link the program, and return `false` instead of continuing with an invalid program.

- [ ] **Step 2: Implement shared fullscreen and background resources**

  Create a fullscreen triangle or quad, clear the frame with a near-black violet color, and provide common uniforms for time, resolution and camera matrices.

- [ ] **Step 3: Implement renderer resource ownership**

  Create and destroy VAOs, VBOs, UBOs and shader programs inside `Renderer`, with no OpenGL resource ownership in simulation classes.

- [ ] **Step 4: Verify shader failure behavior**

  Start the app with a deliberately invalid shader in a temporary local check, confirm the error contains the shader path and compilation log, then restore the valid shader.

### Task 5: Add the three visualization modes

**Files:**
- Create: `shaders/space_time.vert`
- Create: `shaders/space_time.frag`
- Create: `shaders/disk.vert`
- Create: `shaders/disk.frag`
- Create: `shaders/lensing.vert`
- Create: `shaders/lensing.frag`
- Modify: `src/render/Renderer.hpp/.cpp`

**Interfaces:**
- `Renderer::renderSpaceTime(const SimulationState&, const Camera&)`
- `Renderer::renderAccretionDisk(const SimulationState&, const Camera&)`
- `Renderer::renderLensing(const SimulationState&, const Camera&)`

- [ ] **Step 1: Render the space-time grid**

  Upload grid vertices and draw line segments with depth testing. Use the vertex height generated by `SpaceTimeGrid` and fade lines near the far plane.

- [ ] **Step 2: Render the accretion disk**

  Upload particle positions, colors and point sizes. Derive color from the particle temperature and brightness, render additive glow, and draw the event horizon as an unlit black disc/sphere.

- [ ] **Step 3: Render lensing mode**

  Generate a deterministic star field, pass star positions to the shader, and apply an inverse-square angular offset around the camera-space black-hole direction with a finite maximum displacement.

- [ ] **Step 4: Add restrained post-like glow**

  Use additive blending and a brightness threshold in the fragment shaders so the disk reads as luminous without washing out the horizon or grid.

- [ ] **Step 5: Validate all modes interactively**

  Build and run the app, press `1`, `2`, `3`, orbit and zoom, then verify that all modes use the same center and that no mode leaves stale OpenGL state affecting the next one.

### Task 6: Integrate application loop and overlay

**Files:**
- Create: `src/ui/Overlay.hpp/.cpp`
- Create: `src/main.cpp`
- Modify: `src/render/Renderer.hpp/.cpp`
- Modify: `CMakeLists.txt`

**Interfaces:**
- `class Overlay { void draw(const SimulationState&, const Camera&, double fps); }`
- `int main()` initializes GLFW/GLEW, constructs `SimulationState`, `Camera`, `InputController`, `Renderer` and `Overlay`, then runs the loop.

- [ ] **Step 1: Add the GLFW/OpenGL initialization path**

  Request an OpenGL 4.3 core context, create the window, initialize GLEW, print vendor/renderer/version information, and fail with a readable message if any step fails.

- [ ] **Step 2: Wire the fixed-step loop**

  Advance `FixedClock` with frame duration, consume simulation steps, update the shared state when not paused, render the current mode, draw the overlay, swap buffers and poll events.

- [ ] **Step 3: Implement the minimal overlay**

  Render mode name, paused/running state, FPS, normalized mass, Schwarzschild radius and compact controls. Keep it visually subordinate to the simulation.

- [ ] **Step 4: Build and perform the interaction checklist**

  Run `cmake --build build --target black_hole_app`, launch the executable, verify startup diagnostics, all six input behaviors, resize handling, pause/reset determinism and clean Escape shutdown.

### Task 7: Document, capture and remove the monolithic prototype

**Files:**
- Create: `README.md`
- Create: `docs/architecture.md`
- Modify: `CMakeLists.txt`
- Delete after migration: `black_hole.cpp`

- [ ] **Step 1: Write the README build instructions**

  Document prerequisite installation for macOS, the commands `cmake -S . -B build`, `cmake --build build` and `ctest --test-dir build --output-on-failure`, plus the OpenGL 4.3 requirement.

- [ ] **Step 2: Document controls and modes**

  Include a table for `1`, `2`, `3`, `R`, Space, `G`, `W/S`, mouse drag, scroll and Escape, and explain the educational approximation.

- [ ] **Step 3: Add the architecture diagram**

  Show the flow `Input + FixedClock -> SimulationState -> Renderer -> Overlay/Window`, with simulation independent from OpenGL.

- [ ] **Step 4: Capture project media**

  Capture at least one screenshot of each mode or a short GIF after the interactive validation passes, and reference the files from the README.

- [ ] **Step 5: Remove the old monolith and run the full verification**

  Confirm no target includes `black_hole.cpp`, delete it after all logic has migrated, then run `cmake --build build` and `ctest --test-dir build --output-on-failure`.

