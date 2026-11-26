[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · **Français** · [Hindi](hi.md)

# Cellule de charge, HX711 et Mega

La cellule est de type S. Le firmware lit le canal A du HX711, gain 128. B+ et B− ne sont pas utilisés.

Le firmware ne nomme pas les couleurs du câble. C'est le marquage de la cellule qui compte. Les couleurs habituelles de ces cellules, s'il n'y a pas d'autre légende, sont ci-dessous.

## Cellule vers le HX711

| Câble habituel | Borne du HX711 |
| --- | --- |
| Rouge | E+ |
| Noir | E− |
| Vert | A+ |
| Blanc | A− |

## HX711 vers le Mega

Ce sont les broches de `BOARD_RAMPS_MEGA` dans `forsal/forsal.ino`.

| Borne du HX711 | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## HX711 vers l'Uno

Même cellule et mêmes bornes du module. Les broches sont celles de `BOARD_UNO`.

| Borne du HX711 | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
