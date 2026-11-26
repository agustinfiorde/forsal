[Español](README.md) · [English](en.md) · **Português** · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Célula de carga, HX711 e Mega

A célula é do tipo S. O firmware lê o canal A do HX711, com ganho 128. B+ e B− não são usados.

O firmware não nomeia as cores do cabo. Manda a serigrafia da célula. A convenção habitual destas células, se não houver outra legenda, é a de baixo.

## Célula ao HX711

| Cabo habitual | Terminal do HX711 |
| --- | --- |
| Vermelho | E+ |
| Preto | E− |
| Verde | A+ |
| Branco | A− |

## HX711 ao Mega

Estes são os pinos de `BOARD_RAMPS_MEGA` em `forsal/forsal.ino`.

| Terminal do HX711 | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## HX711 ao Uno

A mesma célula e os mesmos terminais do módulo. Os pinos são os de `BOARD_UNO`.

| Terminal do HX711 | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
