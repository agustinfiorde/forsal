[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · **Hindi**

# 12864 स्क्रीन: कनेक्टर और वायरिंग

कनेक्टर पुष्टि की हुई दिशा में हैं: EXP1 और EXP2, BigTreeTech की ड्राइंग से 180 डिग्री घुमाए हुए। हर खाना स्क्रीन कनेक्टर का एक पिन है।

फ़र्मवेयर Arduino का पिन केवल उन्हीं संकेतों को देता है जिनका वह उपयोग करता है। EXP1 पर वे हैं 5V, GND, क्लॉक, डेटा, CS, क्लिक और बज़र। EXP2 पर वे हैं GND, एनकोडर A और एनकोडर B। बाकी नाम कनेक्टर पर रहते हैं और Mega या Uno के किसी पिन पर नहीं जाते।

## EXP1

| Click | CS | — | — | 5V |
| --- | --- | --- | --- | --- |
| Buzzer | DATA | CLK | — | GND |

## EXP2

| SCK | SS | MOSI | RST | — |
| --- | --- | --- | --- | --- |
| MISO | Encoder A | Encoder B | SD | GND |

## Mega से कनेक्शन

जो स्केच कंपाइल होता है वह `BOARD_MEGA` है। ये नंबर Mega के पिन हैं, स्क्रीन से सीधे जुड़े हुए।

| संकेत | Mega |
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

SCK, SS, MOSI, MISO, RST और SD कनेक्टर पर रहते हैं और Mega से नहीं जुड़ते।

## सेल से HX711

सेल S-प्रकार की है। फ़र्मवेयर HX711 का चैनल A पढ़ता है, गेन 128। B+ और B− उपयोग नहीं होते।

फ़र्मवेयर तारों के रंग नहीं बताता। सेल पर छपा निशान मान्य है। यदि कोई और लेबल न हो, तो इन सेलों का सामान्य रंग नीचे है।

| सामान्य तार | HX711 टर्मिनल |
| --- | --- |
| लाल | E+ |
| काला | E− |
| हरा | A+ |
| सफ़ेद | A− |

## HX711 से Mega

ये `forsal/forsal.ino` में `BOARD_MEGA` के पिन हैं।

| HX711 टर्मिनल | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## Uno से कनेक्शन

`BOARD_UNO` कोड में संदर्भ वायरिंग के रूप में है। आज जो स्केच कंपाइल होता है वह Mega का है। यह तालिका इस्तेमाल करने के लिए केवल `BOARD_UNO` सक्रिय छोड़ें।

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

SCK, SS, MOSI, MISO, RST और SD Uno से भी नहीं जुड़ते। इस कंपाइल में microSD नहीं है।

## HX711 से Uno

वही सेल और मॉड्यूल के वही टर्मिनल। पिन `BOARD_UNO` के हैं।

| HX711 टर्मिनल | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
