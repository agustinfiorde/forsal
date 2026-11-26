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

Le sketch compilé est `BOARD_MEGA`. Ces numéros sont des broches du Mega, câblées directement depuis l'écran.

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

## Cellule vers le HX711

La cellule est de type S. Le firmware lit le canal A du HX711, gain 128. B+ et B− ne sont pas utilisés.

Le firmware ne nomme pas les couleurs du câble. C'est le marquage de la cellule qui compte. Les couleurs habituelles de ces cellules, s'il n'y a pas d'autre légende, sont ci-dessous.

| Câble habituel | Borne du HX711 |
| --- | --- |
| Rouge | E+ |
| Noir | E− |
| Vert | A+ |
| Blanc | A− |

## HX711 vers le Mega

Ce sont les broches de `BOARD_MEGA` dans `forsal/forsal.ino`.

| Borne du HX711 | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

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

## HX711 vers l'Uno

Même cellule et mêmes bornes du module. Les broches sont celles de `BOARD_UNO`.

| Borne du HX711 | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
