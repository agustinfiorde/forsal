[Español](README.md) · [English](en.md) · **Português** · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Tela 12864: conectores e ligação

Os conectores estão na orientação confirmada: EXP1 e EXP2 girados 180 graus em relação ao desenho da BigTreeTech. Cada célula é um pino do conector da tela.

O firmware só atribui um pino do Arduino aos sinais que usa. No EXP1 são 5V, GND, relógio, dados, CS, clique e buzzer. No EXP2 são GND, encoder A e encoder B. Os outros nomes ficam no conector e não vão a um pino do Mega.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Ligação ao Mega

O sketch compilado é `BOARD_MEGA`. Esses números são pinos do Mega, ligados direto a partir da tela.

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

## Célula ao HX711

A célula é do tipo S. O firmware lê o canal A do HX711, com ganho 128. B+ e B− não são usados.

O firmware não nomeia as cores do cabo. Manda a serigrafia da célula. A convenção habitual destas células, se não houver outra legenda, é a de baixo.

| Cabo habitual | Terminal do HX711 |
| --- | --- |
| Vermelho | E+ |
| Preto | E− |
| Verde | A+ |
| Branco | A− |

## HX711 ao Mega

Estes são os pinos de `BOARD_MEGA` em `forsal/forsal.ino`.

| Terminal do HX711 | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |
