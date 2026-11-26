# Pantalla 12864 al Arduino Uno

El código tiene este cableado en `BOARD_UNO`. Es una tabla de referencia: el sketch compilado define `BOARD_RAMPS_MEGA`. Para usarla hay que dejar activo solo `BOARD_UNO`.

La pantalla es la misma. Cambian los pines del Arduino. El pin 8 del Uno no tiene interrupción externa; si se usa la colchoneta, el firmware la muestrea en vez de atenderla por interrupción. Esta compilación no incluye la microSD.

El conector se mira con la muesca hacia abajo y el pin estándar 1 abajo a la izquierda. En la 12864KBA_V1.3 el número impreso N es el pin estándar 11 − N. Confirmar +5V y GND con un tester antes de alimentar.

## EXP1

| Pin estándar | Número impreso | Señal | Uno |
| --- | --- | --- | --- |
| 1 | 10 | +5V | 5V |
| 2 | 9 | GND | GND |
| 3 | 8 | sin conexión | |
| 4 | 7 | sin conexión | |
| 5 | 6 | sin conexión | |
| 6 | 5 | CLK, reloj | D13 |
| 7 | 4 | CS | D10 |
| 8 | 3 | DATA | D11 |
| 9 | 2 | click del encoder | D4 |
| 10 | 1 | buzzer pasivo | D5 |

## EXP2

| Pin estándar | Número impreso | Señal | Uno |
| --- | --- | --- | --- |
| 1 | 10 | sin conexión | |
| 2 | 9 | GND | GND |
| 3 | 8 | RST, sin conexión | |
| 4 | 7 | SD, sin conexión | |
| 5 | 6 | MOSI, sin conexión | |
| 6 | 5 | encoder B | D3 |
| 7 | 4 | SS, sin conexión | |
| 8 | 3 | encoder A | D2 |
| 9 | 2 | SCK, sin conexión | |
| 10 | 1 | MISO, sin conexión | |
