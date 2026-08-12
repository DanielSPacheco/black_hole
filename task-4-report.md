# Task 4 report

Criados:

- `src/render/ShaderProgram.hpp/.cpp`
- `src/render/Renderer.hpp/.cpp`
- `shaders/fullscreen.vert/.frag`

Implementação mínima:

- compilação de shaders vertex, fragment e compute com logs completos de compilação/linkagem e caminho do arquivo;
- falhas retornam `false` e não deixam program inválido ativo;
- `ShaderProgram` possui ownership exclusivo do program OpenGL;
- `Renderer` possui ownership do VAO/VBO fullscreen e libera todos os recursos em `shutdown()`/destrutor;
- `initialize`, `resize`, `render` e `shutdown`, incluindo viewport, clear near-black violet, uniforms de tempo/resolução/matrizes e fullscreen triangle;
- shaders GLSL 4.30 para fundo com vinheta e pulso sutil.

Diagnóstico: não executei CMake nem tentei compilar, conforme solicitado; GLFW, GLM, GLEW e OpenGL não estão instalados neste ambiente.

## Fix round 1

- `uResolution` agora participa do cálculo da vinheta usando coordenadas de
  framebuffer com correção de aspecto.
- `uView` e `uProjection` agora são declarados no vertex shader, usados para
  derivar a direção da câmera e consumidos pelo gradiente sutil do fundo.
- `Renderer::render` permanece alinhado com os quatro uniforms ativos; não há
  uniforms declarados sem uso no programa fullscreen.

Comandos executados:

- `sed`/`rg` para revisar `task-4-report.md`, shaders, `ShaderProgram` e
  `Renderer`.
- inspeção estática dos usos de `uTime`, `uResolution`, `uView` e `uProjection`.

Limitações:

- CMake e compilação não foram executados, conforme solicitado.
- Não foi possível validar a compilação/linkagem GLSL em runtime porque as
  dependências OpenGL/GLFW/GLM/GLEW não estão instaladas neste ambiente.
