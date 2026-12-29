# Olhinhos no controle remoto

Dois olhos desenhados num LCD1602 com Arduino UNO, que olham para os lados e piscam quando chega um sinal infravermelho. O sinal pode vir do controle do kit ou de um Flipper Zero que gravou as teclas.

![Flipper Zero mexendo os olhos na tela do LCD](midia/flipper.gif)

O [vídeo completo](midia/demonstracao.mp4) mostra primeiro o controle e depois o Flipper.

## Como funciona

Cada tecla do controle envia um número piscando uma luz que a gente não vê. O receptor entrega esse número ao Arduino, que escolhe o desenho dos olhos.

| Tecla | No Arduino (decimal) | No Flipper (hexadecimal) | Olhos |
|---|---|---|---|
| Esquerda | `8` | `08` | Olham para a esquerda |
| Direita | `90` | `5A` | Olham para a direita |
| OK | `28` | `1C` | Piscam |

## Peças

- Arduino UNO R3 (usei um compatível)
- LCD1602 de 16 pinos, sem módulo I2C
- Receptor infravermelho em plaquinha, com `S` e `-` escritos
- Controle remoto infravermelho do kit
- Potenciômetro de 10 kΩ, para o contraste da tela
- Resistor de 220 Ω, para a luz de fundo
- Protoboard e jumpers
- Flipper Zero, só para a parte do replay

## Ligação

Monte com o USB desconectado.

![Montagem na protoboard, com o controle e o Flipper Zero](midia/montagem.jpg)

O LED, o botão e o sensor de luz que aparecem na foto são de outros testes e não fazem parte deste projeto.

| LCD1602 | Vai para |
|---|---|
| 1 (`VSS`) | GND |
| 2 (`VDD`) | 5V |
| 3 (`V0`) | Perna do meio do potenciômetro (as outras duas vão em 5V e GND) |
| 4 (`RS`) | Pino 12 |
| 5 (`RW`) | GND |
| 6 (`E`) | Pino 11 |
| 11 (`D4`) | Pino 5 |
| 12 (`D5`) | Pino 4 |
| 13 (`D6`) | Pino 3 |
| 14 (`D7`) | Pino 2 |
| 15 (`A`) | 5V, passando pelo resistor de 220 Ω |
| 16 (`K`) | GND |

| Receptor IR | Vai para |
|---|---|
| `S` | Pino 8 |
| Meio | 5V |
| `-` | GND |

A ordem das pernas do receptor muda de um modelo para outro. Siga o que está escrito na sua plaquinha, porque inverter a alimentação pode queimar a peça.

## Como rodar

1. Na Arduino IDE, instale a biblioteca `IRremote` (testei com a 4.7.1).
2. Abra `olhos-controle/olhos-controle.ino`, escolha a placa `Arduino Uno` e envie.
3. Aperte esquerda, direita e OK.

Se o seu controle for outro, os números também serão. Envie antes o `controle/controle.ino`, abra o Monitor Serial em 9600 baud, anote o número de cada tecla e troque o 8, o 90 e o 28 no `olhos-controle`.

## Com o Flipper Zero

1. Em `Infrared` > `Learn New Remote`, aponte o controle para o Flipper e aperte a tecla.
2. Confira se o `Command` bate com a tabela acima e salve.
3. Repita para as outras teclas.
4. Em `Saved Remotes`, abra o controle salvo e envie as teclas apontando para o receptor.

O nome disso é replay attack: gravar um sinal legítimo e repetir depois. O receptor só lê o número e não tem como saber quem enviou. Usei apenas o meu controle e a minha placa.

## Limites conhecidos

- O código compara só o comando e ignora o endereço do sinal. Outro controle que envie 8, 90 ou 28 também mexe os olhos.
- Depois de cada tecla, o Arduino passa 500 ms sem ler novos sinais, por causa do `delay`.

## Estrutura

```
arduino-olhinhos-ir/
├── README.md
├── controle/
│   └── controle.ino          mostra o número de cada tecla
├── midia/                    fotos, GIF e vídeo
└── olhos-controle/
    └── olhos-controle.ino    os olhos obedecendo ao controle
```

## Bancada

![Flipper Zero aceso na bancada, com a luz azul do LCD no canto](midia/bancada.jpg)
