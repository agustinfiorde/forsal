[Español](../README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · **Hindi**

# Forsal

थीसिस का फ़र्मवेयर: कूद और बल का मापक।

Arduino Mega 2560, RAMPS 1.4 पर, स्क्रीन 12864 (ST7920), एनकोडर, बजर, संपर्क चटाई और लोड सेल HX711।

कूद की ऊँचाई केवल उड़ान के समय और g से निकलती है:

```text
h = g * t^2 / 8
```

## लाइसेंस

यह प्रोग्राम मुफ़्त सॉफ़्टवेयर है: इसे **GNU General Public License, संस्करण 3** (या उसके बाद के किसी संस्करण) के अंतर्गत कॉपी, बदला और बाँटा जा सकता है। जो प्रोग्राम या उसका बदला हुआ रूप बाँटे, उसे उसी लाइसेंस के अंतर्गत करना होगा और स्रोत कोड देना होगा।

पूरा पाठ [LICENSE](../LICENSE) में है।

Copyright (C) 2026 Forsal के लेखक।

## Sketches

हर Arduino प्रोग्राम अपनी फ़ोल्डर में रहता है, और फ़ोल्डर का नाम `.ino` फ़ाइल के नाम से मेल खाता है।

```text
forsal/
  forsal.ino    फ़र्मवेयर Forsal 1.0
```

फ़र्मवेयर खोलने के लिए: Arduino IDE → फ़ाइल → खोलें → `forsal/forsal.ino`.

बाहरी लाइब्रेरी: [U8g2](https://github.com/olikraus/U8g2)। `EEPROM`, `SPI` और `SD` Mega के Arduino कोर के साथ आते हैं।

एक और प्रोग्राम जोड़ने के लिए:

1. स्केच के नाम की एक फ़ोल्डर बनाएँ।
2. उसमें `naam.ino` रखें (फ़ाइल और फ़ोल्डर का नाम एक ही हो)।
3. `forsal.ino` की शुरुआत वाला GNU GPL नोटिस कॉपी करें।

## संदर्भ हार्डवेयर

- Arduino Mega 2560, RAMPS 1.4 पर (`BOARD_RAMPS_MEGA`)
- LCD 12864KBA, एनकोडर, क्लिक और बजर EXP1/EXP2 पर
- HX711 सर्वो हेडर पर: डेटा D4, क्लॉक D5
- बल परीक्षणों की CSV के लिए RAMPS का microSD (CS D53)
- स्क्रीन और Mega का कनेक्शन आरेख: [docs/diagramas/pantalla-mega](diagramas/pantalla-mega/)
