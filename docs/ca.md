[Español](../README.md) · [English](en.md) · [Português](pt.md) · **Català** · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Forsal

Firmware de la tesi: mesurador de salt i de força.

Placa Arduino Mega 2560 sobre RAMPS 1.4, pantalla 12864 (ST7920), encoder, buzzer, estora de contacte i cèl·lula de càrrega HX711.

L'alçada del salt surt només del temps de vol i de g:

```text
h = g * t^2 / 8
```

## Llicència

Aquest programa és programari lliure: es pot copiar, modificar i compartir sota la **GNU General Public License, versió 3** (o qualsevol versió posterior). Qui distribueixi el programa o una versió modificada ho ha de fer sota la mateixa llicència i lliurar el codi font.

El text complet és a [LICENSE](../LICENSE).

Copyright (C) 2026 els autors de Forsal.

## Sketches

Cada programa d'Arduino va a la seva carpeta, amb el mateix nom que el fitxer `.ino`.

```text
forsal/
  forsal.ino    firmware Forsal 1.0
```

Per obrir el firmware: Arduino IDE → Fitxer → Obre → `forsal/forsal.ino`.

Biblioteca externa: [U8g2](https://github.com/olikraus/U8g2). `EEPROM`, `SPI` i `SD` venen amb el nucli d'Arduino per a Mega.

Per afegir un altre programa:

1. Crear una carpeta amb el nom de l'sketch.
2. Posar-hi `nom.ino` (el fitxer i la carpeta es diuen igual).
3. Copiar al principi l'avís de la GNU GPL que hi ha a `forsal.ino`.

## Maquinari de referència

- Arduino Mega 2560 en RAMPS 1.4 (`BOARD_RAMPS_MEGA`)
- LCD 12864KBA, encoder, clic i buzzer a EXP1/EXP2
- HX711 a la capçalera de servos: dades D4, rellotge D5
- microSD de la RAMPS (CS D53) per als CSV dels assajos de força
- Diagrama de connexió de la pantalla amb el Mega: [docs/diagramas/pantalla-mega](diagramas/pantalla-mega/)
