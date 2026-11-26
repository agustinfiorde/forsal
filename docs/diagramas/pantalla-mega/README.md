# Pantalla 12864 al Arduino Mega

Cableado directo. No hay RAMPS: cada pin del conector de la pantalla va al pin del Mega que usa el firmware.

El conector se mira con la muesca hacia abajo y el pin estándar 1 abajo a la izquierda. En la serigrafía de la 12864KBA_V1.3 los números están girados 180 grados: el número impreso N es el pin estándar 11 − N. Manda la muesca, no el número impreso. Antes de alimentar la pantalla, confirmar +5V y GND con un tester.

El reloj, los datos y el CS son el bit-bang del ST7920. Los pines SPI del conector EXP2 (SCK, MOSI, MISO, SS), RST y SD no van al Mega.

## EXP1

| Pin estándar | Número impreso | Señal | Mega |
| --- | --- | --- | --- |
| 1 | 10 | +5V | 5V |
| 2 | 9 | GND | GND |
| 3 | 8 | sin conexión | |
| 4 | 7 | sin conexión | |
| 5 | 6 | sin conexión | |
| 6 | 5 | CLK, reloj | D23 |
| 7 | 4 | CS | D16 |
| 8 | 3 | DATA | D17 |
| 9 | 2 | click del encoder | D35 |
| 10 | 1 | buzzer pasivo | D37 |

## EXP2

| Pin estándar | Número impreso | Señal | Mega |
| --- | --- | --- | --- |
| 1 | 10 | sin conexión | |
| 2 | 9 | GND | GND |
| 3 | 8 | RST, sin conexión | |
| 4 | 7 | SD, sin conexión | |
| 5 | 6 | MOSI, sin conexión | |
| 6 | 5 | encoder B | D33 |
| 7 | 4 | SS, sin conexión | |
| 8 | 3 | encoder A | D31 |
| 9 | 2 | SCK, sin conexión | |
| 10 | 1 | MISO, sin conexión | |

Estos pines del Mega son los de `BOARD_RAMPS_MEGA` en `forsal/forsal.ino`. El sketch que está compilado es ese.
