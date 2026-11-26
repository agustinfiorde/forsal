[Español](../README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · **Norsk** · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Forsal

Fastvare til oppgaven: måler for hopp og kraft.

Arduino Mega 2560 på RAMPS 1.4, skjerm 12864 (ST7920), enkoder, summer, kontaktmatte og lastcelle HX711.

Hopphøyden kommer bare fra svevetid og g:

```text
h = g * t^2 / 8
```

## Lisens

Dette programmet er fri programvare: det kan kopieres, endres og deles under **GNU General Public License, versjon 3** (eller en senere versjon). Den som distribuerer programmet eller en endret versjon, må gjøre det under samme lisens og levere kildekoden.

Hele teksten ligger i [LICENSE](../LICENSE).

Copyright (C) 2026 Forsal-forfatterne.

## Sketches

Hvert Arduino-program ligger i sin egen mappe, med samme navn som `.ino`-filen.

```text
forsal/
  forsal.ino    fastvare Forsal 1.0
```

For å åpne fastvaren: Arduino IDE → Fil → Åpne → `forsal/forsal.ino`.

Eksternt bibliotek: [U8g2](https://github.com/olikraus/U8g2). `EEPROM`, `SPI` og `SD` følger med Arduino-kjernen for Mega.

For å legge til et annet program:

1. Opprett en mappe med navnet på sketchen.
2. Legg `navn.ino` inni (filen og mappen heter det samme).
3. Kopier GNU GPL-varselet øverst i `forsal.ino`.

## Referansemaskinvare

- Arduino Mega 2560 på RAMPS 1.4 (`BOARD_RAMPS_MEGA`)
- LCD 12864KBA, enkoder, klikk og summer på EXP1/EXP2
- HX711 på servoheaderen: data D4, klokke D5
- microSD på RAMPS (CS D53) for CSV-filene fra krafttestene
- Koblingsskjema for skjerm og Mega: [docs/diagramas/pantalla-mega](diagramas/pantalla-mega/)
