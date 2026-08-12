# Task 5 review

## Resultado

**FAIL — implementação parcial.** As interfaces e o caminho básico de
renderização existem, mas há requisitos visuais e de isolamento de estado que
não estão atendidos.

## Verificação

| Critério | Resultado | Evidência |
|---|---|---|
| Métodos de renderização existem | PASS | `Renderer.hpp:29-31` declara `renderSpaceTime`, `renderAccretionDisk` e `renderLensing`; `Renderer.cpp:96-105` despacha pelo `ViewMode`. |
| `SimulationState`, grid e partículas são usados | PASS | `Renderer.cpp:132-137` consome `spaceTimeGrid().vertices()`; `:159-165` consome posições, temperatura e brilho das partículas; `:198-203` consome partículas no lensing; `:185-188` usa tempo e raio do buraco negro. |
| Malha com `GL_LINES` e depth test | PASS | `Renderer.cpp:148-152` habilita depth testing e chama `glDrawArrays(GL_LINES, ...)`. |
| Disco com `GL_POINTS`, temperatura e brilho | PASS | `Renderer.cpp:160-178,190` envia os atributos e desenha pontos; `disk.vert:19` usa brilho no tamanho e `disk.frag:10-12` usa temperatura/brilho na cor e alpha. |
| Lensing com deslocamento finito | PASS | `lensing.vert:11-14` protege o raio por `max(..., 0.0001)` e limita o deslocamento por `min(uMaxDisplacement, ...)`; `Renderer.cpp:215-216` fornece o limite. |
| Campo estelar determinístico para lensing | FAIL | `Renderer.cpp:197-203` transforma as partículas do disco em estrelas. Não há geração/carga de um campo estelar determinístico separado, como exigido no passo 3 do plano. |
| Horizonte preto, sem iluminação, no disco | FAIL | O plano exige desenhar um disco/esfera preta não iluminada, mas o renderer só desenha partículas (`Renderer.cpp:190`) e os shaders não têm geometria ou caminho de horizonte explícito. `uHorizonRadius` é enviado, porém apenas neutralizado por `0.0 * uHorizonRadius` em `disk.vert:19`. |
| Glow com limiar de brilho | FAIL | Embora haja blending aditivo (`Renderer.cpp:180-181`), `disk.frag:12` calcula alpha diretamente de `vBrightness`; não existe brightness threshold/máscara de limiar nos fragment shaders. |
| Depth/blending state reset | FAIL | Blending é desabilitado ao fim dos modos de pontos (`Renderer.cpp:193,220`), mas depth testing é habilitado em todos os modos (`:148,179,211`) e nunca é desabilitado/restaurado. Assim, o estado permanece ativo para a composição fullscreen e para a próxima passagem. |

## Observações de qualidade

- O `task-5-report.md` declara que lensing usa “estrelas derivadas do estado de partículas”; isso confirma o desvio em relação ao requisito de campo estelar determinístico, não uma validação do requisito.
- O relatório também informa que CMake, compilação e validação OpenGL não foram executados. Portanto, não há evidência dinâmica de compilação/link dos shaders ou de interação entre modos.
- Não foi encontrado um arquivo separado chamado `SPEC` ou `QUALITY`; esta revisão usa a especificação em `docs/superpowers/specs/2026-08-08-black-hole-simulation-design.md`, os critérios de Task 5 no plano e `tests/Task5StaticTests.sh`. O teste estático cobre presença/strings básicas, mas não detecta os quatro gaps acima.

## Conclusão

Os requisitos estruturais principais passam, incluindo métodos, consumo dos
dados compartilhados, primitivas OpenGL, atributos de temperatura/brilho e
limite finito do lensing. Task 5 deve permanecer **FAIL** até que sejam
implementados o campo estelar determinístico, o horizonte preto explícito, o
limiar de brilho e a restauração completa do estado depth/blending; depois,
deve ser feita compilação e validação interativa dos três modos.
