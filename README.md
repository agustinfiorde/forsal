# Forsal

### 🌍 Traducciones

<table>
<tr>
  <td><a href="//github.com/agustinfiorde/forsal">Español</a></td>
  <td><a href="//translate.google.com/translate?u=github.com/agustinfiorde/forsal&sl=auto&tl=en">English</a></td>
  <td><a href="//translate.google.com/translate?u=github.com/agustinfiorde/forsal&sl=auto&tl=pt">Português</a></td>
  <td><a href="//translate.google.com/translate?u=github.com/agustinfiorde/forsal&sl=auto&tl=ca">Català</a></td>
</tr>
<tr>
  <td><a href="//translate.google.com/translate?u=github.com/agustinfiorde/forsal&sl=auto&tl=no">Norsk</a></td>
  <td><a href="//translate.google.com/translate?u=github.com/agustinfiorde/forsal&sl=auto&tl=de">Deutsch</a></td>
  <td><a href="//translate.google.com/translate?u=github.com/agustinfiorde/forsal&sl=auto&tl=fr">Français</a></td>
  <td><a href="//translate.google.com/translate?u=github.com/agustinfiorde/forsal&sl=auto&tl=hi">हिन्दी</a></td>
</tr>
</table>

Firmware de la tesis: medidor de salto y de fuerza.

Placa Arduino Mega 2560 sobre RAMPS 1.4, pantalla 12864 (ST7920), encoder, buzzer, colchoneta de contacto y celda de carga HX711.

La altura del salto sale solo del tiempo de vuelo y de g:

```text
h = g * t^2 / 8
```

## Licencia

Este programa es software libre: se puede copiar, modificar y compartir bajo la **GNU General Public License, versión 3** (o cualquier versión posterior). Quien distribuya el programa o una versión modificada tiene que hacerlo bajo la misma licencia y entregar el código fuente.

El texto completo está en [LICENSE](LICENSE).

Copyright (C) 2026 los autores de Forsal.

## Sketches

Cada programa de Arduino va en su propia carpeta, con el mismo nombre que el archivo `.ino`.

```text
forsal/
  forsal.ino    firmware Forsal 1.0
```

Para abrir el firmware: Arduino IDE → Archivo → Abrir → `forsal/forsal.ino`.

Biblioteca externa: [U8g2](https://github.com/olikraus/U8g2). `EEPROM`, `SPI` y `SD` vienen con el núcleo de Arduino para Mega.

Para sumar otro programa:

1. Crear una carpeta con el nombre del sketch.
2. Poner adentro `nombre.ino` (el archivo y la carpeta se llaman igual).
3. Copiar al principio el aviso de la GNU GPL que está en `forsal.ino`.

## Hardware de referencia

La pantalla y el HX711 se cablean directo al Arduino. El sketch compilado usa los pines del Mega (`BOARD_RAMPS_MEGA`). El Uno está en el código como cableado de referencia (`BOARD_UNO`).

- Pantalla 12864 al Mega: [docs/diagramas/pantalla-mega](docs/diagramas/pantalla-mega/)
- Pantalla 12864 al Uno: [docs/diagramas/pantalla-uno](docs/diagramas/pantalla-uno/)
- Celda de carga, HX711 y Mega: [docs/diagramas/hx711](docs/diagramas/hx711/)
