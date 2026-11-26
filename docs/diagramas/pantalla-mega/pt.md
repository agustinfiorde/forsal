[Español](README.md) · [English](en.md) · **Português** · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Tela 12864: conectores e ligação

Os conectores estão na orientação confirmada: EXP1 e EXP2 girados 180 graus em relação ao desenho da BigTreeTech. Cada célula é um pino do conector da tela.

O firmware só atribui um pino do Arduino aos sinais que usa. No EXP1 são 5V, GND, relógio, dados, CS, clique e buzzer. No EXP2 são GND, encoder A e encoder B. Os outros nomes ficam no conector e não vão a um pino do Mega nem do Uno.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Ligação ao Mega

O sketch compilado é `BOARD_RAMPS_MEGA`. Esses números são pinos do Mega, ligados direto a partir da tela.

| Sinal | Mega |
| --- | --- |
| 5V | 5V |
| GND | GND |
| CLK | D23 |
| DATA | D17 |
| CS | D16 |
| Click | D35 |
| Buzzer | D37 |
| Encoder A | D31 |
| Encoder B | D33 |

SCK, SS, MOSI, MISO, RST e SD ficam no conector e não são ligados ao Mega.

## Ligação ao Uno

`BOARD_UNO` está no código como ligação de referência. O sketch que compila hoje é o do Mega. Para usar esta tabela, deixe ativo só `BOARD_UNO`.

| Sinal | Uno |
| --- | --- |
| 5V | 5V |
| GND | GND |
| CLK | D13 |
| DATA | D11 |
| CS | D10 |
| Click | D4 |
| Buzzer | D5 |
| Encoder A | D2 |
| Encoder B | D3 |

SCK, SS, MOSI, MISO, RST e SD também não são ligados ao Uno. Esta compilação não inclui o microSD.
