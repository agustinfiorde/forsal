# Celda de carga, HX711 y Mega

### 🌍 Traducciones

<table>
<tr>
  <td><a href="//github.com/agustinfiorde/forsal/blob/main/docs/diagramas/hx711/README.md">Español</a></td>
  <td><a href="//translate.google.com/translate?sl=auto&tl=en&u=https://github.com/agustinfiorde/forsal/blob/main/docs/diagramas/hx711/README.md">English</a></td>
  <td><a href="//translate.google.com/translate?sl=auto&tl=pt&u=https://github.com/agustinfiorde/forsal/blob/main/docs/diagramas/hx711/README.md">Português</a></td>
  <td><a href="//translate.google.com/translate?sl=auto&tl=ca&u=https://github.com/agustinfiorde/forsal/blob/main/docs/diagramas/hx711/README.md">Català</a></td>
</tr>
<tr>
  <td><a href="//translate.google.com/translate?sl=auto&tl=no&u=https://github.com/agustinfiorde/forsal/blob/main/docs/diagramas/hx711/README.md">Norsk</a></td>
  <td><a href="//translate.google.com/translate?sl=auto&tl=de&u=https://github.com/agustinfiorde/forsal/blob/main/docs/diagramas/hx711/README.md">Deutsch</a></td>
  <td><a href="//translate.google.com/translate?sl=auto&tl=fr&u=https://github.com/agustinfiorde/forsal/blob/main/docs/diagramas/hx711/README.md">Français</a></td>
  <td><a href="//translate.google.com/translate?sl=auto&tl=hi&u=https://github.com/agustinfiorde/forsal/blob/main/docs/diagramas/hx711/README.md">हिन्दी</a></td>
</tr>
</table>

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
