[Español](README.md) · **English** · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# 12864 display: connectors and wiring

The connectors are shown in the confirmed orientation: EXP1 and EXP2 rotated 180 degrees from the BigTreeTech drawing. Each cell is a pin on the display connector.

The firmware assigns an Arduino pin only to the signals it uses. On EXP1 those are 5V, GND, clock, data, CS, click, and buzzer. On EXP2 those are GND, encoder A, and encoder B. The other names stay on the connector and do not go to a Mega or Uno pin.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Connection to the Mega

The compiled sketch is `BOARD_MEGA`. These numbers are Mega pins, wired directly from the display.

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

SCK, SS, MOSI, MISO, RST, and SD stay on the connector and are not wired to the Mega.

## Cell to the HX711

The cell is an S-type. The firmware reads HX711 channel A at gain 128. B+ and B− are not used.

The firmware does not name the wire colors. The legend printed on the cell wins. The usual colors for these cells, when the cell has no other legend, are below.

| Usual wire | HX711 terminal |
| --- | --- |
| Red | E+ |
| Black | E− |
| Green | A+ |
| White | A− |

## HX711 to the Mega

These are the `BOARD_MEGA` pins in `forsal/forsal.ino`.

| HX711 terminal | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## Connection to the Uno

`BOARD_UNO` is in the code as a reference wiring. The sketch that compiles today is the Mega one. To use this table, leave only `BOARD_UNO` defined.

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

SCK, SS, MOSI, MISO, RST, and SD are not wired to the Uno either. This build does not include the microSD.

## HX711 to the Uno

Same cell and same module terminals. The pins are those of `BOARD_UNO`.

| HX711 terminal | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
