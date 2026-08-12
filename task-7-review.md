# Task 7 — Revisão

## SPEC

### Escopo verificado

Foram lidos integralmente o item Task 7 do plano
(`docs/superpowers/plans/2026-08-08-black-hole-simulation.md`), `README.md`,
`docs/architecture.md`, `CMakeLists.txt`,
`legacy/black_hole_prototype.cpp`, `tests/Task7StaticTests.sh` e os dez
shaders GLSL (`*.vert`/`*.frag`). Também foram conferidos os pontos de
integração de controles, modos e shaders em `src/`, para verificar se a
documentação corresponde à implementação.

### Requisitos da especificação

| Item | Situação | Evidência |
| --- | --- | --- |
| Build documentado | Atendido estaticamente | README documenta Homebrew, `cmake -S . -B build`, `cmake --build build` e CTest. |
| OpenGL 4.3 | Atendido | README declara o requisito e os shaders usam `#version 430 core`; o legado também solicita contexto 4.3, mas não participa do build. |
| Controles e modos | Documentado e implementado | README lista `1/2/3`, `R`, Space, `G`, `W/S`, arrasto, scroll e Escape; `InputController` contém os respectivos mapeamentos. |
| Aproximação educativa e limitações | Atendido | README explica que Kerr, órbitas, grade, lente, horizonte e brilho são aproximações visuais. |
| Fluxo arquitetural | Atendido | `docs/architecture.md` mostra `Input + FixedClock -> SimulationState -> Renderer -> Overlay/Window` e a independência do núcleo. |
| Legado fora do CMake | Atendido | O protótipo está em `legacy/`; `CMakeLists.txt` lista apenas fontes de `src/` e testes. |
| Mídia | Não atendido | O README declara que ainda não existem capturas/GIF. O plano exigia pelo menos uma captura por modo ou GIF após validação interativa. |
| Verificação final executável | Não comprovada | A checagem estática passa, mas `cmake` e `ctest` não estão instalados neste ambiente. Não houve build, CTest ou validação interativa. |

## QUALITY

### Achados

1. **Médio — a entrega de mídia prevista no Task 7 está pendente.** O README
   expõe a ausência de capturas e o relatório anterior confirma que não houve
   validação interativa. Isso deve permanecer explicitamente como pendência,
   não como uma Task 7 totalmente concluída.

2. **Médio — o teste estático não valida os pontos mais importantes da
   especificação.** Ele confirma existência de arquivos, alguns comandos,
   nomes de componentes, ausência do protótipo no CMake e `#version`/`main` nos
   shaders. Não confirma a tabela completa de controles, a presença dos três
   modos no fluxo, a compilação/linkagem GLSL, bindings de atributos/uniforms,
   nem que os shaders sejam realmente carregados pelos alvos. O próprio
   `docs/architecture.md` reconhece que isso não substitui compilação GLSL
   real.

3. **Médio — a documentação de build é macOS/Homebrew-específica e o CMake
   usa descoberta rígida de pacotes.** `find_package(glfw3 CONFIG REQUIRED)` e
   `find_package(glm CONFIG REQUIRED)` dependem de arquivos de configuração
   fornecidos pelo gerenciador/instalação. Isso é compatível com o caminho
   documentado, mas a promessa do plano de estrutura adaptável para Linux não
   foi demonstrada nem documentada com comandos alternativos.

4. **Baixo — os comandos documentados não fixam configuração de build.** O
   plano usa `-DCMAKE_BUILD_TYPE=Debug` no primeiro configure, enquanto o
   README usa o configure padrão. Em geradores single-config isso normalmente
   funciona, mas torna o procedimento menos reproduzível entre ambientes.

5. **Baixo — o legado é corretamente isolado, mas não é um artefato compilável
   do projeto atual.** O arquivo preserva dependências, shaders embutidos e
   lógica monolítica histórica, incluindo caminho de compute shader e loop
   próprio. Isso é coerente com sua função de referência, porém a revisão não
   deve tratá-lo como evidência de funcionamento da implementação modular.

### Pontos positivos

- `CMakeLists.txt` separa claramente o executável, o alvo de testes do núcleo e
  o teste CTest estático; o legado não aparece nas fontes.
- A documentação é consistente ao declarar o núcleo sem GLFW/OpenGL e ao
  reservar `src/input`, `src/render`, `src/ui` e `main.cpp` para a borda de
  apresentação.
- Todos os shaders presentes têm GLSL 4.30 e `main`; os shaders específicos
  cobrem espaço-tempo, disco, horizonte, lente e composição fullscreen.
- O README documenta a limitação crítica do OpenGL nativo do macOS (em geral
  4.1), evitando prometer execução local onde o requisito 4.3 não é atendido.

## Verificações executadas

```text
sh tests/Task7StaticTests.sh
```

Resultado: `Task 7 static checks passed.`

Não foi possível executar:

```text
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Os comandos `cmake` e `ctest` não foram encontrados no ambiente. Portanto,
este relatório atesta a revisão estática e documental, mas não atesta build,
execução da aplicação, compilação real dos shaders, interação ou captura de
mídia.

## Conclusão

A especificação documental, a separação do legado e a integração do teste
estático estão em boa forma. A Task 7 fica **parcialmente verificada**: falta
capturar/referenciar a mídia prevista e repetir a verificação completa em um
ambiente com CMake, dependências OpenGL 4.3 e uma sessão interativa.
