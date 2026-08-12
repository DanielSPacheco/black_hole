# Task 7 — Relatório

## Entrega

- Criados `README.md` e `docs/architecture.md` com requisitos, build, testes,
  controles, modos, limitações e fluxo arquitetural.
- Preservado o protótipo monolítico como
  `legacy/black_hole_prototype.cpp`, identificado no próprio arquivo como o
  protótipo original e excluído de todos os alvos CMake.
- Atualizado `CMakeLists.txt`: o aplicativo agora participa do build padrão e
  CTest registra `task_7_static_tests`.
- Adicionado `tests/Task7StaticTests.sh`, que verifica a migração, a
  documentação e a estrutura básica de todos os shaders GLSL 4.30.

## Comandos executados

```text
sh tests/Task7StaticTests.sh
```

Resultado inicial esperado: falhou porque `README.md` ainda não existia.

```text
mkdir -p legacy && mv black_hole.cpp legacy/black_hole_prototype.cpp
sh tests/Task7StaticTests.sh
```

Resultado intermediário: a verificação de documentação e shaders passou.

```text
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Os três comandos não puderam ser executados: o shell retornou `command not
found` para `cmake` e `ctest` (código de saída 127). Nenhuma ferramenta ou
dependência foi instalada.

```text
sh tests/Task7StaticTests.sh
```

Resultado final: passou depois que este relatório foi criado e incluído na
verificação estática.

## Limitações

- Não foi possível configurar, compilar ou executar CTest neste ambiente pela
  ausência de CMake/CTest.
- Não há validador GLSL instalado; a checagem adicionada é estática e não
  substitui a compilação dos shaders em um contexto OpenGL.
- Não foram capturadas imagens ou GIF: não houve aplicação executável nem
  validação interativa disponível neste ambiente.
- Embora os pré-requisitos possam ser instalados no macOS, o OpenGL nativo da
  Apple normalmente expõe no máximo 4.1. A aplicação solicita OpenGL 4.3, por
  isso requer uma plataforma ou driver compatível para executar.
- Nenhum comando Git foi usado.
