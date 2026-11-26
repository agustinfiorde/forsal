[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · **Deutsch** · [Français](fr.md) · [Hindi](hi.md)

# Wägezelle, HX711 und Mega

Die Zelle ist eine S-Type. Die Firmware liest Kanal A des HX711 mit Verstärkung 128. B+ und B− werden nicht benutzt.

Die Firmware benennt die Kabelfarben nicht. Es gilt der Aufdruck der Zelle. Die üblichen Farben dieser Zellen, wenn keine andere Beschriftung dabei ist, stehen unten.

## Zelle zum HX711

| Übliches Kabel | HX711-Klemme |
| --- | --- |
| Rot | E+ |
| Schwarz | E− |
| Grün | A+ |
| Weiß | A− |

## HX711 zum Mega

Das sind die Pins von `BOARD_RAMPS_MEGA` in `forsal/forsal.ino`.

| HX711-Klemme | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## HX711 zum Uno

Dieselbe Zelle und dieselben Klemmen des Moduls. Die Pins sind die von `BOARD_UNO`.

| HX711-Klemme | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
