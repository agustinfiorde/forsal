[Español](README.md) · **English** · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Load cell, HX711, and Mega

The cell is an S-type. The firmware reads HX711 channel A at gain 128. B+ and B− are not used.

The firmware does not name the wire colors. The legend printed on the cell wins. The usual colors for these cells, when the cell has no other legend, are below.

## Cell to the HX711

| Usual wire | HX711 terminal |
| --- | --- |
| Red | E+ |
| Black | E− |
| Green | A+ |
| White | A− |

## HX711 to the Mega

These are the `BOARD_RAMPS_MEGA` pins in `forsal/forsal.ino`.

| HX711 terminal | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## HX711 to the Uno

Same cell and same module terminals. The pins are those of `BOARD_UNO`.

| HX711 terminal | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
