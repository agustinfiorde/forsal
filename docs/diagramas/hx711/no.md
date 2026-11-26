[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · **Norsk** · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Lastcelle, HX711 og Mega

Cellen er av S-type. Fastvaren leser kanal A på HX711, med forsterkning 128. B+ og B− brukes ikke.

Fastvaren navngir ikke ledningsfargene. Merkingen på cellen gjelder. Vanlig fargebruk for disse cellene, når cellen ikke har en annen merking, står under.

## Celle til HX711

| Vanlig ledning | HX711-terminal |
| --- | --- |
| Rød | E+ |
| Svart | E− |
| Grønn | A+ |
| Hvit | A− |

## HX711 til Mega

Dette er pinnene til `BOARD_RAMPS_MEGA` i `forsal/forsal.ino`.

| HX711-terminal | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## HX711 til Uno

Samme celle og samme terminaler på modulen. Pinnene er de i `BOARD_UNO`.

| HX711-terminal | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
