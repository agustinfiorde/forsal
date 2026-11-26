[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · **Hindi**

# 12864 स्क्रीन से Arduino Uno

कनेक्टर पुष्टि की हुई दिशा में हैं: EXP1 और EXP2, BigTreeTech की ड्राइंग से 180 डिग्री घुमाए हुए। हर खाना स्क्रीन कनेक्टर का एक पिन है।

फ़र्मवेयर Arduino का पिन केवल उन्हीं संकेतों को देता है जिनका वह उपयोग करता है। EXP1 पर वे हैं 5V, GND, क्लॉक, डेटा, CS, क्लिक और बज़र। EXP2 पर वे हैं GND, एनकोडर A और एनकोडर B। बाकी नाम कनेक्टर पर रहते हैं और Uno के किसी पिन पर नहीं जाते।

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Uno से कनेक्शन

`BOARD_UNO` कोड में संदर्भ वायरिंग के रूप में है। आज जो स्केच कंपाइल होता है वह Mega का है। यह तालिका इस्तेमाल करने के लिए केवल `BOARD_UNO` सक्रिय छोड़ें। Mega की वायरिंग [pantalla-mega](../pantalla-mega/hi.md) में है।

| संकेत | Uno |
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

SCK, SS, MOSI, MISO, RST और SD कनेक्टर पर रहते हैं और Uno से नहीं जुड़ते। इस कंपाइल में microSD नहीं है।
