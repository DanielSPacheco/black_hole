# Task 4 re-review — Fix round 1

## Resultado

**PASS**

## Verificação

- **uResolution — ADDRESSED:** é enviado por `Renderer::render` e usado em
  `fullscreen.frag` para calcular `centered` e a vinheta com correção de
  aspecto.
- **uView — ADDRESSED:** é enviado por `Renderer::render` e usado em
  `fullscreen.vert` via `inverse(uView)` para derivar `vCameraDirection`, que
  influencia a cor final no fragment shader.
- **uProjection — ADDRESSED:** é enviado por `Renderer::render` e usado em
  `fullscreen.vert` via `inverse(uProjection)` para derivar a direção da
  câmera usada pelo fullscreen pass.

## New breakage

Não identifiquei quebra nova óbvia na inspeção estática. `Renderer::resize`
mantém largura e altura pelo menos em 1, evitando divisão por zero no shader e
no cálculo do aspect ratio. Os uniforms são definidos depois de ativar o
programa correto.

Observação: `task-4-review.md` não está presente no workspace, portanto não
foi possível comparar diretamente com o documento da revisão anterior.

## Limitação

Não houve compilação ou execução OpenGL; a conclusão é baseada na inspeção dos
shaders, `Renderer` e `task-4-report.md`.
