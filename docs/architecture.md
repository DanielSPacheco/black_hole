# Arquitetura

O projeto separa a simulação do sistema de janela e da API gráfica. Assim, o
núcleo pode ser testado sem GLFW ou OpenGL, enquanto a camada de apresentação
consome apenas o estado já calculado.

```text
teclado + mouse ─┐
                  ├──> InputController ────────────────┐
tempo de quadro ──┴──> FixedClock ── passos fixos ──────┼──> SimulationState
                                                        │        │
                                                        │        ├── BlackHole
                                                        │        ├── ParticleSystem
                                                        │        └── SpaceTimeGrid
                                                        │                 │ (somente dados)
                                                        └─────────────────┘
                                                                          │
                                                                          v
Camera ───────────────────────────────────────────────────────────> Renderer
                                                                          │
                                                                          v
                                                                  Overlay/Window
```

O fluxo operacional é **Input + FixedClock -> SimulationState -> Renderer ->
Overlay/Window**:

1. `InputController` transforma eventos GLFW em comandos: modo, pausa, reset,
   gravidade, órbita e zoom.
2. `FixedClock` limita o tempo de quadro e converte-o em passos de simulação de
   duração fixa.
3. `SimulationState` aplica esses passos ao `BlackHole`, `ParticleSystem` e
   `SpaceTimeGrid`, mantendo o modo e os flags compartilhados.
4. `Renderer` lê o estado e a `Camera`, seleciona o shader do modo e emite os
   comandos OpenGL.
5. `Overlay` relata modo, estado, FPS e valores físicos; `main.cpp` coordena a
   janela GLFW, troca de buffers e encerramento.

## Limites de dependência

`src/simulation/` e `src/core/` não incluem GLFW, GLEW ou cabeçalhos OpenGL.
`src/input/`, `src/render/`, `src/ui/` e `src/main.cpp` formam a borda de
apresentação. Essa separação mantém os testes do núcleo independentes de uma
janela e evita que recursos OpenGL sejam possuídos pela simulação.

## Recursos de renderização

`Renderer` é o dono dos VAOs, VBOs e programas de shader. Os arquivos em
`shaders/` usam GLSL 4.10; `tests/Task7StaticTests.sh` confirma a versão e a
presença de `main` em cada estágio, mas não substitui a compilação GLSL em um
contexto OpenGL real.

## Legado

`legacy/black_hole_prototype.cpp` contém o protótipo original monolítico. Ele
é mantido exclusivamente para recuperação e referência histórica e está fora
de todos os alvos CMake.
