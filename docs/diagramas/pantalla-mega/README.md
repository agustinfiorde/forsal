# Pantalla 12864: conectores y cableado

**Español** · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

Los conectores están en la orientación confirmada: EXP1 y EXP2 girados 180 grados respecto del dibujo de BigTreeTech. Cada celda es un pin del conector de la pantalla.

El firmware solo asigna pin de Arduino a las señales que usa. En EXP1 son 5V, GND, reloj, datos, CS, click y buzzer. En EXP2 son GND, encoder A y encoder B. El resto figura con su nombre en el conector y no va a un pin del Mega ni del Uno.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Conexión al Mega

El sketch compilado es `BOARD_MEGA`. Esos números son pines del Mega, cableados directo desde la pantalla.

| Señal | Mega |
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

SCK, SS, MOSI, MISO, RST y SD quedan en el conector y no se cablean al Mega.

## Celda al HX711

La celda es de tipo S. El firmware lee el canal A del HX711, con ganancia 128. B+ y B− no se usan.

El firmware no nombra los colores del cable. En el módulo manda la serigrafía de la celda. La convención habitual de estas celdas, si no trae otra leyenda, es la de abajo.

| Cable habitual | Terminal del HX711 |
| --- | --- |
| Rojo | E+ |
| Negro | E− |
| Verde | A+ |
| Blanco | A− |

## HX711 al Mega

Estos son los pines de `BOARD_MEGA` en `forsal/forsal.ino`.

| Terminal del HX711 | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## Conexión al Uno

`BOARD_UNO` está en el código como cableado de referencia. El sketch que compila hoy es el del Mega. Para usar esta tabla hay que dejar activo solo `BOARD_UNO`.

| Señal | Uno |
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

SCK, SS, MOSI, MISO, RST y SD tampoco se cablean al Uno. Esta compilación no incluye la microSD.

## HX711 al Uno

Misma celda y mismos terminales del módulo. Los pines son los de `BOARD_UNO`.

| Terminal del HX711 | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
