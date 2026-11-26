[Español](../README.md) · **English** · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Forsal

Thesis firmware: a jump and force meter.

Arduino Mega 2560 on a RAMPS 1.4, 12864 (ST7920) display, encoder, buzzer, contact mat, and HX711 load cell.

Jump height comes only from flight time and g:

```text
h = g * t^2 / 8
```

## License

This program is free software: it can be copied, modified, and shared under the **GNU General Public License, version 3** (or any later version). Anyone who distributes the program or a modified version must do so under the same license and must provide the source code.

The full text is in [LICENSE](../LICENSE).

Copyright (C) 2026 the Forsal authors.

## Sketches

Each Arduino program lives in its own folder, with the same name as the `.ino` file.

```text
forsal/
  forsal.ino    Forsal 1.0 firmware
```

To open the firmware: Arduino IDE → File → Open → `forsal/forsal.ino`.

External library: [U8g2](https://github.com/olikraus/U8g2). `EEPROM`, `SPI`, and `SD` come with the Arduino core for the Mega.

To add another program:

1. Create a folder named after the sketch.
2. Put `name.ino` inside it (the file and the folder share the same name).
3. Copy the GNU GPL notice from the top of `forsal.ino`.

## Reference hardware

- Arduino Mega 2560 on RAMPS 1.4 (`BOARD_RAMPS_MEGA`)
- 12864KBA LCD, encoder, click, and buzzer on EXP1/EXP2
- HX711 on the servo header: data D4, clock D5
- RAMPS microSD (CS D53) for the force-test CSV files
- Display-to-Mega wiring diagram: [docs/diagramas/pantalla-mega](diagramas/pantalla-mega/)
