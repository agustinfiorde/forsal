[Español](README.md) · [English](en.md) · [Português](pt.md) · **Català** · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Pantalla 12864: connectors i cablejat

Els connectors estan en l'orientació confirmada: EXP1 i EXP2 girats 180 graus respecte del dibuix de BigTreeTech. Cada cel·la és un pin del connector de la pantalla.

El firmware només assigna un pin d'Arduino als senyals que fa servir. A EXP1 són 5V, GND, rellotge, dades, CS, clic i buzzer. A EXP2 són GND, encoder A i encoder B. La resta queda al connector i no va a un pin del Mega.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Connexió al Mega

L'sketch compilat és `BOARD_MEGA`. Aquests números són pins del Mega, cablejats directament des de la pantalla.

| Senyal | Mega |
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

SCK, SS, MOSI, MISO, RST i SD queden al connector i no es cablegen al Mega.

## Cèl·lula a l'HX711

La cèl·lula és de tipus S. El firmware llegeix el canal A de l'HX711, amb guany 128. B+ i B− no es fan servir.

El firmware no anomena els colors del cable. Mana la serigrafia de la cèl·lula. La convenció habitual d'aquestes cèl·lules, si no porta una altra llegenda, és la de sota.

| Cable habitual | Terminal de l'HX711 |
| --- | --- |
| Vermell | E+ |
| Negre | E− |
| Verd | A+ |
| Blanc | A− |

## HX711 al Mega

Aquests són els pins de `BOARD_MEGA` a `forsal/forsal.ino`.

| Terminal de l'HX711 | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |
