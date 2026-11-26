[Español](../README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · **Deutsch** · [Français](fr.md) · [Hindi](hi.md)

# Forsal

Firmware der Abschlussarbeit: Messgerät für Sprung und Kraft.

Arduino Mega 2560 auf einem RAMPS 1.4, Display 12864 (ST7920), Encoder, Summer, Kontaktmatte und Wägezelle HX711.

Die Sprunghöhe ergibt sich nur aus der Flugzeit und aus g:

```text
h = g * t^2 / 8
```

## Lizenz

Dieses Programm ist freie Software: Es darf unter der **GNU General Public License, Version 3** (oder jeder späteren Version) kopiert, verändert und weitergegeben werden. Wer das Programm oder eine veränderte Fassung weitergibt, muss das unter derselben Lizenz tun und den Quelltext mitliefern.

Der vollständige Text steht in [LICENSE](../LICENSE).

Copyright (C) 2026 die Autorinnen und Autoren von Forsal.

## Sketches

Jedes Arduino-Programm liegt in einem eigenen Ordner mit demselben Namen wie die Datei `.ino`.

```text
forsal/
  forsal.ino    Firmware Forsal 1.0
```

Firmware öffnen: Arduino IDE → Datei → Öffnen → `forsal/forsal.ino`.

Externe Bibliothek: [U8g2](https://github.com/olikraus/U8g2). `EEPROM`, `SPI` und `SD` gehören zum Arduino-Kern für den Mega.

Ein weiteres Programm hinzufügen:

1. Einen Ordner mit dem Namen des Sketches anlegen.
2. Darin `name.ino` ablegen (Datei und Ordner heißen gleich).
3. Den GNU-GPL-Hinweis vom Anfang von `forsal.ino` an den Anfang kopieren.

## Referenzhardware

- Arduino Mega 2560 auf RAMPS 1.4 (`BOARD_RAMPS_MEGA`)
- LCD 12864KBA, Encoder, Klick und Summer an EXP1/EXP2
- HX711 am Servo-Header: Daten D4, Takt D5
- microSD des RAMPS (CS D53) für die CSV der Kraftversuche
- Anschlussplan von Display und Mega: [docs/diagramas/pantalla-mega](diagramas/pantalla-mega/)
