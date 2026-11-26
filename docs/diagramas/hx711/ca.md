[Español](README.md) · [English](en.md) · [Português](pt.md) · **Català** · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Cèl·lula de càrrega, HX711 i Mega

La cèl·lula és de tipus S. El firmware llegeix el canal A de l'HX711, amb guany 128. B+ i B− no es fan servir.

El firmware no anomena els colors del cable. Mana la serigrafia de la cèl·lula. La convenció habitual d'aquestes cèl·lules, si no porta una altra llegenda, és la de sota.

## Cèl·lula a l'HX711

| Cable habitual | Terminal de l'HX711 |
| --- | --- |
| Vermell | E+ |
| Negre | E− |
| Verd | A+ |
| Blanc | A− |

## HX711 al Mega

Aquests són els pins de `BOARD_RAMPS_MEGA` a `forsal/forsal.ino`.

| Terminal de l'HX711 | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## HX711 a l'Uno

La mateixa cèl·lula i els mateixos terminals del mòdul. Els pins són els de `BOARD_UNO`.

| Terminal de l'HX711 | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
