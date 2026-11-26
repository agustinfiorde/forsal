[Español](README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · **Hindi**

# लोड सेल, HX711 और Mega

सेल S-प्रकार की है। फ़र्मवेयर HX711 का चैनल A पढ़ता है, गेन 128। B+ और B− उपयोग नहीं होते।

फ़र्मवेयर तारों के रंग नहीं बताता। सेल पर छपा निशान मान्य है। यदि कोई और लेबल न हो, तो इन सेलों का सामान्य रंग नीचे है।

## सेल से HX711

| सामान्य तार | HX711 टर्मिनल |
| --- | --- |
| लाल | E+ |
| काला | E− |
| हरा | A+ |
| सफ़ेद | A− |

## HX711 से Mega

ये `forsal/forsal.ino` में `BOARD_RAMPS_MEGA` के पिन हैं।

| HX711 टर्मिनल | Mega |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | D4 |
| SCK (PD_SCK) | D5 |

## HX711 से Uno

वही सेल और मॉड्यूल के वही टर्मिनल। पिन `BOARD_UNO` के हैं।

| HX711 टर्मिनल | Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| DT (DOUT) | A0 |
| SCK (PD_SCK) | A1 |
