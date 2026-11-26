# Celda de carga, HX711 y Mega

**Español** · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

La celda es de tipo S. El firmware lee el canal A del HX711, con ganancia 128. B+ y B− no se usan.

El firmware no nombra los colores del cable. En el módulo manda la serigrafía de la celda. La convención habitual de estas celdas, si no trae otra leyenda, es la de abajo.

## Celda al HX711

| Cable habitual | Terminal del HX711 |
| --- | --- |
| Rojo | E+ |
| Negro | E− |
| Verde | A+ |
| Blanco | A− |

## HX711 al Mega

Estos son los pines de `BOARD_RAMPS_MEGA` en `forsal/forsal.ino`.

| Terminal del HX711 | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## HX711 al Uno

Misma celda y mismos terminales del módulo. Los pines son los de `BOARD_UNO`.

| Terminal del HX711 | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
