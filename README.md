# 🏎️ Rock N Roll Racing (Clone em C)

Projeto final desenvolvido para a cadeira de Algoritmos. Trata-se de um jogo de corrida top-down 2D inspirado no clássico "Rock N Roll Racing", construído inteiramente na linguagem C utilizando a biblioteca gráfica [Raylib](https://www.raylib.com/).

## 🎮 Sobre o Jogo

Neste jogo, você enfrenta um oponente controlado pela máquina em três pistas de dificuldades diferentes. O objetivo é completar 4 voltas antes do adversário ou eliminar a concorrência utilizando os itens espalhados pelo mapa.

### ✨ Funcionalidades e Mecânicas
* **Física e Movimentação:** Sistema de aceleração, freio, atrito e rotação de vetores para uma dirigibilidade fluida.
* **Sistema de Itens:** Caixas misteriosas (`?`) que concedem vantagens aleatórias:
  * 🔴 **Arma (A):** Dispara projéteis que causam dano e param o adversário.
  * 🔵 **Escudo (E):** Protege contra danos temporariamente.
  * 🟠 **Bomba (B):** Deixa uma armadilha na pista que explode ao contato.
  * 🟢 **Velocidade (V):** Concede um *boost* de aceleração temporário.
* **Inteligência Artificial (Inimigo):** O carro inimigo possui um sistema de *raycasting* (sensores frontais e laterais) para detectar paredes, desviar de obstáculos e usar itens automaticamente contra o jogador.
* **Sistema de Save/Load:** Possibilidade de salvar o estado atual do jogo e carregar posteriormente lendo/escrevendo dados em arquivos binários.

## 🛠️ Tecnologias Utilizadas

* **Linguagem:** C
* **Biblioteca Gráfica/Áudio:** Raylib
* **Ambiente de Desenvolvimento:** Code::Blocks / GCC

## ⚙️ Como Compilar e Rodar

Como o projeto utiliza a biblioteca Raylib, é necessário tê-la configurada no seu ambiente C/C++ para compilar o código-fonte.

### Pelo Code::Blocks (Recomendado)
1. Certifique-se de ter a [Raylib instalada e configurada](https://github.com/raysan5/raylib/wiki/Working-on-Windows) no seu Code::Blocks.
2. Clone este repositório: `git clone https://github.com/SEU_USUARIO/SEU_REPOSITORIO.git`
3. Abra o arquivo de projeto `Jogo.cbp`.
4. Clique em **Build and run** (F9).

## ⌨️ Controles

* **W / Seta para Cima:** Acelerar
* **S / Seta para Baixo:** Frear / Ré
* **A / Seta para Esquerda:** Virar para a esquerda
* **D / Seta para Direita:** Virar para a direita
* **Espaço:** Usar item do inventário
* **1, 2, 3:** Selecionar a pista (no menu principal)
* **S / C:** Salvar jogo / Carregar jogo (no menu principal)
* **Q:** Sair do jogo
* **P:** Voltar ao menu principal durante a corrida

---
*Desenvolvido como projeto acadêmico de Algoritmos.*
