[Español](README.md) · [English](en.md) · [Português](pt.md) · **Català** · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Pantalla 12864: connectors i cablejat

Els connectors estan en l'orientació confirmada: EXP1 i EXP2 girats 180 graus respecte del dibuix de BigTreeTech. Cada cel·la és un pin del connector de la pantalla.

El firmware només assigna un pin d'Arduino als senyals que fa servir. A EXP1 són 5V, GND, rellotge, dades, CS, clic i buzzer. A EXP2 són GND, encoder A i encoder B. La resta queda al connector i no va a un pin del Mega ni de l'Uno.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Connexió al Mega

L'sketch compilat és `BOARD_RAMPS_MEGA`. Aquests números són pins del Mega, cablejats directament des de la pantalla.

| Senyal | Mega |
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

SCK, SS, MOSI, MISO, RST i SD queden al connector i no es cablegen al Mega.

## Connexió a l'Uno

`BOARD_UNO` és al codi com a cablejat de referència. L'sketch que es compila avui és el del Mega. Per fer servir aquesta taula, deixa actiu només `BOARD_UNO`.

| Senyal | Uno |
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

SCK, SS, MOSI, MISO, RST i SD tampoc es cablegen a l'Uno. Aquesta compilació no inclou la microSD.
