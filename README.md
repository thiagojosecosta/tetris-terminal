# Tetris Terminal

<p align="center">
  <img src="https://img.shields.io/badge/Linguagem-C-00599C?logo=c&logoColor=white" alt="Linguagem: C">
  <img src="https://img.shields.io/badge/Compilador-GCC-A42E2B?logo=gnu&logoColor=white" alt="Compilador: GCC">
  <a href="https://github.com/thiagojosecosta/tetris-terminal/releases"><img src="https://img.shields.io/github/v/release/thiagojosecosta/tetris-terminal?label=Release&color=2EA043&logo=github" alt="Release"></a>
</p>

Uma recriação do Tetris em C, inspirada na primeira versão do jogo.

<p align="center">
  <img src="assets/menu.png" alt="Menu de nível do tetris-terminal" width="480">
  <br>
  <img src="assets/screenshot.png" alt="Partida do tetris-terminal rodando no terminal" width="480">
</p>

O Tetris original foi criado em 1984 por Alexey Pajitnov, no Centro de Computação da Academia de Ciências da União Soviética, num computador chamado Electronika 60. A máquina não tinha nenhuma capacidade gráfica, então o jogo era feito só de texto.

Escolhi o C porque foi a primeira linguagem de programação com que tive contato quando comecei na faculdade. A ideia do projeto é simplesmente praticar, escrevendo linha por linha, para não esquecer como é colocar a mão na massa. Na era do deslumbre com a IA, nada melhor do que voltar ao simples e funcional, feito com as próprias mãos. Por ser uma linguagem de nível mais baixo, sem muitas facilidades prontas, o C é ótimo para isso.

## Controles

No original, o jogo era controlado pelo teclado numérico (7 e 9 moviam, 8 girava, 4 acelerava e 5 mostrava a próxima peça).

Esta versão usa os seguintes controles:

| Tecla | Ação |
|---|---|
| ← → | Mover a peça |
| ↑ | Girar |
| ↓ | Acelerar a queda |
| Espaço | Derrubar a peça |
| H | Mostrar ou esconder a próxima peça |
| P | Pausar (continuar, voltar ao menu ou sair) |
| R | Jogar de novo |
| Q | Sair |

Ao abrir, o jogo mostra a tela de título e o menu de nível (0 a 9, escolhido com as setas ou os números, e Enter para jogar). Como no original, as informações da partida e a próxima peça ficam à esquerda do poço e a ajuda fica à direita. Quando duas ou mais linhas são completadas de uma vez, elas piscam e aparece DUPLA, TRIPLA ou TETRIS.

## Como jogar

O executável para Windows (10 ou superior) está disponível em **Releases**. Como ele não tem assinatura digital, o Windows pode exibir um aviso de segurança ao abrir: basta clicar em "Mais informações" e depois em "Executar assim mesmo".

Se preferir, você pode compilar o código você mesmo com o GCC:

```
gcc src/tetris-terminal.c -o tetris-terminal.exe -static
```

## Autor

Desenvolvido por **Thiago Costa** ([@thiagojosecosta](https://github.com/thiagojosecosta)), código livre para estudo e reutilização.

## Aviso

Tetris® é marca registrada da The Tetris Company. Este projeto é uma recriação independente para fins de estudo, sem fins comerciais.
