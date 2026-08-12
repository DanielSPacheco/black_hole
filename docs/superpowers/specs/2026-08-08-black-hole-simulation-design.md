# Simulação Interativa de Buraco Negro — Design

## Objetivo

Criar uma aplicação desktop em C++/OpenGL que permita explorar visualmente uma simulação educativa de buraco negro. O projeto terá uma apresentação forte para portfólio, mas deixará claras as aproximações físicas utilizadas.

A primeira etapa será a aplicação nativa. Uma versão web poderá reutilizar os conceitos e a lógica da simulação em uma etapa posterior.

## Direção escolhida

O projeto terá equilíbrio entre rigor educativo e impacto visual. A interação será feita principalmente por teclado e mouse, sem depender de um painel de controles pesado.

## Arquitetura

O código será dividido em módulos com responsabilidades claras:

- `src/core`: tempo, configuração e utilitários matemáticos.
- `src/simulation`: buraco negro, partículas, disco de acreção e deformação do espaço-tempo.
- `src/renderer`: buffers, shaders, texturas e renderização.
- `src/input`: mapeamento de teclado e mouse.
- `src/ui`: overlay mínimo com modo, FPS, estado e indicadores físicos.
- `shaders/`: shaders organizados por finalidade.
- `assets/`: fontes ou outros recursos visuais, quando necessários.
- `CMakeLists.txt`: build reproduzível.

O `main` inicializará a aplicação e coordenará o ciclo principal. A simulação não dependerá diretamente de GLFW ou OpenGL, permitindo reaproveitamento futuro na versão web.

## Modos de visualização

Os modos compartilharão o mesmo estado físico do buraco negro:

1. `SPACE_TIME`: malha deformada radialmente em torno do centro.
2. `ACCRETION_DISK`: partículas e matéria orbitando em um disco luminoso.
3. `LENSING`: estrelas e partículas com desvio visual aproximado ao redor do horizonte.

A troca de modo será uma troca de visualização, e não uma mudança para cenas desconectadas.

## Interação

- `1`, `2`, `3`: alternar os modos.
- `R`: reiniciar a simulação.
- `Space`: pausar ou continuar.
- `G`: ativar ou desativar a gravidade visual nas partículas.
- `W`/`S`: aproximar ou afastar a câmera.
- Botão esquerdo + arrastar: orbitar a câmera.
- Scroll: zoom fino.
- `Esc`: sair.

O overlay exibirá modo atual, FPS, estado da simulação, massa normalizada, raio de Schwarzschild e atalhos principais. A câmera terá limites para impedir que atravesse o horizonte ou se afaste a ponto de perder a cena.

A simulação usará tempo fixo para manter comportamento consistente em diferentes taxas de frames.

## Física e identidade visual

A cena será inspirada em um buraco negro de Kerr, usando aproximações controladas para manter desempenho e legibilidade. Não será apresentada como uma solução relativística exata.

Elementos principais:

- horizonte de eventos escuro e sem iluminação;
- sombra gravitacional visualmente ampliada;
- disco de acreção com partículas em órbita;
- gradiente de temperatura azul/branco nas regiões internas e laranja/vermelho nas externas;
- malha espaço-temporal mais densa visualmente perto do centro;
- lente gravitacional aproximada;
- estrelas de fundo geradas deterministicamente.

A identidade visual usará fundo quase preto, tons âmbar e violeta, linhas finas na malha e bloom moderado.

## Build e compatibilidade

- CMake como sistema de build.
- OpenGL 4.3 como requisito inicial, devido ao uso de compute shaders.
- GLFW para janela e entrada.
- GLEW para extensões OpenGL.
- GLM para matemática vetorial e matricial.

A inicialização verificará o suporte da GPU e exibirá mensagens claras se OpenGL 4.3 não estiver disponível. A primeira validação será no macOS, mantendo a estrutura adaptável para Linux.

## Testes e validação

- teste unitário do cálculo do raio de Schwarzschild;
- teste de estabilidade das órbitas durante alguns passos;
- teste de troca de modos;
- validação de compilação dos shaders;
- teste manual de câmera, pausa, reset e alternância de visualizações;
- captura de imagem ou GIF para documentação.

## Entrega da primeira versão

O repositório deverá conter:

- aplicação funcional e modular;
- README com arquitetura, build e controles;
- diagrama simples da arquitetura;
- seção de limitações físicas;
- screenshots ou GIF da simulação.

## Fora do escopo inicial

- solução relativística numericamente exata;
- sistema completo de cenas ou engine própria;
- interface web na primeira etapa;
- dependências binárias incluídas no repositório.
