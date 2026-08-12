# Simulação Interativa de Buraco Negro

Aplicação desktop em C++17 e OpenGL para explorar três visualizações
educativas de um buraco negro. A física é deliberadamente aproximada: a
aplicação privilegia legibilidade e interação, não uma solução numérica exata
da relatividade geral.

## Requisitos

- macOS com Homebrew, CMake, GLFW, GLEW e GLM;
- compilador C++17;
- GPU/driver com OpenGL 4.1 core profile;
- CMake 3.16 ou mais recente.

Para instalar as ferramentas no macOS com Homebrew:

```sh
brew install cmake glfw glew glm
```

> A aplicação usa OpenGL 4.1, compatível com o limite tradicional do driver
> nativo do macOS. Em versões recentes do macOS ou em hardware sem suporte,
> será necessário usar um driver compatível ou outra plataforma.

## Compilar e testar

No diretório raiz do projeto:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

O build padrão gera `black_hole_app` e `black_hole_core_tests`. Os testes CTest
incluem o núcleo independente de janela e a verificação estática da Task 7.

Para abrir a aplicação após um build bem-sucedido:

```sh
./build/black_hole_app
```

## Controles

| Entrada | Ação |
| --- | --- |
| `1` | modo espaço-tempo |
| `2` | modo disco de acreção |
| `3` | modo lente gravitacional |
| `R` | restaura o estado inicial determinístico |
| `Space` | pausa/retoma a simulação |
| `G` | ativa/desativa a gravidade visual das partículas |
| `W` / `S` | aproxima / afasta a câmera |
| botão esquerdo + arrastar | orbita a câmera em torno do centro |
| scroll | zoom fino |
| `Esc` | fecha a janela |

## Modos

- **Espaço-tempo:** mostra uma grade deformada ao redor do horizonte.
- **Disco de acreção:** mostra partículas determinísticas em órbitas
  aproximadas e o horizonte escuro.
- **Lente gravitacional:** faz ray marching por pixel, curvando a luz do disco
  de acreção ao redor do horizonte e formando o anel de fóton.

Os três modos usam o mesmo `SimulationState`; alternar o modo não reinicia a
massa, partículas, grade, relógio ou estado de pausa.

## Física e matemática

Todas as fórmulas abaixo são as efetivamente usadas no código (`src/simulation/`
e `shaders/`), não uma descrição genérica de relatividade geral.

**Raio de Schwarzschild** (`BlackHole::schwarzschildRadius`) define o horizonte
de eventos a partir da massa `M`:

```
r_s = 2GM / c²
```

Todas as outras distâncias do app (extensão da grade, órbitas do disco, passo
do ray marching) são expressas como múltiplos de `r_s`.

**Grade espaço-temporal** (`SpaceTimeGrid::rebuild`) não resolve a métrica de
Schwarzschild; usa um poço aproximado, estável para qualquer distância `d` ao
centro:

```
y(d) = -r_s · 1.25 / (1 + (d / r_s)²)
```

Isso produz a curvatura visual do "funil" sem singularidade numérica perto do
horizonte — a curva real de um diagrama de imersão de Schwarzschild cresce com
`√r`, mas essa forma exigiria recorte perto do horizonte para não divergir.

**Disco de acreção** (`ParticleSystem`) distribui partículas entre `1.25 r_s` e
`10 r_s` do centro, com velocidade orbital newtoniana (não relativística),
limitada a uma fração da velocidade da luz para evitar valores irreais perto
do horizonte:

```
v(r) = min(√(GM / r), 0.25 c)
```

A temperatura visual de cada partícula é `2500 + 9500 / m` (K), onde `m` é o
multiplicador do raio orbital (`r = m · r_s`) — quanto mais perto do horizonte,
mais quente e branca; quanto mais longe, mais fria e vermelha. É uma
aproximação simplificada (`∝ 1/r`) do perfil real de temperatura de um disco
de acreção (Shakura–Sunyaev, `∝ r^-3/4`), escolhida por clareza visual, não
por precisão astrofísica.

**Lente gravitacional** (`shaders/lensing.frag`) faz o ray marching de cada
pixel curvando a direção do raio a cada passo:

```
a = -1.5 · h² · p / |p|⁵
```

onde `p` é a posição do raio (em unidades de `r_s`, ou seja, `r_s = 1`) e `h =
p × v` é o momento angular específico do fóton, conservado ao longo do
trajeto. Essa é a forma vetorial da equação de órbita de fótons na métrica de
Schwarzschild (`d²u/dφ² + u = 1.5 r_s u²`, com `u = 1/r`), integrada
passo a passo em vez de resolvida analiticamente. Ela é exata o suficiente
para reproduzir a esfera de fótons em `r = 1.5 r_s` e o "anel" duplicado do
disco visto na captura de tela abaixo — sem precisar de compute shaders ou
integração geodésica completa em 4D.

## Limitações físicas

- A métrica de Kerr não é resolvida; o spin é apenas um parâmetro educativo.
- Órbitas, deformação da grade e lente gravitacional usam funções estáveis e
  limitadas para visualização, não integração relativística exata.
- O horizonte, a sombra e o brilho do disco são escolhas visuais, não medidas
  astrofísicas calibradas.
- O tempo fixo melhora a consistência entre taxas de quadros, mas não torna a
  simulação uma ferramenta científica.
- A renderização usa aproximações compatíveis com OpenGL 4.1; compute shaders
  não são obrigatórios na primeira versão.

## Estrutura

```text
src/core/        relógio fixo e configuração
src/input/       callbacks de teclado, mouse e scroll
src/simulation/  estado físico independente de GLFW/OpenGL
src/render/      câmera, programas GLSL e renderizador OpenGL
src/ui/          overlay de diagnóstico
shaders/         shaders GLSL 4.10
tests/           testes do núcleo e verificações estáticas
docs/            arquitetura e documentação de apoio
legacy/          protótipo monolítico original, fora do build
```

Veja [a arquitetura](docs/architecture.md) para o fluxo entre esses módulos.

## Mídia

### Espaço-tempo (`1`)

![Grade espaço-temporal deformada ao redor do horizonte](docs/media/space-time-grid.png)

A grade mostra a curvatura visual descrita em
[Física e matemática](#física-e-matemática): cada linha se aproxima do
horizonte seguindo `y(d) = -r_s · 1.25 / (1 + (d / r_s)²)`. O ponto preto no
centro é o horizonte de eventos.

### Disco de acreção (`2`)

![Partículas em órbita ao redor do horizonte, coloridas por temperatura](docs/media/accretion-disk.png)

Cada ponto é uma partícula do `ParticleSystem` orbitando entre `1.25 r_s` e
`10 r_s` com velocidade newtoniana. A cor vem da temperatura aproximada
`2500 + 9500 / m`: partículas próximas do horizonte (à esquerda e à direita do
centro, nesta captura) tendem ao branco/amarelo; as mais distantes, ao
vermelho.

### Lente gravitacional (`3`)

![Disco de acreção dobrado pela lente gravitacional, com anel de fóton visível ao redor do horizonte](docs/media/gravitational-lensing.png)

Resultado do ray marching em `shaders/lensing.frag`: a luz do disco é curvada
pela gravidade e cruza o plano do disco mais de uma vez antes de escapar,
formando o anel de fóton que envolve a sombra preta do horizonte — o mesmo
efeito visual de renderizadores de buraco negro por geodésica (ex.
[kavan010/black_hole](https://github.com/kavan010/black_hole)), aqui obtido
sem compute shaders para manter compatibilidade com OpenGL 4.1 no macOS.

## Protótipo original

O arquivo monolítico inicial foi preservado de forma recuperável em
`legacy/black_hole_prototype.cpp`. Ele é uma referência histórica e não é
compilado pelo CMake; a implementação mantida está em `src/`.
