# Task 5 re-review — Fix round 1

## Resultado

**PASS — os quatro achados do review anterior estão endereçados no código.**
O teste documentado foi estático; não há validação OpenGL interativa ou
evidência de compilação/link dos shaders nesta rodada.

## Achados revisados

| Achado | Resultado | Evidência |
|---|---|---|
| Campo estelar determinístico separado | **ADDRESSED** | `Renderer` mantém `lensingStars_` separado das partículas do disco (`Renderer.hpp:35`); `initialize()` o preenche uma vez (`Renderer.cpp:53`) com seed fixa `0x5EED1234`, 768 estrelas (`Renderer.cpp:115-144`). `renderLensing()` usa exclusivamente esse buffer (`Renderer.cpp:289-295`). |
| Horizonte preto explícito | **ADDRESSED** | O renderer carrega `horizon.vert`/`horizon.frag` (`Renderer.cpp:45-47`) e desenha um point sprite centrado na origem depois do disco (`Renderer.cpp:252-280`), sem depth test nem blending. `horizon.frag` descarta fora do círculo e produz preto opaco, sem iluminação. |
| Threshold de brilho | **ADDRESSED** | `disk.frag` calcula `brightnessMask = smoothstep(0.18, 0.42, vBrightness)` e descarta valores abaixo do limiar, além de aplicar a máscara ao alpha/glow (`disk.frag:8-14`). |
| Depth/blending restaurado | **ADDRESSED** | `resetTransientRenderState()` desabilita blending e depth test, restaura `glDepthMask(GL_TRUE)` e `glBlendFunc(GL_ONE, GL_ZERO)` (`Renderer.cpp:147-152`). Ele é chamado no início de `render()` e ao final de cada um dos três modos (`Renderer.cpp:65`, `:178`, `:244`, `:316`). |

## New breakage

**Potential — raio do horizonte degenerado.** `horizon.vert` calcula o tamanho
do sprite diretamente com `uHorizonRadius`; ao contrário de `lensing.vert`, não
há clamp/fallback para raio zero ou inválido. Se o estado da simulação fornecer
um raio não positivo, o horizonte pode virar um ponto ou deixar de representar
a silhueta esperada. Não há evidência nos arquivos revisados de que esse caso
seja impossível.

Não identifiquei outra quebra nova diretamente causada pelo fix round 1. O
estado transitório relevante é limpo entre modos, e o campo estelar não
compartilha o buffer/atributos das partículas do disco.

## Verificação final

- Quatro achados: **4/4 ADDRESSED**.
- New breakage: **POTENTIAL**, sem confirmação dinâmica.
- Teste estático documentado em `task-5-report.md`: **PASS**.
- Validação OpenGL interativa/compilação efetiva dos shaders: **não executada**.

**PASS** para o escopo da revisão estática; **FAIL** se a aceitação exigir
validação dinâmica ou tratamento comprovado de raio de horizonte degenerado.
