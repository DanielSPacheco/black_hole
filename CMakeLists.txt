cmake_minimum_required(VERSION 3.16)

project(black_hole_simulation VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm CONFIG REQUIRED)

set(BLACK_HOLE_APP_SOURCES
    src/main.cpp
    src/core/FixedClock.cpp
    src/input/InputController.cpp
    src/render/Camera.cpp
    src/render/Renderer.cpp
    src/render/ShaderProgram.cpp
    src/simulation/BlackHole.cpp
    src/simulation/ParticleSystem.cpp
    src/simulation/SimulationState.cpp
    src/simulation/SpaceTimeGrid.cpp
    src/ui/Overlay.cpp
)

# The application consumes the modular implementation sources. Historical
# prototypes are intentionally kept outside this target tree.
add_executable(black_hole_app ${BLACK_HOLE_APP_SOURCES})

target_include_directories(black_hole_app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(black_hole_app PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
    glm::glm
)

include(CTest)

set(BLACK_HOLE_CORE_SOURCES
    src/core/FixedClock.cpp
    src/simulation/BlackHole.cpp
    src/simulation/ParticleSystem.cpp
    src/simulation/SpaceTimeGrid.cpp
    src/simulation/SimulationState.cpp
)

add_executable(black_hole_core_tests
    tests/BlackHoleTests.cpp
    ${BLACK_HOLE_CORE_SOURCES}
)

target_include_directories(black_hole_core_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

add_test(NAME black_hole_core_tests COMMAND black_hole_core_tests)
add_test(NAME task_7_static_tests
    COMMAND sh "${CMAKE_CURRENT_SOURCE_DIR}/tests/Task7StaticTests.sh"
)
