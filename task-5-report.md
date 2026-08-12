# Task 5 report

## Fix round 1

Os quatro gaps do review foram corrigidos sem alterar arquivos das Tasks 1–4.

- Lensing agora usa `lensingStars_`: um campo de 768 estrelas gerado uma vez
  no `Renderer` por um gerador determinístico com seed fixa (`0x5EED1234`). O
  modo não reutiliza as partículas do disco; as posições normalizadas são
  escaladas pelo raio de Schwarzschild no shader antes do desvio limitado.
- O modo de disco desenha o horizonte de eventos de forma explícita através de
  um point sprite circular centrado na origem (`horizon.vert`/`horizon.frag`).
  O fragment shader mascara a borda, descarta o exterior e emite preto opaco,
  sem cálculo de iluminação. Ele é desenhado sem depth test e sem blending
  após as partículas para preservar a silhueta escura.
- `disk.frag` aplica `brightnessMask` (`smoothstep(0.18, 0.42, vBrightness)`)
  antes de produzir alpha/glow e descarta os fragmentos abaixo do limiar ou
  fora do sprite.
- Cada modo encerra com `resetTransientRenderState()`, que desabilita blending
  e depth testing, restaura a escrita de depth e a função de blend padrão. A
  composição fullscreen também começa com esse estado limpo.

## Testes estáticos executados

- `sh tests/Task5StaticTests.sh` — PASS

O teste verifica a presença dos shaders de horizonte, campo de estrelas com
seed fixa, caminho de horizonte preto, máscara/`discard` de brilho e ao menos
um reset de estado para cada modo de renderização.

Não foi executada nem aguardada validação OpenGL interativa nesta rodada.
