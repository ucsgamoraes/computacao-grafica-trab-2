# Xadrez 3D — Trabalho 3 (Iluminação e Sombras)

Trabalho de Computação Gráfica em C++11 e OpenGL 3.3 Core. A cena contém um tabuleiro 8×8, 32 peças organizadas em classes próprias (`Peao`, `Torre`, `Cavalo`, `Bispo`, `Dama` e `Rei`), texturas aplicadas às partes das peças (`madeira.jpg` e `detalhe.jpg`), iluminação Ambiente, Difusa e Especular com cálculo de normais, dois modos de controle da luz (alternados com a tecla `L`) e sombras em tempo real com Shadow Mapping.

## Compilar e rodar com Makefile (Linux e macOS)

```bash
make        # compila o executavel em bin/Xadrez3D
make run    # compila (se necessario) e executa
make clean  # remove objetos e executavel
```

### Dependências

- **Linux (Debian/Ubuntu)**:
  ```bash
  sudo apt install build-essential libglfw3-dev libglew-dev
  ```
- **Linux (Arch)**:
  ```bash
  sudo pacman -S --needed base-devel mesa glfw-x11 glew
  ```
- **macOS (Homebrew)**:
  ```bash
  brew install glfw glew
  ```

A biblioteca GLM já está incluída em `libs/glm/`.

## Abrir pelo Code::Blocks

Abra `Xadrez3D.cbp`, escolha o target do seu sistema (**Linux Debug**, **Linux Release**, **Windows Debug** ou **Windows Release**) e use **Build and run (F9)**.

## Controles

| Entrada | Ação |
| --- | --- |
| `W` / `S` | Caminhar com a câmera para frente / trás |
| `A` / `D` | Caminhar lateralmente |
| `Setas` | Orientar a câmera |
| `Q` / `Z` | Subir / descer a câmera |
| `L` | Alternar modo da luz (Órbita circular com Y fixo ↔ Manual) |
| `T` / `G` / `F` / `H` | Mover a luz horizontalmente (no modo manual) |
| `R` / `V` | Subir / descer a luz (no modo manual) |
| `Clique esquerdo` | Selecionar uma peça e, no segundo clique, mover para a casa |
| `Clique direito` | Cancelar seleção |
| `Esc` | Fechar a janela |

## Estrutura do projeto

- **Janela e cena**: `Application`, `Camera`, `Tabuleiro`, `Interacao`
- **Geometria e normais**: `Object`, `Mesh`, `Cube`, `Primitivas` (`Cilindro`, `Esfera`, `Prisma`, `Cone`)
- **Hierarquia de peças**: classe base `Peca` e subclasses `Peao`, `Torre`, `Cavalo`, `Bispo`, `Dama` e `Rei`
- **Iluminação e sombras**: `Luz` (órbita circular e controle manual) e `Sombra` (FBO de profundidade baseado no tutorial de Shadow Mapping do LearnOpenGL)
- **Shaders**: `cena.vert`, `cor.frag`, `textura.frag`, `sombra.vert`, `sombra.frag`, `luz.frag`
- **Texturas**: `res/images/madeira.jpg` (corpo das peças e base) e `res/images/detalhe.jpg` (detalhes/enfeites das peças)
