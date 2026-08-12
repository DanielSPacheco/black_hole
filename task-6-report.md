# Task 6 report

## Escopo implementado

- Adicionado `src/main.cpp` com inicialização de GLFW para contexto OpenGL
  4.3 core, inicialização de GLEW, diagnóstico de vendor/renderer/version e
  encerramento limpo.
- Integrados `SimulationState`, `Camera`, `InputController`, `Renderer`,
  `FixedClock` e `Overlay` no loop principal.
- Adicionado `src/ui/Overlay.hpp/.cpp`. Como não existe renderer de texto, o
  overlay fornece diagnóstico textual periódico no log com modo, estado,
  FPS, massa em unidades de `10^30 kg`, raio de Schwarzschild e controles.
- O callback de framebuffer atualiza o viewport do renderer.
- Atualizado `CMakeLists.txt` para compilar `main.cpp` e todos os `.cpp` atuais
  de `src/` no executável da aplicação.

## Verificação

- Não executei CMake, conforme solicitado.
- Não foram executadas operações de escrita/versionamento com Git nem alterados
  arquivos fora do escopo da Task 6.
