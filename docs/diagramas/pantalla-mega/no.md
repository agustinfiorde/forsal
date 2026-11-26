[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · **Norsk** · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# 12864-skjerm: kontakter og kobling

Kontaktene vises i den bekreftede retningen: EXP1 og EXP2 er snudd 180 grader i forhold til tegningen fra BigTreeTech. Hver rute er en pinne på skjermkontakten.

Fastvaren gir en Arduino-pinne bare til signalene den bruker. På EXP1 er det 5V, GND, klokke, data, CS, klikk og summer. På EXP2 er det GND, enkoder A og enkoder B. De andre navnene blir på kontakten og går ikke til en pinne på Mega.

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Kobling til Mega

Sketchen som kompileres er `BOARD_MEGA`. Disse tallene er Mega-pinner, koblet direkte fra skjermen.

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

## Celle til HX711

Cellen er av S-type. Fastvaren leser kanal A på HX711, med forsterkning 128. B+ og B− brukes ikke.

Fastvaren navngir ikke ledningsfargene. Merkingen på cellen gjelder. Vanlig fargebruk for disse cellene, når cellen ikke har en annen merking, står under.

| Vanlig ledning | HX711-terminal |
| --- | --- |
| Rød | E+ |
| Svart | E− |
| Grønn | A+ |
| Hvit | A− |

## HX711 til Mega

Dette er pinnene til `BOARD_MEGA` i `forsal/forsal.ino`.

| HX711-terminal | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |
