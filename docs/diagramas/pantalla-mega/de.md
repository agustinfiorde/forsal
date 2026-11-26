[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · **Deutsch** · [Français](fr.md) · [Hindi](hi.md)

# Display 12864: Stecker und Verdrahtung

Die Stecker stehen in der bestätigten Ausrichtung: EXP1 und EXP2 um 180 Grad gegenüber der Zeichnung von BigTreeTech gedreht. Jede Zelle ist ein Pin des Display-Steckers.

Die Firmware vergibt einen Arduino-Pin nur an die Signale, die sie benutzt. An EXP1 sind das 5V, GND, Takt, Daten, CS, Klick und Summer. An EXP2 sind das GND, Encoder A und Encoder B. Die übrigen Namen bleiben am Stecker und gehen nicht an einen Pin des Mega.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Anschluss an den Mega

Der kompilierte Sketch ist `BOARD_MEGA`. Diese Nummern sind Mega-Pins, direkt vom Display verdrahtet.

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

SCK, SS, MOSI, MISO, RST und SD bleiben am Stecker und werden nicht an den Mega geführt.

## Zelle zum HX711

Die Zelle ist eine S-Type. Die Firmware liest Kanal A des HX711 mit Verstärkung 128. B+ und B− werden nicht benutzt.

Die Firmware benennt die Kabelfarben nicht. Es gilt der Aufdruck der Zelle. Die üblichen Farben dieser Zellen, wenn keine andere Beschriftung dabei ist, stehen unten.

| Übliches Kabel | HX711-Klemme |
| --- | --- |
| Rot | E+ |
| Schwarz | E− |
| Grün | A+ |
| Weiß | A− |

## HX711 zum Mega

Das sind die Pins von `BOARD_MEGA` in `forsal/forsal.ino`.

| HX711-Klemme | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |
