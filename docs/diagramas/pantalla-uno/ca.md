[Español](README.md) · [English](en.md) · [Português](pt.md) · **Català** · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Pantalla 12864 a l'Arduino Uno

Els connectors estan en l'orientació confirmada: EXP1 i EXP2 girats 180 graus respecte del dibuix de BigTreeTech. Cada cel·la és un pin del connector de la pantalla.

El firmware només assigna un pin d'Arduino als senyals que fa servir. A EXP1 són 5V, GND, rellotge, dades, CS, clic i buzzer. A EXP2 són GND, encoder A i encoder B. La resta queda al connector i no va a un pin de l'Uno.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Connexió a l'Uno

`BOARD_UNO` és al codi com a cablejat de referència. L'sketch que es compila avui és el del Mega. Per fer servir aquesta taula, deixa actiu només `BOARD_UNO`. El cablejat del Mega és a [pantalla-mega](../pantalla-mega/ca.md).

| Senyal | Uno |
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

SCK, SS, MOSI, MISO, RST i SD queden al connector i no es cablegen a l'Uno. Aquesta compilació no inclou la microSD.

## Cèl·lula a l'HX711

La cèl·lula és de tipus S. El firmware llegeix el canal A de l'HX711, amb guany 128. B+ i B− no es fan servir.

El firmware no anomena els colors del cable. Mana la serigrafia de la cèl·lula. La convenció habitual d'aquestes cèl·lules, si no porta una altra llegenda, és la de sota.

| Cable habitual | Terminal de l'HX711 |
| --- | --- |
| Vermell | E+ |
| Negre | E− |
| Verd | A+ |
| Blanc | A− |

## HX711 a l'Uno

Els pins són els de `BOARD_UNO`.

| Terminal de l'HX711 | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
