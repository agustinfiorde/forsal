[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · **Norsk** · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# 12864-skjerm: kontakter og kobling

Kontaktene vises i den bekreftede retningen: EXP1 og EXP2 er snudd 180 grader i forhold til tegningen fra BigTreeTech. Hver rute er en pinne på skjermkontakten.

Fastvaren gir en Arduino-pinne bare til signalene den bruker. På EXP1 er det 5V, GND, klokke, data, CS, klikk og summer. På EXP2 er det GND, enkoder A og enkoder B. De andre navnene blir på kontakten og går ikke til en pinne på Mega eller Uno.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Kobling til Mega

Sketchen som kompileres er `BOARD_RAMPS_MEGA`. Disse tallene er Mega-pinner, koblet direkte fra skjermen.

| Signal | Mega |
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

SCK, SS, MOSI, MISO, RST og SD blir på kontakten og kobles ikke til Mega.

## Kobling til Uno

`BOARD_UNO` ligger i koden som en referansekobling. Sketchen som kompileres i dag er Mega-versjonen. For å bruke denne tabellen, la bare `BOARD_UNO` stå aktiv.

| Signal | Uno |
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

SCK, SS, MOSI, MISO, RST og SD kobles heller ikke til Uno. Denne kompileringen har ikke microSD.
