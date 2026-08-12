# Task 3 report

Status inicial: os arquivos de Task 3 já existiam no workspace e foram preservados.

## Comandos planejados

```sh
g++ -std=c++17 -Isrc tests/FixedClockTest.cpp src/core/FixedClock.cpp -o /tmp/fixed_clock_test
/tmp/fixed_clock_test
g++ -std=c++17 -Isrc -c src/render/Camera.cpp -o /tmp/Camera.o
g++ -std=c++17 -Isrc -c src/input/InputController.cpp -o /tmp/InputController.o
```

Não será executado CMake, conforme solicitado.

## Limitações

- A compilação da câmera requer GLM.
- A compilação do controlador de entrada requer GLFW e as definições de `SimulationState`.
- Os includes de GLM/GLFW não foram encontrados nos caminhos padrão deste ambiente na inspeção inicial.
- O teste direto de `FixedClock` será independente de GLM, GLFW e janela gráfica.

Os resultados dos comandos serão registrados abaixo após a execução.

## Resultados

```text
$ g++ -std=c++17 -Isrc tests/FixedClockTest.cpp src/core/FixedClock.cpp -o /tmp/fixed_clock_test && /tmp/fixed_clock_test
exit 0

$ g++ -std=c++17 -Isrc tests/BlackHoleTests.cpp src/core/FixedClock.cpp src/simulation/BlackHole.cpp src/simulation/ParticleSystem.cpp src/simulation/SpaceTimeGrid.cpp src/simulation/SimulationState.cpp -o /tmp/black_hole_core_tests && /tmp/black_hole_core_tests
exit 0
All BlackHoleTests checks passed

$ g++ -std=c++17 -Isrc -c src/render/Camera.cpp -o /tmp/Camera.o
exit 1: fatal error: 'glm/glm.hpp' file not found

$ g++ -std=c++17 -Isrc -c src/input/InputController.cpp -o /tmp/InputController.o
exit 1: fatal error: 'glm/glm.hpp' file not found
```

No registro inicial, as implementações de `FixedClock`, `Camera` e `InputController` foram mantidas. O teste direto adicionado em `tests/FixedClockTest.cpp` confirmou dois passos de 1/120 s para um frame de 1/60 s, o limite de 0,25 s e a rejeição de duração inválida; as correções posteriores estão registradas abaixo.

## Fix round 1

- `Camera` não aceita mais alvo arbitrário: o construtor fixa `target_` em `(0, 0, 0)` e `setTarget` foi removido.
- `FixedClockTest` usa tolerância de `1e-12` para interpolação e cobre o resto fracionário de `0,5` passo.
- `InputController::handleCursorPosition` descarta `x` ou `y` não finitos antes de atualizar o estado do cursor.
- Não foram adicionados testes independentes de câmera/input: ambos exigem GLM; o controlador também depende de GLFW e de `SimulationState`. Esses headers não estão disponíveis no ambiente, como mostram as compilações diretas abaixo.

Comando executado:

```sh
g++ -std=c++17 -Isrc tests/FixedClockTest.cpp src/core/FixedClock.cpp -o /tmp/fixed_clock_test && /tmp/fixed_clock_test; echo "FixedClockTest exit=$?"
g++ -std=c++17 -Isrc tests/BlackHoleTests.cpp src/core/FixedClock.cpp src/simulation/BlackHole.cpp src/simulation/ParticleSystem.cpp src/simulation/SpaceTimeGrid.cpp src/simulation/SimulationState.cpp -o /tmp/black_hole_core_tests && /tmp/black_hole_core_tests; echo "BlackHoleTests exit=$?"
g++ -std=c++17 -Isrc -c src/render/Camera.cpp -o /tmp/Camera.o; echo "Camera compile exit=$?"
g++ -std=c++17 -Isrc -c src/input/InputController.cpp -o /tmp/InputController.o; echo "InputController compile exit=$?"
```

Saída:

```text
FixedClockTest exit=0
All BlackHoleTests checks passed
BlackHoleTests exit=0
In file included from src/render/Camera.cpp:1:
src/render/Camera.hpp:3:10: fatal error: 'glm/glm.hpp' file not found
    3 | #include <glm/glm.hpp>
      |          ^~~~~~~~~~~~~
1 error generated.
Camera compile exit=1
In file included from src/input/InputController.cpp:3:
src/render/Camera.hpp:3:10: fatal error: 'glm/glm.hpp' file not found
    3 | #include <glm/glm.hpp>
      |          ^~~~~~~~~~~~~
1 error generated.
InputController compile exit=1
```
