[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · **Français** · [Hindi](hi.md)

# Écran 12864 : connecteurs et câblage

Les connecteurs sont dans l'orientation confirmée : EXP1 et EXP2 tournés de 180 degrés par rapport au dessin BigTreeTech. Chaque case est une broche du connecteur de l'écran.

Le firmware n'attribue une broche Arduino qu'aux signaux qu'il utilise. Sur EXP1 : 5V, GND, horloge, données, CS, clic et buzzer. Sur EXP2 : GND, encodeur A et encodeur B. Les autres noms restent sur le connecteur et ne vont pas vers une broche du Mega ni de l'Uno.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Connexion au Mega

Le sketch compilé est `BOARD_RAMPS_MEGA`. Ces numéros sont des broches du Mega, câblées directement depuis l'écran.

| Signal | Mega |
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

SCK, SS, MOSI, MISO, RST et SD restent sur le connecteur et ne sont pas câblés au Mega.

## Connexion à l'Uno

`BOARD_UNO` est dans le code comme câblage de référence. Le sketch compilé aujourd'hui est celui du Mega. Pour utiliser ce tableau, laissez seul `BOARD_UNO` actif.

| Signal | Uno |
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

SCK, SS, MOSI, MISO, RST et SD ne sont pas câblés à l'Uno non plus. Cette compilation n'inclut pas la microSD.
