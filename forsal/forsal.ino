/*
  Forsal 1.0 — open firmware for a thesis jump-and-force meter.
  Copyright (C) 2026 the Forsal authors

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

/*
  Forsal 1.0
  ----------
  Open firmware for a thesis jump-and-force meter.
  Board: Arduino Mega 2560 on a RAMPS 1.4, 12864KBA ST7920 LCD,
  quadrature encoder, click, passive buzzer, contact mat, HX711 load cell.

  Navigation: the encoder moves the cursor or edits a value.
  A short click enters, confirms, or starts. A long click (about
  700 ms) goes back or cancels. The Back row does the same.

  Jump height comes only from flight time and g: h = g * t^2 / 8.
  Q is flight time divided by contact time. The first jump of a
  multiple series has no contact time.

  EEPROM keeps the jump history, the force-test summary (peak, mean,
  duration), the load-cell calibration, the calibration mass, the
  attachment count, and the speaker on/off flag. It also keeps a
  per-second trace of the last four force tests: sample count, mean
  and peak newtons, mean raw count, and the raw count at that peak.
  A fifth test replaces the oldest of those four. The 20-line summary
  still drops its own oldest entry. Gravity, correction factor, and
  language return to their defaults after power off. The correction
  factor is stored in the session only; it is not applied to jump height.

  The RAMPS microSD socket is the laboratory copy (hardware SPI, chip
  select D53, card detect D49, FAT16 or FAT32). Each force test writes
  F#####.CSV, one row per HX711 sample, and S#####.CSV, one row per
  second. t_ms is milliseconds since the click that started the test.
  Columns are the signed raw count and the newtons from the current
  formula, so a calibrated force platform can be lined up later and the
  scale fitted again. Files already on the card are left in place.
  With no card, the per-second EEPROM trace remains on the device.
  Settings can erase the card when one is present. That asks for
  confirmation, deletes the files in the root, and starts the next
  test at F00001.CSV.
  The on-screen graph uses the fine RAM trace of the last test, or the
  stored per-second trace for an older one.

  The HX711 data pin is D4 and the clock pin is D5 (RAMPS servo header).
  The sensor is an S-type load cell, not a force plate. Calibration
  zeros it with no load, then uses a known mass. Guessing that mass
  only scales the newtons; it does not invert them. The HX711 count is
  signed and is often negative in one direction; that count is not a
  negative force. A force test zeros the cell again at the starting
  click, so the cell must be unloaded then. Newtons are the magnitude
  of the change from that zero times the configured g. History also
  shows kilogram-force:
  1 kgf = 9.80665 N, so kgf = N / 9.80665. A finished test is stored
  in the force history. The trace of the last finished test stays in
  RAM for its graph.

  Identifiers are in English.

  LCD driver: U8g2 builds the frame in RAM. The panel is refreshed
  with the Marlin ST7920 bit-bang (full frame, CS high, two nibbles
  per byte, 10 us between commands). Do not send that frame through
  U8g2's SPI; on the Mega it is too fast and the panel blanks.

  Default board is BOARD_RAMPS_MEGA. Uno and ESP32 pin tables are
  kept for reference and are not the wired hardware.

  The 12864KBA_V1.3 silkscreen numbers are rotated 180 degrees
  (printed "1" is standard pin 10). EXP1 and EXP2 are not swapped.
  Trust the connector notch, not the printed numbers.
  With the original flat cables on RAMPS, no rewiring is required.

  Standard pins, notch down, pin 1 at the lower left:

      EXP1                                        EXP2
      9  click   7 CS    5 n/c  3 n/c  1 +5V      9  SCK  7 SS   5 MOSI 3 RST  1 n/c
      10 beeper  8 DATA  6 CLK  4 n/c  2 GND      10 MISO 8 EN_A 6 EN_B 4 SD   2 GND

  Hand-wiring from the printed number on THIS board:
      printed N  ==  standard pin (11 - N)
      printed EXP1-1 is +5V, printed EXP1-2 is GND.
  Confirm +5V and GND with a meter before powering the panel.
*/

// One board at a time. The SD socket below exists only on RAMPS.
#define BOARD_RAMPS_MEGA
// #define BOARD_UNO
// #define BOARD_ESP32

#include <U8g2lib.h>
#include <EEPROM.h>
#if defined(BOARD_RAMPS_MEGA)
#include <SPI.h>
#include <SD.h>
#endif

// 0 = passive buzzer (this board, driven with tone()).
// 1 = active buzzer (driven with a steady high level).
#define BUZZER_ACTIVE 0

// If the picture is upside down, use U8G2_R2.
#define LCD_ROTATION U8G2_R0

#if defined(BOARD_RAMPS_MEGA)
  // RAMPS 1.4 / Mega 2560. D8-D10 are the MOSFET outputs; leave them free.
  static const uint8_t PIN_LCD_SCK  = 23;  // EXP1-5  E / clock
  static const uint8_t PIN_LCD_MOSI = 17;  // EXP1-3  RW / data
  static const uint8_t PIN_LCD_CS   = 16;  // EXP1-4  RS / chip select
  static const uint8_t PIN_EN_A     = 31;  // EXP2-3
  static const uint8_t PIN_EN_B     = 33;  // EXP2-5
  static const uint8_t PIN_CLICK    = 35;  // EXP1-2
  static const uint8_t PIN_BEEPER   = 37;  // EXP1-1
  static const uint8_t PIN_CONTACT = 2;   // mat closes to GND, INT0
  static const uint8_t PIN_HX_DT   = 4;   // HX711 DOUT, RAMPS servo D4
  static const uint8_t PIN_HX_SCK  = 5;   // HX711 PD_SCK, RAMPS servo D5
  static const uint8_t PIN_SD_CS     = 53;  // RAMPS microSD, hardware SPI
  static const uint8_t PIN_SD_DETECT = 49;  // LOW while a card is inserted

#elif defined(BOARD_UNO)
  // Suggested direct wiring for an Arduino Uno.
  // Pin 8 has no external interrupt, so the mat is polled.
  static const uint8_t PIN_LCD_SCK  = 13;
  static const uint8_t PIN_LCD_MOSI = 11;
  static const uint8_t PIN_LCD_CS   = 10;
  static const uint8_t PIN_EN_A     = 2;
  static const uint8_t PIN_EN_B     = 3;
  static const uint8_t PIN_CLICK    = 4;
  static const uint8_t PIN_BEEPER   = 5;
  static const uint8_t PIN_CONTACT = 8;
  static const uint8_t PIN_HX_DT   = A0;
  static const uint8_t PIN_HX_SCK  = A1;

#elif defined(BOARD_ESP32)
  // Suggested direct wiring for an ESP32 DevKit.
  // Power the LCD from 5 V. GPIO signals stay at 3.3 V.
  // Do not feed a 5 V panel output into a GPIO.
  static const uint8_t PIN_LCD_SCK  = 18;
  static const uint8_t PIN_LCD_MOSI = 23;
  static const uint8_t PIN_LCD_CS   = 5;
  static const uint8_t PIN_EN_A     = 32;
  static const uint8_t PIN_EN_B     = 33;
  static const uint8_t PIN_CLICK    = 25;
  static const uint8_t PIN_BEEPER   = 26;
  static const uint8_t PIN_CONTACT = 4;
  static const uint8_t PIN_HX_DT   = 13;
  static const uint8_t PIN_HX_SCK  = 14;

#else
  #error "Define BOARD_RAMPS_MEGA, BOARD_UNO, or BOARD_ESP32"
#endif

// U8g2 only fills the RAM frame. Its SPI is not used: on the Mega that
// transfer is faster than the ST7920, so the panel flashes and goes blank.
// The refresh below follows Marlin (ultralcd_st7920_u8glib_rrd).
U8G2_ST7920_128X64_F_SW_SPI u8g2(
    LCD_ROTATION, PIN_LCD_SCK, PIN_LCD_MOSI, PIN_LCD_CS, U8X8_PIN_NONE);

// Marlin pause between command bytes (U8G_DELAY).
static const uint8_t ST7920_PAUSE_US = 10;

#if defined(BOARD_RAMPS_MEGA)
  // Mega: D23 = PA1 (clock), D17 = PH0 (data), D16 = PH1 (CS). Same as Marlin WRITE().
  static void st7920Clk(bool high) { if (high) PORTA |= (1 << PA1); else PORTA &= ~(1 << PA1); }
  static void st7920Dat(bool high) { if (high) PORTH |= (1 << PH0); else PORTH &= ~(1 << PH0); }
  static void st7920CsPin(bool high) { if (high) PORTH |= (1 << PH1); else PORTH &= ~(1 << PH1); }
  static void st7920Pause1() { __asm__ __volatile__("nop\n\tnop\n\t"); }          // ~125 ns
  static void st7920Pause2() { __asm__ __volatile__("nop\n\t"); }                 // ~63 ns
  static void st7920Pause3() { __asm__ __volatile__("nop\n\tnop\n\tnop\n\t"); }   // ~188 ns
#else
  static void st7920Clk(bool high) { digitalWrite(PIN_LCD_SCK, high ? HIGH : LOW); }
  static void st7920Dat(bool high) { digitalWrite(PIN_LCD_MOSI, high ? HIGH : LOW); }
  static void st7920CsPin(bool high) { digitalWrite(PIN_LCD_CS, high ? HIGH : LOW); }
  static void st7920Pause1() { delayMicroseconds(1); }
  static void st7920Pause2() {}
  static void st7920Pause3() { delayMicroseconds(1); }
#endif

static void st7920Send8(uint8_t val) {
  for (uint8_t bit = 0; bit < 8; bit++) {
    st7920Clk(false);
    st7920Pause1();
    st7920Dat((val & 0x80) != 0);
    st7920Pause2();
    st7920Clk(true);
    st7920Pause3();
    val <<= 1;
  }
}

static void st7920Command() {
  st7920Send8(0xF8);
  delayMicroseconds(ST7920_PAUSE_US);
}

static void st7920DataMode() {
  st7920Send8(0xFA);
  delayMicroseconds(ST7920_PAUSE_US);
}

static void st7920Byte(uint8_t value) {
  st7920Send8(value & 0xF0);
  st7920Send8((uint8_t)(value << 4));
  delayMicroseconds(ST7920_PAUSE_US);
}

static void st7920SendRow(const uint8_t *row) {
  for (uint8_t i = 0; i < 16; i++) {
    st7920Send8(row[i] & 0xF0);
    st7920Send8((uint8_t)(row[i] << 4));
  }
  delayMicroseconds(ST7920_PAUSE_US);
}

static void st7920Begin() {
  pinMode(PIN_LCD_SCK, OUTPUT);
  pinMode(PIN_LCD_MOSI, OUTPUT);
  pinMode(PIN_LCD_CS, OUTPUT);
  st7920CsPin(false);
  st7920Dat(false);
  st7920Clk(true);

  st7920CsPin(true);
  delayMicroseconds(ST7920_PAUSE_US);
  delay(120);
  st7920Command();
  st7920Byte(0x20);  // basic instruction set
  st7920Byte(0x08);  // display off
  st7920Byte(0x01);  // clear DDRAM
  delay(15);
  st7920Byte(0x24);  // extended instruction set
  st7920Byte(0x26);  // graphic display on
  for (uint8_t y = 0; y < 32; y++) {
    st7920Byte(0x80 | y);
    st7920Byte(0x80);
    st7920DataMode();
    for (uint8_t i = 0; i < 32; i++) st7920Byte(0);
    st7920Command();
  }
  st7920Byte(0x0C);  // display on
  st7920CsPin(false);
}

static void st7920SendFrame() {
  const uint8_t *base = u8g2.getBufferPtr();
  st7920CsPin(true);
  delayMicroseconds(ST7920_PAUSE_US);
  for (uint8_t y = 0; y < 64; y++) {
    const uint8_t *row = base + (uint16_t)y * 16;
    st7920Command();
    if (y < 32) {
      st7920Byte(0x80 | y);
      st7920Byte(0x80);
    } else {
      st7920Byte(0x80 | (y - 32));
      st7920Byte(0x80 | 8);
    }
    st7920DataMode();
    st7920SendRow(row);
  }
  st7920CsPin(false);
}

// Four quadrature counts per mechanical detent.
static const int8_t ENC_TABLE[16] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
};

// This encoder emits 4 quadrature edges per detent.
static const int8_t COUNTS_PER_STEP = 4;
static const uint16_t LONG_CLICK_MS = 700;
static const uint8_t MENU_ROWS = 4;

static uint8_t encState = 0;
static int8_t encAccum = 0;
static int8_t encDir = 1;  // serial 'i' flips the direction
static int8_t encPending = 0;

static bool clickDown = false;
static bool clickWasDown = false;
static uint8_t clickSample = HIGH;
static uint32_t clickChangeMs = 0;
static uint32_t pressedAt = 0;
static bool longFired = false;
static bool pendingShort = false;
static bool pendingLong = false;

static uint32_t beepUntil = 0;
static bool dirty = true;
static char lineBuf[32];

// Gravity in thousandths of m/s^2. 9810 = 9.810.
// Encoder step is 0.002, so 9.832, 9.806, 9.784, 9.780, 9.774,
// 9.770, and 9.768 all land exactly. Full travel is 32 detents.
// Correction factor in hundredths. 100 = 1.00. Not applied to height.
static int16_t gMilli = 9810;
static int16_t factorHundredths = 100;
static const int16_t G_MIN = 9768;
static const int16_t G_MAX = 9832;
static const int16_t G_STEP = 2;
static const int16_t FACTOR_MIN = 50;
static const int16_t FACTOR_MAX = 200;

enum : uint8_t {
  LANG_ES = 0,
  LANG_EN,
  LANG_PT,
  LANG_CA,
  LANG_NO,
  LANG_DE,
  LANG_FR,
  LANG_HI,
  LANG_COUNT
};

static uint8_t language = LANG_ES;

enum : uint8_t {
  TX_MENU = 0,
  TX_LOAD_CELL,
  TX_PLATFORM,
  TX_CONFIG,
  TX_TEST,
  TX_HISTORY,
  TX_FACTOR,
  TX_LANGUAGE,
  TX_BACK,
  TX_NO_DATA,
  TX_CLICK_BACK,
  TX_EDITING,
  TX_ON_PLATFORM,
  TX_DROP,
  TX_MULTIPLE,
  TX_CLICK_START,
  TX_CLICK_AGAIN,
  TX_CLICK_STOP,
  TX_STEP_ON,
  TX_JUMP,
  TX_DROP_AND_JUMP,
  TX_STEP_OFF,
  TX_ON_MAT,
  TX_IN_AIR,
  TX_FLIGHT,
  TX_HEIGHT,
  TX_CONTACT,
  TX_JUMPS,
  TX_MEAN,
  TX_SPEAKER,
  TX_ON,
  TX_OFF,
  TX_ROCKET,
  TX_SQUAT,
  TX_CMJ,
  TX_ABK,
  TX_DATA,
  TX_GRAPH,
  TX_TIME,
  TX_DETAILS,
  TX_CLEAR,
  TX_CONFIRM,
  TX_CALIBRATE,
  TX_EMPTY,
  TX_PLACE,
  TX_PEAK,
  TX_FORCE,
  TX_MOUNTS,
  TX_FORMAT,
  TX_COUNT
};

// Columns: ES, EN, PT, CA, NO, DE, FR, HI.
// Hindi is Latin transliteration: this font has no Devanagari.
// The text lives in flash. tr() copies one string into RAM when it is drawn.
static const char TXT[TX_COUNT][LANG_COUNT][20] PROGMEM = {
  { "Menú", "Menu", "Menu", "Menú", "Meny", "Menü", "Menu", "Menu" },
  { "Celda de carga", "Load cell", "Célula carga", "Cèl·la càrrega", "Lastcelle", "Wägezelle", "Cellule charge", "Load cell" },
  { "Plataforma", "Platform", "Plataforma", "Plataforma", "Plattform", "Plattform", "Plateforme", "Platform" },
  { "Configuración", "Settings", "Configuração", "Configuració", "Innstillinger", "Einstellungen", "Réglages", "Settings" },
  { "Test", "Test", "Teste", "Test", "Test", "Test", "Test", "Jaanch" },
  { "Historial", "History", "Histórico", "Historial", "Historikk", "Verlauf", "Historique", "Itihas" },
  { "Factor", "Factor", "Fator", "Factor", "Faktor", "Faktor", "Facteur", "Gunank" },
  { "Idioma", "Language", "Idioma", "Idioma", "Språk", "Sprache", "Langue", "Bhasha" },
  { "Volver", "Back", "Voltar", "Tornar", "Tilbake", "Zurück", "Retour", "Wapas" },
  { "Sin datos", "No data", "Sem dados", "Sense dades", "Ingen data", "Keine Daten", "Sans données", "Koi data nahi" },
  { "Click: volver", "Click: back", "Clique: voltar", "Clic: tornar", "Klikk: tilbake", "Klick: zurück", "Clic: retour", "Click: wapas" },
  { "Girar y click", "Turn + click", "Girar e clique", "Gira i clic", "Drei og klikk", "Drehen + Klick", "Tourner + clic", "Ghumao + click" },
  { "En plataforma", "On platform", "Na plataforma", "A la plataforma", "Pa plattform", "Auf Plattform", "Sur plateforme", "Platform par" },
  { "Drop jump", "Drop jump", "Drop jump", "Drop jump", "Drop jump", "Drop jump", "Drop jump", "Drop jump" },
  { "Múltiples", "Multiple", "Múltiplos", "Múltiples", "Flere hopp", "Mehrfach", "Multiples", "Kai jumps" },
  { "Click: iniciar", "Click: start", "Clique: iniciar", "Clic: iniciar", "Klikk: start", "Klick: start", "Clic: lancer", "Click: start" },
  { "Click: otra", "Click: again", "Clique: outra", "Clic: altra", "Klikk: igjen", "Klick: nochmal", "Clic: encore", "Click: phir" },
  { "Click: fin", "Click: stop", "Clique: fim", "Clic: fi", "Klikk: stopp", "Klick: stopp", "Clic: stop", "Click: stop" },
  { "Subite", "Step on", "Suba", "Puja", "Stå på", "Drauf", "Montez", "Chadho" },
  { "Saltá", "Jump", "Salte", "Salta", "Hopp", "Spring", "Saute", "Kudo" },
  { "Caé y saltá", "Drop and jump", "Caia e salte", "Cau i salta", "Fall og hopp", "Fall und spring", "Tombe, saute", "Gir ke kudo" },
  { "Fuera", "Step off", "Saia", "Fora", "Av", "Runter", "Dehors", "Bahar" },
  { "En piso", "On mat", "No piso", "A terra", "På matte", "Am Boden", "Au sol", "Neeche" },
  { "En aire", "In air", "No ar", "En l'aire", "I lufta", "In Luft", "En l'air", "Hawa mein" },
  { "Vuelo", "Flight", "Voo", "Vol", "Flukt", "Flug", "Vol", "Udaan" },
  { "Altura", "Height", "Altura", "Alçada", "Høyde", "Höhe", "Hauteur", "Unchai" },
  { "Contacto", "Contact", "Contato", "Contacte", "Kontakt", "Kontakt", "Contact", "Contact" },
  { "Saltos", "Jumps", "Saltos", "Salts", "Hopp", "Sprünge", "Sauts", "Jumps" },
  { "Media", "Mean", "Média", "Mitjana", "Snitt", "Mittel", "Moyenne", "Ausat" },
  { "Bocina", "Speaker", "Campainha", "Altaveu", "Lyd", "Ton", "Son", "Speaker" },
  { "Si", "On", "Sim", "Si", "Pa", "An", "Oui", "On" },
  { "No", "Off", "Nao", "No", "Av", "Aus", "Non", "Off" },
  { "Rocket jump", "Rocket jump", "Rocket jump", "Rocket jump", "Rocket jump", "Rocket jump", "Rocket jump", "Rocket jump" },
  { "Squat jump", "Squat jump", "Squat jump", "Squat jump", "Squat jump", "Squat jump", "Squat jump", "Squat jump" },
  { "CMJ", "CMJ", "CMJ", "CMJ", "CMJ", "CMJ", "CMJ", "CMJ" },
  { "ABK", "ABK", "ABK", "ABK", "ABK", "ABK", "ABK", "ABK" },
  { "Datos", "Data", "Dados", "Dades", "Data", "Daten", "Données", "Data" },
  { "Gráfico", "Graph", "Gráfico", "Gràfic", "Graf", "Grafik", "Graphe", "Graph" },
  { "Tiempo", "Time", "Tempo", "Temps", "Tid", "Zeit", "Temps", "Time" },
  { "Detalles", "Details", "Detalhes", "Detalls", "Detaljer", "Details", "Détails", "Details" },
  { "Limpiar historial", "Clear history", "Limpar histórico", "Netejar historial", "Slett historikk", "Verlauf löschen", "Effacer historique", "Clear history" },
  { "Confirmar", "Confirm", "Confirmar", "Confirmar", "Bekreft", "Bestätigen", "Confirmer", "Confirm" },
  { "Calibrar", "Calibrate", "Calibrar", "Calibrar", "Kalibrer", "Kalibrieren", "Calibrer", "Calibrate" },
  { "Sin carga", "No load", "Sem carga", "Sense càrrega", "Ingen last", "Ohne Last", "Sans charge", "No load" },
  { "Poné el peso", "Place the mass", "Coloque o peso", "Posa el pes", "Sett vekten", "Gewicht auf", "Posez la masse", "Wazan rakho" },
  { "Pico", "Peak", "Pico", "Pic", "Topp", "Spitze", "Pic", "Peak" },
  { "Fuerza", "Force", "Força", "Força", "Kraft", "Kraft", "Force", "Force" },
  { "Sujeciones", "Anchors", "Fixações", "Subjeccions", "Fester", "Halter", "Fixations", "Anchors" },
  { "Formatear SD", "Format SD", "Formatar SD", "Formatar SD", "Formater SD", "SD formatieren", "Formater SD", "Format SD" },
};

static const char* const LANG_NAME[LANG_COUNT] = {
  "Español",
  "English",
  "Português",
  "Català",
  "Norsk",
  "Deutsch",
  "Français",
  "Hindi",
};

static const char* const LANG_CODE[LANG_COUNT] = {
  "ES", "EN", "PT", "CA", "NO", "DE", "FR", "HI"
};

enum : uint8_t {
  SCREEN_SPLASH = 0,
  SCREEN_MENU,
  SCREEN_CELL_TEST,
  SCREEN_CELL_HIST,
  SCREEN_MAT_HIST,
  SCREEN_HIST_DATA,
  SCREEN_GRAPH,
  SCREEN_MULTI_MENU,
  SCREEN_CLEAR,
  SCREEN_FORMAT,
  SCREEN_JUMP,
  SCREEN_CELL_CAL,
  SCREEN_FORCE_MENU,
  SCREEN_FORCE_DATA,
  SCREEN_FORCE_GRAPH
};

enum : uint8_t {
  MENU_ROOT = 0,
  MENU_CELL,
  MENU_MAT,
  MENU_CONFIG,
  MENU_LANGUAGE,
  MENU_JUMP,
  MENU_PLATFORM_TYPE
};

enum : uint8_t {
  EDIT_NONE = 0,
  EDIT_G,
  EDIT_FACTOR
};

static uint8_t screen = SCREEN_SPLASH;
static uint32_t splashUntil = 0;
static uint8_t menuId = MENU_ROOT;
static uint8_t sel = 0;
static uint8_t menuStack[4];
static uint8_t selStack[4];
static uint8_t stackDepth = 0;
static uint8_t menuWindow = 0;
static bool editing = false;
static uint8_t editField = EDIT_NONE;
static int16_t editBackup = 0;
static bool blinkOn = true;
static uint32_t lastBlinkMs = 0;

// Mat: LOW = on the mat (closes to GND), HIGH = in the air.
static const uint32_t CONTACT_DEBOUNCE_US = 15000;
static const uint32_t FLIGHT_MIN_US = 100000;
static const uint32_t FLIGHT_MAX_US = 1500000;

enum : uint8_t {
  TYPE_ON_PLATFORM = 0,
  TYPE_DROP,
  TYPE_MULTI,
  TYPE_ROCKET,
  TYPE_SQUAT,
  TYPE_CMJ,
  TYPE_ABK
};

enum : uint8_t {
  PHASE_READY = 0,
  PHASE_MOUNT,
  PHASE_JUMP,
  PHASE_FLIGHT,
  PHASE_DROP_AIR,
  PHASE_DROP_FALL,
  PHASE_DROP_GROUND,
  PHASE_RESULT
};

struct ContactEdge {
  uint32_t us;
  uint8_t nivel;
};

static volatile ContactEdge contactQ[8];
static volatile uint8_t contactQw = 0;
static volatile uint8_t contactQr = 0;
static uint32_t lastEdgeUs = 0;
static uint8_t contactLevel = HIGH;
static bool contactIrq = false;

static uint8_t jumpType = TYPE_ON_PLATFORM;
static uint8_t jumpPhase = PHASE_READY;
static uint8_t jumpSel = 0;
static uint32_t markUs = 0;
static uint32_t flightUs = 0;
static uint32_t contactUs = 0;
static uint16_t jumpCount = 0;
static uint32_t sumDeciCm = 0;
static uint32_t sumContactUs = 0;
static uint32_t sumFlightForQ = 0;
static uint16_t contactCount = 0;
static uint8_t multiSeconds = 10;
static bool editingTime = false;
static uint32_t multiUntil = 0;
static uint8_t histDetail = 0;
static uint32_t lastDeciCm = 0;

static const uint8_t HIST_MAX = 20;

struct JumpRecord {
  uint8_t type;
  uint8_t reserved;  // keeps the EEPROM record aligned; do not remove
  uint16_t order;
  uint16_t deciCm;
  uint16_t flightMs;
  uint16_t contactMs;
};

static JumpRecord history[HIST_MAX];
static uint8_t histCount = 0;
static uint8_t histSel = 0;
static uint16_t histOrder = 0;
static bool seriesOpen = false;
static uint16_t seriesOrder = 0;

struct TestView {
  uint8_t start;
  uint8_t n;
};

static TestView tests[HIST_MAX];
static uint8_t testCount = 0;
static uint8_t multiSel = 0;
static uint8_t dataSel = 0;
static uint8_t graphMetric = 0;
static uint8_t clearSel = 0;

// HX711 channel A, gain 128. One extra clock pulse after the 24 data bits.
static const uint8_t FORCE_HIST_MAX = 20;
static const uint8_t FORCE_BINS = 100;
static const int EEPROM_CELL = 340;
static const int EEPROM_CAL_KG = 328;
static const int EEPROM_MOUNTS = 324;
static const int EEPROM_FORCE = 360;
static const uint16_t CELL_MAGIC = 0x4331;
static const uint16_t CAL_KG_MAGIC = 0x4B32;
static const uint16_t CAL_KG_MAGIC_V1 = 0x4B31;
static const uint16_t MOUNTS_MAGIC = 0x4D31;
static const uint16_t FORCE_MAGIC = 0x4632;

enum : uint8_t {
  CELL_READY = 0,
  CELL_RUN,
  CELL_RESULT
};

enum : uint8_t {
  CAL_TARE = 0,
  CAL_MASS,
  CAL_CAPTURE
};

struct ForceRecord {
  uint16_t order;
  uint8_t seconds;
  uint8_t pad;
  uint16_t peakN;
  uint16_t meanN;
};

static int32_t cellOffset = 0;
static int32_t countsPerKg = 0;
static int32_t cellRaw = 0;
static uint32_t cellLastMs = 0;
static bool cellSeen = false;
static int32_t rawPeak = 0;
static uint16_t cellN = 0;
static bool cellCalibrated = false;
static uint8_t cellPhase = CELL_READY;
static uint8_t cellSel = 0;
static uint8_t forceSeconds = 10;
static bool editingForceTime = false;
static uint32_t forceUntil = 0;
static uint32_t forceStartMs = 0;
static uint16_t forcePeak = 0;
static uint32_t forceSum = 0;
static uint16_t forceSamples = 0;
static bool forceSaved = false;
static uint32_t cellUiMs = 0;
static uint16_t forceWave[FORCE_BINS];
static uint8_t forceHit[FORCE_BINS];
static uint8_t forceWaveUsed = 0;
static uint16_t forceWaveOrder = 0;
static bool forceWaveValid = false;
static ForceRecord forceHist[FORCE_HIST_MAX];
static uint8_t forceCount = 0;
static uint16_t forceOrder = 0;
static uint8_t forceSel = 0;
static uint8_t forceDetail = 0;
static uint8_t forceMenuSel = 0;
static uint8_t calPhase = CAL_TARE;
static uint8_t calSel = 0;
static uint16_t calDeciKg = 100;
static const uint16_t CAL_DECI_MIN = 1;
static const uint16_t CAL_DECI_MAX = 1000;
static bool editingCalKg = false;
static bool calMiss = false;
static uint8_t mounts = 1;

// Per-second trace of the force test in progress. Four finished traces
// stay in EEPROM; a fifth replaces the oldest. The SD card, when it is
// mounted, also stores every HX711 sample for the laboratory comparison.
static const uint8_t SEC_SLOTS = 4;
static const uint8_t SEC_MAX = 60;
static const int SEC_REC = 14;
static const int SEC_STRIDE = 4 + (int)SEC_MAX * SEC_REC;
static const int EEPROM_SEC_DIR = 544;
static const int EEPROM_SEC_BASE = 560;
static const uint16_t SEC_MAGIC = 0x5331;

static uint16_t secMeanN[SEC_MAX];
static uint16_t secPeakN[SEC_MAX];
static int32_t secMeanRaw[SEC_MAX];
static int32_t secPeakRaw[SEC_MAX];
static uint8_t secSamples[SEC_MAX];
static uint8_t secUsed = 0;
static uint8_t secNext = 0;
static uint16_t sdSeq = 0;
static bool sdReady = false;
static bool sdLogging = false;
static bool sdWrote = false;
static bool sdForced = false;
static int8_t sdAnnounced = -1;

struct SecHead {
  uint16_t order;
  uint8_t seconds;
};

static SecHead secHead[SEC_SLOTS];
static bool secAccOpen = false;
static uint8_t secAcc = 0;
static uint16_t secAccN = 0;
static uint32_t secAccSumN = 0;
static uint16_t secAccPeakN = 0;
static int32_t secAccSumRaw = 0;
static int32_t secAccPeakRaw = 0;

static void sdInit(bool ignoreDetect);
static bool formatSd();

// Edges are queued because a full-frame refresh blocks the CPU.
static void isrContact() {
  uint8_t siguiente = (uint8_t)((contactQw + 1) & 7);
  if (siguiente == contactQr) return;
  contactQ[contactQw].us = micros();
  contactQ[contactQw].nivel = (uint8_t)digitalRead(PIN_CONTACT);
  contactQw = siguiente;
}

static bool speakerOn = true;

void beep(uint16_t hz, uint16_t ms) {
  if (!speakerOn) {
#if BUZZER_ACTIVE
    digitalWrite(PIN_BEEPER, LOW);
    beepUntil = 0;
#else
    noTone(PIN_BEEPER);
#endif
    return;
  }
#if BUZZER_ACTIVE
  digitalWrite(PIN_BEEPER, HIGH);
  beepUntil = millis() + ms;
  (void)hz;
#else
  tone(PIN_BEEPER, hz, ms);
  beepUntil = 0;
#endif
}

void serviceBeep() {
#if BUZZER_ACTIVE
  if (beepUntil != 0 && (int32_t)(millis() - beepUntil) >= 0) {
    digitalWrite(PIN_BEEPER, LOW);
    beepUntil = 0;
  }
#endif
}

void startupTune() {
  const uint16_t notas[] = {523, 659, 784};
  for (uint8_t i = 0; i < 3; i++) {
    beep(notas[i], 90);
    delay(110);
    serviceBeep();
  }
}

void readEncoder() {
  uint8_t now = 0;
  if (digitalRead(PIN_EN_A)) now |= 0x02;
  if (digitalRead(PIN_EN_B)) now |= 0x01;

  encState = ((encState << 2) | now) & 0x0F;
  int8_t step = ENC_TABLE[encState];
  if (step == 0) return;

  encAccum += step * encDir;
  if (encAccum >= COUNTS_PER_STEP || encAccum <= -COUNTS_PER_STEP) {
    encPending += (encAccum > 0) ? 1 : -1;
    encAccum += (encAccum > 0) ? -COUNTS_PER_STEP : COUNTS_PER_STEP;
    dirty = true;
  }
}

void readClick() {
  uint8_t v = digitalRead(PIN_CLICK);
  if (v != clickSample) {
    clickSample = v;
    clickChangeMs = millis();
  }
  if ((millis() - clickChangeMs) > 25) {
    clickDown = (v == LOW);  // the switch closes to GND
  }

  if (clickDown && !clickWasDown) {
    pressedAt = millis();
    longFired = false;
    dirty = true;
  } else if (clickDown && !longFired && (millis() - pressedAt) >= LONG_CLICK_MS) {
    longFired = true;
    pendingLong = true;
    dirty = true;
  } else if (!clickDown && clickWasDown) {
    if (!longFired) pendingShort = true;
    dirty = true;
  }
  clickWasDown = clickDown;
}

void readSerial() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == 'b' || c == 'B') {
      beep(440, 200);
      Serial.println(F("beep"));
    } else if (c == 'i' || c == 'I') {
      encDir = -encDir;
      Serial.println(encDir > 0 ? F("sentido +") : F("sentido -"));
    } else if (c == 's' || c == 'S') {
      sdInit(true);
    }
  }
}

// Two slots so one snprintf can read two translations at the same time.
static char trCopy[2][20];
static uint8_t trSlot = 0;

static const char* tr(uint8_t id) {
  if (id >= TX_COUNT) return "";
  uint8_t lang = (language < LANG_COUNT) ? language : (uint8_t)LANG_ES;
  trSlot ^= 1;
  strcpy_P(trCopy[trSlot], TXT[id][lang]);
  return trCopy[trSlot];
}

static void tic() { beep(1800, 12); }
static void toc() { beep(988, 40); }
static void tocLargo() { beep(494, 80); }

static int16_t clamp(int16_t v, int16_t lo, int16_t hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

static void formatFixed(char* dst, size_t n, int16_t value, int16_t scale) {
  int16_t whole = value / scale;
  int16_t frac = value % scale;
  if (frac < 0) frac = (int16_t)(-frac);
  if (scale == 1000) snprintf(dst, n, "%d.%03d", (int)whole, (int)frac);
  else snprintf(dst, n, "%d.%02d", (int)whole, (int)frac);
}

static bool configFormatVisible() {
  return sdReady;
}

static uint8_t menuCount() {
  if (menuId == MENU_LANGUAGE) return (uint8_t)(LANG_COUNT + 1);
  if (menuId == MENU_JUMP) return 4;
  if (menuId == MENU_PLATFORM_TYPE) return 5;
  if (menuId == MENU_CONFIG) return configFormatVisible() ? 8 : 7;
  if (menuId == MENU_CELL) return 4;
  return 3;
}

static const char* itemText(uint8_t i) {
  if (menuId == MENU_LANGUAGE) {
    if (i < LANG_COUNT) return LANG_NAME[i];
    return tr(TX_BACK);
  }
  if (menuId == MENU_JUMP) {
    if (i == 0) return tr(TX_ON_PLATFORM);
    if (i == 1) return tr(TX_DROP);
    if (i == 2) return tr(TX_MULTIPLE);
    return tr(TX_BACK);
  }
  if (menuId == MENU_PLATFORM_TYPE) {
    if (i == 0) return tr(TX_ROCKET);
    if (i == 1) return tr(TX_SQUAT);
    if (i == 2) return tr(TX_CMJ);
    if (i == 3) return tr(TX_ABK);
    return tr(TX_BACK);
  }
  if (menuId == MENU_ROOT) {
    if (i == 0) return tr(TX_LOAD_CELL);
    if (i == 1) return tr(TX_PLATFORM);
    return tr(TX_CONFIG);
  }
  if (menuId == MENU_CELL) {
    if (i == 0) return tr(TX_TEST);
    if (i == 1) return tr(TX_HISTORY);
    if (i == 2) return tr(TX_CALIBRATE);
    return tr(TX_BACK);
  }
  if (menuId == MENU_MAT) {
    if (i == 0) return tr(TX_TEST);
    if (i == 1) return tr(TX_HISTORY);
    return tr(TX_BACK);
  }
  if (i == 0) {
    char num[8];
    formatFixed(num, sizeof(num), gMilli, 1000);
    snprintf(lineBuf, sizeof(lineBuf), "g %s m/s2", num);
    return lineBuf;
  }
  if (i == 1) {
    char num[8];
    formatFixed(num, sizeof(num), factorHundredths, 100);
    snprintf(lineBuf, sizeof(lineBuf), "%s %s", tr(TX_FACTOR), num);
    return lineBuf;
  }
  if (i == 2) {
    snprintf(lineBuf, sizeof(lineBuf), "%s  %s", tr(TX_LANGUAGE), LANG_NAME[language]);
    return lineBuf;
  }
  if (i == 3) {
    snprintf(lineBuf, sizeof(lineBuf), "%s  %s", tr(TX_SPEAKER), tr(speakerOn ? TX_ON : TX_OFF));
    return lineBuf;
  }
  if (i == 4) {
    snprintf(lineBuf, sizeof(lineBuf), "%s  %u", tr(TX_MOUNTS), (unsigned)mounts);
    return lineBuf;
  }
  if (configFormatVisible() && i == 5) return tr(TX_FORMAT);
  if (i == (configFormatVisible() ? 6 : 5)) return tr(TX_CLEAR);
  return tr(TX_BACK);
}

static void enterMenu(uint8_t id) {
  if (stackDepth < 4) {
    menuStack[stackDepth] = menuId;
    selStack[stackDepth] = sel;
    stackDepth++;
  }
  menuId = id;
  sel = 0;
  menuWindow = 0;
  dirty = true;
}

static void enterLanguage() {
  enterMenu(MENU_LANGUAGE);
  sel = language;
  if (language >= MENU_ROWS) menuWindow = (uint8_t)(language - MENU_ROWS + 1);
}

static void leaveMenu() {
  if (stackDepth == 0) return;
  stackDepth--;
  menuId = menuStack[stackDepth];
  sel = selStack[stackDepth];
  menuWindow = 0;
  dirty = true;
}

static void beginEdit() {
  editing = true;
  blinkOn = true;
  lastBlinkMs = millis();
  if (sel == 0) {
    editField = EDIT_G;
    editBackup = gMilli;
  } else {
    editField = EDIT_FACTOR;
    editBackup = factorHundredths;
  }
  dirty = true;
}

static void confirmEdit() {
  editing = false;
  editField = EDIT_NONE;
  Serial.print(F("g="));
  Serial.print(gMilli);
  Serial.print(F(" factor="));
  Serial.print(factorHundredths);
  Serial.print(F(" language="));
  Serial.println(LANG_CODE[language]);
  dirty = true;
}

static void cancelEdit() {
  if (editField == EDIT_G) gMilli = editBackup;
  else if (editField == EDIT_FACTOR) factorHundredths = editBackup;
  editing = false;
  editField = EDIT_NONE;
  dirty = true;
}

static void adjustValue(int8_t step) {
  if (editField == EDIT_G) {
    gMilli = clamp((int16_t)(gMilli + step * G_STEP), G_MIN, G_MAX);
  } else if (editField == EDIT_FACTOR) {
    factorHundredths = clamp((int16_t)(factorHundredths + step), FACTOR_MIN, FACTOR_MAX);
  }
  blinkOn = true;
  lastBlinkMs = millis();
  dirty = true;
}

static void moveSelection(int8_t step) {
  uint8_t n = menuCount();
  int16_t s = (int16_t)sel;
  while (step > 0) {
    s++;
    if (s >= n) s = 0;
    step--;
  }
  while (step < 0) {
    s--;
    if (s < 0) s = (int16_t)(n - 1);
    step++;
  }
  sel = (uint8_t)s;
  fitWindow();
  dirty = true;
}

static void fitWindow() {
  uint8_t n = menuCount();
  if (n <= MENU_ROWS) {
    menuWindow = 0;
    return;
  }
  if (sel < menuWindow) menuWindow = sel;
  if (sel >= (uint8_t)(menuWindow + MENU_ROWS)) {
    menuWindow = (uint8_t)(sel - (MENU_ROWS - 1));
  }
}

static const char* typeName(uint8_t type) {
  if (type == TYPE_DROP) return tr(TX_DROP);
  if (type == TYPE_MULTI) return tr(TX_MULTIPLE);
  if (type == TYPE_ROCKET) return tr(TX_ROCKET);
  if (type == TYPE_SQUAT) return tr(TX_SQUAT);
  if (type == TYPE_CMJ) return tr(TX_CMJ);
  if (type == TYPE_ABK) return tr(TX_ABK);
  return tr(TX_ON_PLATFORM);
}

static uint32_t heightDeciCm(uint32_t us) {
  // h = g * t^2 / 8, shown in centimetres with one decimal (deci-cm).
  float t = us / 1000000.0f;
  float g = gMilli / 1000.0f;
  float cm = g * t * t * 12.5f;
  if (cm < 0.0f) cm = 0.0f;
  if (cm > 300.0f) cm = 300.0f;
  return (uint32_t)(cm * 10.0f + 0.5f);
}

static void saveJump(uint32_t us) {
  if (histCount >= HIST_MAX) {
    memmove(&history[0], &history[1], (HIST_MAX - 1) * sizeof(JumpRecord));
    histCount = HIST_MAX - 1;
  }
  JumpRecord& r = history[histCount];
  r.type = jumpType;
  r.reserved = 0;
  if (jumpType == TYPE_MULTI) {
    if (!seriesOpen) {
      if (histOrder < 65535) histOrder++;
      seriesOrder = histOrder;
      seriesOpen = true;
    }
    r.order = seriesOrder;
  } else {
    if (histOrder < 65535) histOrder++;
    r.order = histOrder;
  }
  r.deciCm = (uint16_t)lastDeciCm;
  r.flightMs = (uint16_t)((us + 500UL) / 1000UL);
  if ((jumpType == TYPE_DROP || jumpType == TYPE_MULTI) && contactUs > 0) {
    uint32_t ms = (contactUs + 500UL) / 1000UL;
    if (ms > 65535UL) ms = 65535UL;
    r.contactMs = (uint16_t)ms;
    sumContactUs += contactUs;
    sumFlightForQ += us;
    contactCount++;
  } else {
    r.contactMs = 0;
  }
  histCount++;
  saveHistory();
}

// History image at address 0. Changing the layout requires a new HIST_MAGIC.
static const uint16_t HIST_MAGIC = 0x4832;

static void saveHistory() {
  struct Guardado {
    uint16_t magic;
    uint16_t order;
    uint8_t count;
    uint8_t pad;
    JumpRecord items[HIST_MAX];
  } g;
  g.magic = HIST_MAGIC;
  g.order = histOrder;
  g.count = histCount;
  g.pad = 0;
  memcpy(g.items, history, sizeof(g.items));
  EEPROM.put(0, g);
}

static void loadHistory() {
  struct Guardado {
    uint16_t magic;
    uint16_t order;
    uint8_t count;
    uint8_t pad;
    JumpRecord items[HIST_MAX];
  } g;
  EEPROM.get(0, g);
  if (g.magic != HIST_MAGIC || g.count > HIST_MAX) {
    histCount = 0;
    histOrder = 0;
    return;
  }
  histCount = g.count;
  histOrder = g.order;
  memcpy(history, g.items, sizeof(history));
}

static void clearHistory() {
  memset(history, 0, sizeof(history));
  histCount = 0;
  histOrder = 0;
  testCount = 0;
  seriesOpen = false;
  saveHistory();
  clearForceHistory();
}

// Speaker flag lives past the history image so the two layouts stay independent.
static const int EEPROM_SPEAKER = 320;
static const uint16_t SPEAKER_MAGIC = 0x4231;

static void saveSpeaker() {
  struct Guardado {
    uint16_t magic;
    uint8_t enabled;
  } g;
  g.magic = SPEAKER_MAGIC;
  g.enabled = speakerOn ? 1 : 0;
  EEPROM.put(EEPROM_SPEAKER, g);
}

static void loadSpeaker() {
  struct Guardado {
    uint16_t magic;
    uint8_t enabled;
  } g;
  EEPROM.get(EEPROM_SPEAKER, g);
  speakerOn = !(g.magic == SPEAKER_MAGIC && g.enabled == 0);
}

static void toggleSpeaker() {
  speakerOn = !speakerOn;
  saveSpeaker();
  dirty = true;
  if (speakerOn) beep(988, 40);
  Serial.println(speakerOn ? F("speaker on") : F("speaker off"));
}

// Consecutive multiple-jump records that share order are one test.
static void buildTests() {
  testCount = 0;
  uint8_t i = 0;
  while (i < histCount && testCount < HIST_MAX) {
    uint8_t n = 1;
    if (history[i].type == TYPE_MULTI) {
      uint16_t ord = history[i].order;
      while ((uint8_t)(i + n) < histCount &&
             history[i + n].type == TYPE_MULTI &&
             history[i + n].order == ord) {
        n++;
      }
    }
    tests[testCount].start = i;
    tests[testCount].n = n;
    testCount++;
    i = (uint8_t)(i + n);
  }
}

static void openHistory() {
  buildTests();
  histSel = 0;
  screen = SCREEN_MAT_HIST;
  dirty = true;
}

static void recordJump(uint32_t us) {
  flightUs = us;
  lastDeciCm = heightDeciCm(us);
  sumDeciCm += lastDeciCm;
  jumpCount++;
  saveJump(us);
  beep(1200, 40);
  Serial.print(F("flight_us="));
  Serial.print(us);
  Serial.print(F(" h_cm_x10="));
  Serial.println(lastDeciCm);
}

static bool flightValid(uint32_t us) {
  return us >= FLIGHT_MIN_US && us <= FLIGHT_MAX_US;
}

static void clearMeasurement() {
  jumpCount = 0;
  sumDeciCm = 0;
  sumContactUs = 0;
  sumFlightForQ = 0;
  contactCount = 0;
  lastDeciCm = 0;
  flightUs = 0;
  contactUs = 0;
  editingTime = false;
  seriesOpen = false;
}

static void openJump(uint8_t type) {
  jumpType = type;
  jumpPhase = PHASE_READY;
  jumpSel = 0;
  clearMeasurement();
  screen = SCREEN_JUMP;
  dirty = true;
}

static void startJump() {
  clearMeasurement();
  if (jumpType == TYPE_MULTI) {
    multiUntil = millis() + (uint32_t)multiSeconds * 1000UL;
  }
  if (jumpType == TYPE_DROP) {
    jumpPhase = (contactLevel == LOW) ? PHASE_DROP_AIR : PHASE_DROP_FALL;
  } else {
    jumpPhase = (contactLevel == LOW) ? PHASE_JUMP : PHASE_MOUNT;
  }
  dirty = true;
}

// Contact time is stored on the jump that follows that ground phase.
// The first jump of a multiple series therefore has contactUs == 0.
static void onContact(uint8_t nivel, uint32_t us) {
  if (screen != SCREEN_JUMP) return;
  if (jumpPhase == PHASE_READY || jumpPhase == PHASE_RESULT) {
    dirty = true;
    return;
  }

  if (jumpType == TYPE_DROP) {
    if (jumpPhase == PHASE_DROP_AIR && nivel == HIGH) {
      jumpPhase = PHASE_DROP_FALL;
    } else if (jumpPhase == PHASE_DROP_FALL && nivel == LOW) {
      markUs = us;
      jumpPhase = PHASE_DROP_GROUND;
    } else if (jumpPhase == PHASE_DROP_GROUND && nivel == HIGH) {
      contactUs = us - markUs;
      markUs = us;
      jumpPhase = PHASE_FLIGHT;
    } else if (jumpPhase == PHASE_FLIGHT && nivel == LOW) {
      uint32_t dt = us - markUs;
      if (flightValid(dt)) {
        recordJump(dt);
        jumpPhase = PHASE_RESULT;
      } else {
        jumpPhase = PHASE_DROP_GROUND;
        markUs = us;
      }
    }
  } else if (jumpPhase == PHASE_MOUNT && nivel == LOW) {
    jumpPhase = PHASE_JUMP;
  } else if (jumpPhase == PHASE_JUMP && nivel == HIGH) {
    if (jumpType == TYPE_MULTI && jumpCount > 0) contactUs = us - markUs;
    else if (jumpType != TYPE_DROP) contactUs = 0;
    markUs = us;
    jumpPhase = PHASE_FLIGHT;
  } else if (jumpPhase == PHASE_FLIGHT && nivel == LOW) {
    uint32_t dt = us - markUs;
    if (flightValid(dt)) {
      recordJump(dt);
      if (jumpType == TYPE_MULTI) {
        markUs = us;
        jumpPhase = PHASE_JUMP;
      } else {
        jumpPhase = PHASE_RESULT;
      }
    } else {
      if (jumpType == TYPE_MULTI) markUs = us;
      jumpPhase = PHASE_JUMP;
    }
  }
  dirty = true;
}

static void readContact() {
  for (;;) {
    uint32_t us;
    uint8_t nivel;
    bool got = false;
    noInterrupts();
    if (contactQr != contactQw) {
      us = contactQ[contactQr].us;
      nivel = contactQ[contactQr].nivel;
      contactQr = (uint8_t)((contactQr + 1) & 7);
      got = true;
    }
    interrupts();
    if (!got) break;
    if (lastEdgeUs != 0 && (uint32_t)(us - lastEdgeUs) < CONTACT_DEBOUNCE_US) continue;
    if (nivel == contactLevel) continue;
    lastEdgeUs = us;
    contactLevel = nivel;
    onContact(nivel, us);
  }

  if (contactIrq) return;
  uint8_t now = (uint8_t)digitalRead(PIN_CONTACT);
  if (now == contactLevel) return;
  uint32_t us = micros();
  if (lastEdgeUs != 0 && (uint32_t)(us - lastEdgeUs) < CONTACT_DEBOUNCE_US) return;
  lastEdgeUs = us;
  contactLevel = now;
  onContact(now, us);
}

static uint8_t jumpOptionCount() {
  if (jumpType == TYPE_MULTI && jumpPhase == PHASE_READY) return 3;
  if (jumpPhase == PHASE_READY || jumpPhase == PHASE_RESULT) return 2;
  if (jumpType == TYPE_MULTI) return 2;
  return 1;
}

static const char* jumpAction() {
  if (jumpPhase == PHASE_READY) return tr(TX_CLICK_START);
  if (jumpPhase == PHASE_RESULT) return tr(TX_CLICK_AGAIN);
  return tr(TX_CLICK_STOP);
}

static void onJumpClick() {
  uint8_t n = jumpOptionCount();
  if (editingTime) {
    editingTime = false;
    dirty = true;
    return;
  }
  if (n == 1 || (uint8_t)(jumpSel + 1) == n) {
    leaveJump();
    return;
  }
  if (jumpPhase == PHASE_READY) {
    if (jumpType == TYPE_MULTI && jumpSel == 0) {
      editingTime = true;
      blinkOn = true;
      lastBlinkMs = millis();
      dirty = true;
      return;
    }
    jumpSel = 0;
    startJump();
    return;
  }
  if (jumpPhase == PHASE_RESULT) {
    jumpPhase = PHASE_READY;
    jumpSel = 0;
    dirty = true;
    return;
  }
  if (jumpType == TYPE_MULTI && jumpCount > 0) jumpPhase = PHASE_RESULT;
  else jumpPhase = PHASE_READY;
  jumpSel = 0;
  dirty = true;
}

static void leaveJump() {
  jumpPhase = PHASE_READY;
  editingTime = false;
  screen = SCREEN_MENU;
  dirty = true;
}

static void activateItem() {
  if (menuId == MENU_ROOT) {
    if (sel == 0) enterMenu(MENU_CELL);
    else if (sel == 1) enterMenu(MENU_MAT);
    else {
      sdInit(false);
      enterMenu(MENU_CONFIG);
    }
    return;
  }
  if (menuId == MENU_CELL) {
    if (sel == 0) openForce();
    else if (sel == 1) openForceHistory();
    else if (sel == 2) openCal();
    else leaveMenu();
    return;
  }
  if (menuId == MENU_MAT) {
    if (sel == 0) enterMenu(MENU_JUMP);
    else if (sel == 1) openHistory();
    else leaveMenu();
    dirty = true;
    return;
  }
  if (menuId == MENU_JUMP) {
    if (sel == 0) enterMenu(MENU_PLATFORM_TYPE);
    else if (sel == 1) openJump(TYPE_DROP);
    else if (sel == 2) openJump(TYPE_MULTI);
    else leaveMenu();
    return;
  }
  if (menuId == MENU_PLATFORM_TYPE) {
    if (sel == 0) openJump(TYPE_ROCKET);
    else if (sel == 1) openJump(TYPE_SQUAT);
    else if (sel == 2) openJump(TYPE_CMJ);
    else if (sel == 3) openJump(TYPE_ABK);
    else leaveMenu();
    return;
  }
  if (menuId == MENU_LANGUAGE) {
    if (sel < LANG_COUNT) {
      language = sel;
      Serial.print(F("language="));
      Serial.println(LANG_CODE[language]);
      dirty = true;
    } else {
      leaveMenu();
    }
    return;
  }
  if (sel == 2) enterLanguage();
  else if (sel == 3) toggleSpeaker();
  else if (sel == 4) cycleMounts();
  else if (configFormatVisible() && sel == 5) {
    clearSel = 0;
    screen = SCREEN_FORMAT;
    dirty = true;
  } else if (sel == (configFormatVisible() ? 6 : 5)) {
    clearSel = 0;
    screen = SCREEN_CLEAR;
    dirty = true;
  } else if (sel == (configFormatVisible() ? 7 : 6)) leaveMenu();
  else beginEdit();
}

static void consumeClicks() {
  pendingShort = false;
  pendingLong = false;
}

static void wrapSel(uint8_t* target, uint8_t last, int8_t step);

static void applyInput() {
  if (screen == SCREEN_SPLASH) {
    if (pendingShort || pendingLong) {
      toc();
      screen = SCREEN_MENU;
      dirty = true;
    }
    encPending = 0;
    consumeClicks();
    return;
  }

  if (screen == SCREEN_CLEAR) {
    int8_t step = encPending;
    encPending = 0;
    bool longPress = pendingLong;
    bool shortPress = pendingShort && !longPress;
    consumeClicks();
    if (step != 0) {
      uint8_t s = (step > 0) ? 1 : 0;
      if (s != clearSel) {
        tic();
        clearSel = s;
        dirty = true;
      }
    }
    if (longPress || (shortPress && clearSel == 1)) {
      if (longPress) tocLargo();
      else toc();
      screen = SCREEN_MENU;
      dirty = true;
    } else if (shortPress) {
      toc();
      clearHistory();
      screen = SCREEN_MENU;
      dirty = true;
    }
    return;
  }

  if (screen == SCREEN_FORMAT) {
    int8_t step = encPending;
    encPending = 0;
    bool longPress = pendingLong;
    bool shortPress = pendingShort && !longPress;
    consumeClicks();
    if (step != 0) {
      uint8_t s = (step > 0) ? 1 : 0;
      if (s != clearSel) {
        tic();
        clearSel = s;
        dirty = true;
      }
    }
    if (longPress || (shortPress && clearSel == 1)) {
      if (longPress) tocLargo();
      else toc();
      screen = SCREEN_MENU;
      dirty = true;
    } else if (shortPress) {
      toc();
      formatSd();
      toc();
      screen = SCREEN_MENU;
      dirty = true;
    }
    return;
  }

  if (screen == SCREEN_JUMP) {
    int8_t step = encPending;
    encPending = 0;
    bool longPress = pendingLong;
    bool shortPress = pendingShort && !longPress;
    consumeClicks();
    if (step != 0) {
      if (editingTime) {
        int16_t t = (int16_t)multiSeconds + step;
        if (t < 5) t = 5;
        if (t > 60) t = 60;
        if ((uint8_t)t != multiSeconds) {
          tic();
          multiSeconds = (uint8_t)t;
          dirty = true;
        }
      } else {
        uint8_t n = jumpOptionCount();
        if (n >= 2) {
          int16_t s = (int16_t)jumpSel + step;
          if (s < 0) s = 0;
          if (s >= n) s = (int16_t)(n - 1);
          if ((uint8_t)s != jumpSel) {
            tic();
            jumpSel = (uint8_t)s;
            dirty = true;
          }
        }
      }
    }
    if (longPress) {
      tocLargo();
      leaveJump();
    } else if (shortPress) {
      toc();
      onJumpClick();
    }
    return;
  }

  if (screen == SCREEN_MAT_HIST) {
    int8_t step = encPending;
    encPending = 0;
    bool longPress = pendingLong;
    bool shortPress = pendingShort && !longPress;
    consumeClicks();
    if (step != 0 && testCount > 0) wrapSel(&histSel, testCount, step);
    if (longPress || (shortPress && (testCount == 0 || histSel == testCount))) {
      if (longPress) tocLargo();
      else toc();
      screen = SCREEN_MENU;
      dirty = true;
    } else if (shortPress) {
      uint8_t k = (uint8_t)(testCount - 1 - histSel);
      if (history[tests[k].start].type == TYPE_MULTI) {
        toc();
        histDetail = k;
        multiSel = 0;
        screen = SCREEN_MULTI_MENU;
        dirty = true;
      }
    }
    return;
  }

  if (screen == SCREEN_MULTI_MENU) {
    int8_t step = encPending;
    encPending = 0;
    bool longPress = pendingLong;
    bool shortPress = pendingShort && !longPress;
    consumeClicks();
    if (step != 0) {
      int16_t s = (int16_t)multiSel + step;
      if (s < 0) s = 0;
      if (s > 2) s = 2;
      if ((uint8_t)s != multiSel) {
        tic();
        multiSel = (uint8_t)s;
        dirty = true;
      }
    }
    if (longPress || (shortPress && multiSel == 2)) {
      if (longPress) tocLargo();
      else toc();
      screen = SCREEN_MAT_HIST;
      dirty = true;
    } else if (shortPress && multiSel == 0) {
      toc();
      dataSel = 0;
      screen = SCREEN_HIST_DATA;
      dirty = true;
    } else if (shortPress && multiSel == 1) {
      toc();
      graphMetric = 0;
      screen = SCREEN_GRAPH;
      dirty = true;
    }
    return;
  }

  if (screen == SCREEN_HIST_DATA) {
    int8_t step = encPending;
    encPending = 0;
    bool longPress = pendingLong;
    bool shortPress = pendingShort && !longPress;
    consumeClicks();
    uint8_t seriesJumps = (histDetail < testCount) ? tests[histDetail].n : 0;
    uint8_t dataLimit = (uint8_t)(seriesJumps + 1);
    if (step != 0 && seriesJumps > 0) wrapSel(&dataSel, dataLimit, step);
    if (longPress || (shortPress && (seriesJumps == 0 || dataSel == dataLimit))) {
      if (longPress) tocLargo();
      else toc();
      screen = SCREEN_MULTI_MENU;
      dirty = true;
    }
    return;
  }

  if (screen == SCREEN_GRAPH) {
    int8_t step = encPending;
    encPending = 0;
    bool longPress = pendingLong;
    bool shortPress = pendingShort && !longPress;
    consumeClicks();
    if (step != 0) {
      tic();
      while (step > 0) {
        graphMetric = (uint8_t)((graphMetric + 1) % 3);
        step--;
      }
      while (step < 0) {
        graphMetric = (uint8_t)((graphMetric + 2) % 3);
        step++;
      }
      dirty = true;
    }
    if (longPress || shortPress) {
      if (longPress) tocLargo();
      else toc();
      screen = SCREEN_MULTI_MENU;
      dirty = true;
    }
    return;
  }

  if (cellScreen()) {
    applyCellInput();
    return;
  }

  if (screen != SCREEN_MENU) {
    encPending = 0;
    if (pendingShort || pendingLong) {
      toc();
      screen = SCREEN_MENU;
      dirty = true;
    }
    consumeClicks();
    return;
  }

  int8_t step = encPending;
  encPending = 0;
  bool longPress = pendingLong;
  bool shortPress = pendingShort && !longPress;
  consumeClicks();

  if (editing) {
    if (step != 0) {
      tic();
      adjustValue(step);
    }
    if (shortPress) {
      toc();
      confirmEdit();
    } else if (longPress) {
      tocLargo();
      cancelEdit();
    }
    return;
  }

  if (step != 0) {
    tic();
    moveSelection(step);
  }
  if (shortPress) {
    toc();
    activateItem();
  } else if (longPress && stackDepth > 0) {
    tocLargo();
    leaveMenu();
  }
}

static void drawBar(const char* titulo) {
  u8g2.setDrawColor(1);
  u8g2.drawBox(0, 0, 128, 15);
  u8g2.setDrawColor(0);
  u8g2.drawUTF8(4, 12, titulo);
  u8g2.setDrawColor(1);
}

static void drawRow(uint8_t row, const char* text, bool selected, bool hidden, bool marker) {
  uint8_t y = (uint8_t)(25 + row * 12);
  if (selected) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, y - 9, 128, 12);
    u8g2.setDrawColor(0);
  } else {
    u8g2.setDrawColor(1);
  }
  if (!hidden) u8g2.drawUTF8(4, y, text);
  if (marker) u8g2.drawBox(118, y - 6, 5, 5);
  u8g2.setDrawColor(1);
}

static const char* menuTitle() {
  if (editing) return tr(TX_EDITING);
  if (menuId == MENU_CELL) return tr(TX_LOAD_CELL);
  if (menuId == MENU_MAT) return tr(TX_PLATFORM);
  if (menuId == MENU_JUMP) return tr(TX_TEST);
  if (menuId == MENU_PLATFORM_TYPE) return tr(TX_ON_PLATFORM);
  if (menuId == MENU_CONFIG) return tr(TX_CONFIG);
  if (menuId == MENU_LANGUAGE) return tr(TX_LANGUAGE);
  return tr(TX_MENU);
}

// Forsal mark: simplified outline of Mendoza province, north up.
static void drawSplash() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar("Forsal");
  u8g2.setDrawColor(0);
  u8g2.drawUTF8(106, 12, "1.0");

  u8g2.setDrawColor(1);
  static const uint8_t mx[] = {
    52, 57, 64, 70, 70, 76, 76, 73, 75, 72, 68, 62, 51, 51
  };
  static const uint8_t my[] = {
    26, 19, 18, 19, 23, 23, 32, 37, 42, 48, 54, 62, 52, 36
  };
  const uint8_t n = 14;
  for (uint8_t i = 0; i < n; i++) {
    uint8_t j = (uint8_t)((i + 1) % n);
    u8g2.drawLine(mx[i], my[i], mx[j], my[j]);
  }
  st7920SendFrame();
}

static void drawClear() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(tr(TX_CLEAR));
  u8g2.setDrawColor(1);
  drawRow(1, tr(TX_CONFIRM), clearSel == 0, false, false);
  drawRow(2, tr(TX_BACK), clearSel == 1, false, false);
  st7920SendFrame();
}

static void drawFormat() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(tr(TX_FORMAT));
  u8g2.setDrawColor(1);
  drawRow(1, tr(TX_CONFIRM), clearSel == 0, false, false);
  drawRow(2, tr(TX_BACK), clearSel == 1, false, false);
  st7920SendFrame();
}

static void drawMenu() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(menuTitle());

  fitWindow();
  uint8_t n = menuCount();
  for (uint8_t row = 0; row < MENU_ROWS && (uint8_t)(menuWindow + row) < n; row++) {
    uint8_t i = (uint8_t)(menuWindow + row);
    bool chosen = (i == sel);
    bool hidden = editing && chosen && !blinkOn;
    bool marker = (menuId == MENU_LANGUAGE && i < LANG_COUNT && i == language);
    drawRow(row, itemText(i), chosen, hidden, marker);
  }
  st7920SendFrame();
}

static void drawSeconds(uint8_t y, const char* label, uint32_t us) {
  uint32_t ms = (us + 500) / 1000;
  snprintf(lineBuf, sizeof(lineBuf), "%s %lu.%03lu s",
           label, (unsigned long)(ms / 1000), (unsigned long)(ms % 1000));
  u8g2.drawUTF8(4, y, lineBuf);
}

static void drawCm(uint8_t y, const char* label, uint32_t deci) {
  snprintf(lineBuf, sizeof(lineBuf), "%s %lu.%lu cm",
           label, (unsigned long)(deci / 10), (unsigned long)(deci % 10));
  u8g2.drawUTF8(4, y, lineBuf);
}

// Q = flight / contact, in hundredths. Zero when there is no contact.
static uint16_t qHundredths(uint32_t flight, uint32_t contact) {
  if (contact == 0) return 0;
  float q = (float)flight / (float)contact;
  if (q > 99.99f) q = 99.99f;
  return (uint16_t)(q * 100.0f + 0.5f);
}

static uint16_t secondsLeft() {
  int32_t d = (int32_t)(multiUntil - millis());
  if (d <= 0) return 0;
  return (uint16_t)(((uint32_t)d + 999UL) / 1000UL);
}

static const char* phaseText() {
  if (jumpPhase == PHASE_MOUNT) return tr(TX_STEP_ON);
  if (jumpPhase == PHASE_DROP_AIR) return tr(TX_STEP_OFF);
  if (jumpPhase == PHASE_DROP_FALL) return tr(TX_DROP_AND_JUMP);
  if (jumpPhase == PHASE_FLIGHT) return tr(TX_IN_AIR);
  return tr(TX_JUMP);
}

static void drawJump() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(typeName(jumpType));
  u8g2.setDrawColor(1);

  uint8_t optionCount = jumpOptionCount();
  bool backOnly = (optionCount == 1);

  if (jumpPhase == PHASE_READY && jumpType == TYPE_MULTI) {
    snprintf(lineBuf, sizeof(lineBuf), "%s %u s", tr(TX_TIME), (unsigned)multiSeconds);
    drawRow(0, lineBuf, jumpSel == 0, editingTime && !blinkOn, false);
    drawRow(1, tr(TX_CLICK_START), jumpSel == 1, false, false);
    drawRow(2, tr(TX_BACK), jumpSel == 2, false, false);
    st7920SendFrame();
    return;
  }

  if (jumpPhase == PHASE_READY) {
    u8g2.drawUTF8(4, 28, contactLevel == LOW ? tr(TX_ON_MAT) : tr(TX_IN_AIR));
  } else if (jumpPhase == PHASE_RESULT && jumpType == TYPE_MULTI) {
    snprintf(lineBuf, sizeof(lineBuf), "%s %u", tr(TX_JUMPS), (unsigned)jumpCount);
    u8g2.drawUTF8(4, 26, lineBuf);
    if (contactCount > 0) {
      uint32_t msC = (sumContactUs / contactCount + 500UL) / 1000UL;
      uint16_t q = qHundredths(sumFlightForQ, sumContactUs);
      snprintf(lineBuf, sizeof(lineBuf), "%u.%ucm c%lu.%03lu Q%u.%02u",
               (unsigned)((jumpCount ? sumDeciCm / jumpCount : 0) / 10),
               (unsigned)((jumpCount ? sumDeciCm / jumpCount : 0) % 10),
               (unsigned long)(msC / 1000), (unsigned long)(msC % 1000),
               (unsigned)(q / 100), (unsigned)(q % 100));
    } else {
      snprintf(lineBuf, sizeof(lineBuf), "%u.%u cm",
               (unsigned)((jumpCount ? sumDeciCm / jumpCount : 0) / 10),
               (unsigned)((jumpCount ? sumDeciCm / jumpCount : 0) % 10));
    }
    u8g2.drawUTF8(4, 38, lineBuf);
  } else if (jumpPhase == PHASE_RESULT && jumpType == TYPE_DROP) {
    uint32_t msV = (flightUs + 500) / 1000;
    snprintf(lineBuf, sizeof(lineBuf), "%lu.%lu cm  t %lu.%03lu",
             (unsigned long)(lastDeciCm / 10), (unsigned long)(lastDeciCm % 10),
             (unsigned long)(msV / 1000), (unsigned long)(msV % 1000));
    u8g2.drawUTF8(4, 26, lineBuf);
    uint32_t msC = (contactUs + 500) / 1000;
    uint16_t q = qHundredths(flightUs, contactUs);
    snprintf(lineBuf, sizeof(lineBuf), "c %lu.%03lu  Q %u.%02u",
             (unsigned long)(msC / 1000), (unsigned long)(msC % 1000),
             (unsigned)(q / 100), (unsigned)(q % 100));
    u8g2.drawUTF8(4, 38, lineBuf);
  } else if (jumpPhase == PHASE_RESULT) {
    drawSeconds(26, tr(TX_FLIGHT), flightUs);
    drawCm(38, tr(TX_HEIGHT), lastDeciCm);
  } else if (jumpType == TYPE_MULTI && jumpCount > 0) {
    snprintf(lineBuf, sizeof(lineBuf), "%u s   %s %u",
             (unsigned)secondsLeft(), tr(TX_JUMPS), (unsigned)jumpCount);
    u8g2.drawUTF8(4, 26, lineBuf);
    if (contactUs > 0) {
      uint32_t msC = (contactUs + 500UL) / 1000UL;
      uint16_t q = qHundredths(flightUs, contactUs);
      snprintf(lineBuf, sizeof(lineBuf), "%lu.%lucm c%lu.%03lu Q%u.%02u",
               (unsigned long)(lastDeciCm / 10), (unsigned long)(lastDeciCm % 10),
               (unsigned long)(msC / 1000), (unsigned long)(msC % 1000),
               (unsigned)(q / 100), (unsigned)(q % 100));
    } else {
      snprintf(lineBuf, sizeof(lineBuf), "%lu.%lu cm",
               (unsigned long)(lastDeciCm / 10), (unsigned long)(lastDeciCm % 10));
    }
    u8g2.drawUTF8(4, 38, lineBuf);
  } else if (jumpType == TYPE_MULTI) {
    snprintf(lineBuf, sizeof(lineBuf), "%u s", (unsigned)secondsLeft());
    u8g2.drawUTF8(4, 26, lineBuf);
    u8g2.drawUTF8(4, 38, phaseText());
  } else {
    u8g2.drawUTF8(4, 28, phaseText());
  }

  if (!backOnly) drawRow(2, jumpAction(), jumpSel == 0, false, false);
  drawRow(3, tr(TX_BACK), backOnly || jumpSel == 1, false, false);
  st7920SendFrame();
}

static void drawTest(uint8_t y, uint8_t testIdx, bool sel) {
  uint8_t start = tests[testIdx].start;
  const JumpRecord& r = history[start];
  if (sel) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, y - 10, 128, 24);
    u8g2.setDrawColor(0);
  } else {
    u8g2.setDrawColor(1);
  }
  snprintf(lineBuf, sizeof(lineBuf), "%u- %s", (unsigned)r.order, typeName(r.type));
  u8g2.drawUTF8(4, y, lineBuf);
  if (r.type == TYPE_MULTI) {
    snprintf(lineBuf, sizeof(lineBuf), "%s", tr(TX_DETAILS));
  } else if (r.type == TYPE_DROP) {
    snprintf(lineBuf, sizeof(lineBuf), "%u.%ucm %u.%03us c%u.%03u",
             (unsigned)(r.deciCm / 10), (unsigned)(r.deciCm % 10),
             (unsigned)(r.flightMs / 1000), (unsigned)(r.flightMs % 1000),
             (unsigned)(r.contactMs / 1000), (unsigned)(r.contactMs % 1000));
  } else {
    snprintf(lineBuf, sizeof(lineBuf), "%u.%u cm   %u.%03u s",
             (unsigned)(r.deciCm / 10), (unsigned)(r.deciCm % 10),
             (unsigned)(r.flightMs / 1000), (unsigned)(r.flightMs % 1000));
  }
  u8g2.drawUTF8(4, y + 12, lineBuf);
  u8g2.setDrawColor(1);
}

static void drawHistory() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(tr(TX_HISTORY));
  u8g2.setDrawColor(1);

  if (testCount == 0) {
    u8g2.drawUTF8(4, 32, tr(TX_NO_DATA));
    drawRow(3, tr(TX_BACK), true, false, false);
    st7920SendFrame();
    return;
  }

  if (histSel == testCount) {
    drawTest(26, 0, false);
    drawRow(3, tr(TX_BACK), true, false, false);
  } else {
    drawTest(26, (uint8_t)(testCount - 1 - histSel), true);
    if ((uint8_t)(histSel + 1) < testCount) {
      drawTest(50, (uint8_t)(testCount - 2 - histSel), false);
    } else {
      drawRow(3, tr(TX_BACK), false, false, false);
    }
  }
  st7920SendFrame();
}

static void drawSeriesJump(uint8_t y, uint8_t jumpIdx, bool sel) {
  const JumpRecord& r = history[tests[histDetail].start + jumpIdx];
  if (sel) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, y - 10, 128, 24);
    u8g2.setDrawColor(0);
  } else {
    u8g2.setDrawColor(1);
  }
  snprintf(lineBuf, sizeof(lineBuf), "%u  %u.%u cm",
           (unsigned)(jumpIdx + 1),
           (unsigned)(r.deciCm / 10), (unsigned)(r.deciCm % 10));
  u8g2.drawUTF8(4, y, lineBuf);
  if (r.contactMs > 0) {
    uint16_t q = qHundredths(r.flightMs, r.contactMs);
    snprintf(lineBuf, sizeof(lineBuf), "t%u.%03u c%u.%03u Q%u.%02u",
             (unsigned)(r.flightMs / 1000), (unsigned)(r.flightMs % 1000),
             (unsigned)(r.contactMs / 1000), (unsigned)(r.contactMs % 1000),
             (unsigned)(q / 100), (unsigned)(q % 100));
  } else {
    snprintf(lineBuf, sizeof(lineBuf), "t %u.%03u s",
             (unsigned)(r.flightMs / 1000), (unsigned)(r.flightMs % 1000));
  }
  u8g2.drawUTF8(4, y + 12, lineBuf);
  u8g2.setDrawColor(1);
}

static void drawSeriesMean(uint8_t y, bool sel) {
  uint8_t start = tests[histDetail].start;
  uint8_t n = tests[histDetail].n;
  uint32_t sumH = 0;
  uint32_t sumC = 0;
  uint8_t nC = 0;
  for (uint8_t i = 0; i < n; i++) {
    sumH += history[start + i].deciCm;
    if (history[start + i].contactMs > 0) {
      sumC += history[start + i].contactMs;
      nC++;
    }
  }
  uint32_t meanH = n ? sumH / n : 0;
  uint32_t meanC = nC ? sumC / nC : 0;
  if (sel) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, y - 10, 128, 24);
    u8g2.setDrawColor(0);
  } else {
    u8g2.setDrawColor(1);
  }
  snprintf(lineBuf, sizeof(lineBuf), "%s %lu.%lu cm",
           tr(TX_MEAN), (unsigned long)(meanH / 10), (unsigned long)(meanH % 10));
  u8g2.drawUTF8(4, y, lineBuf);
  snprintf(lineBuf, sizeof(lineBuf), "%s %lu.%03lu s",
           tr(TX_CONTACT), (unsigned long)(meanC / 1000), (unsigned long)(meanC % 1000));
  u8g2.drawUTF8(4, y + 12, lineBuf);
  u8g2.setDrawColor(1);
}

static void drawData() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  if (histDetail >= testCount || tests[histDetail].n == 0) {
    drawBar(tr(TX_DATA));
    u8g2.setDrawColor(1);
    u8g2.drawUTF8(4, 32, tr(TX_NO_DATA));
    drawRow(3, tr(TX_BACK), true, false, false);
    st7920SendFrame();
    return;
  }
  uint8_t n = tests[histDetail].n;
  uint8_t backRow = (uint8_t)(n + 1);
  const JumpRecord& head = history[tests[histDetail].start];
  snprintf(lineBuf, sizeof(lineBuf), "%u- %s", (unsigned)head.order, typeName(head.type));
  drawBar(lineBuf);
  u8g2.setDrawColor(1);
  if (dataSel == backRow) {
    drawSeriesMean(26, false);
    drawRow(3, tr(TX_BACK), true, false, false);
  } else if (dataSel == n) {
    drawSeriesMean(26, true);
    drawRow(3, tr(TX_BACK), false, false, false);
  } else {
    drawSeriesJump(26, dataSel, true);
    if ((uint8_t)(dataSel + 1) < n) drawSeriesJump(50, (uint8_t)(dataSel + 1), false);
    else drawSeriesMean(50, false);
  }
  st7920SendFrame();
}

static uint32_t jumpTimeMs(uint8_t start, uint8_t idx) {
  uint32_t t = 0;
  for (uint8_t i = 0; i <= idx; i++) {
    t += history[start + i].contactMs;
    t += history[start + i].flightMs;
  }
  return t;
}

static bool metricActive(uint8_t index) {
  if (graphMetric == 2) return history[index].flightMs > 0;
  return history[index].contactMs > 0;
}

static uint16_t metricValue(uint8_t index) {
  const JumpRecord& r = history[index];
  if (graphMetric == 0) return qHundredths(r.flightMs, r.contactMs);
  if (graphMetric == 1) return r.contactMs;
  return r.flightMs;
}

static const char* metricName() {
  if (graphMetric == 0) return "Q";
  if (graphMetric == 1) return tr(TX_CONTACT);
  return tr(TX_FLIGHT);
}

// Line chart of one multiple series. X is elapsed time, built by
// adding each jump's contact and flight. A dotted line marks 6 s.
// graphMetric: 0 = Q, 1 = contact, 2 = flight. The encoder cycles it.
static void drawGraph() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.setDrawColor(1);
  if (histDetail >= testCount || tests[histDetail].n == 0) {
    drawBar(tr(TX_GRAPH));
    u8g2.setDrawColor(1);
    u8g2.drawUTF8(4, 36, tr(TX_NO_DATA));
    drawRow(3, tr(TX_BACK), true, false, false);
    st7920SendFrame();
    return;
  }

  uint8_t start = tests[histDetail].start;
  uint8_t n = tests[histDetail].n;
  uint32_t xMax = jumpTimeMs(start, (uint8_t)(n - 1));
  if (xMax < 6000UL) xMax = 6000UL;
  uint16_t vmax = 0;
  for (uint8_t i = 0; i < n; i++) {
    if (!metricActive(start + i)) continue;
    uint16_t v = metricValue(start + i);
    if (v > vmax) vmax = v;
  }
  if (vmax == 0) {
    snprintf(lineBuf, sizeof(lineBuf), "%s", metricName());
  } else if (graphMetric == 0) {
    snprintf(lineBuf, sizeof(lineBuf), "%s %u.%02u",
             metricName(), (unsigned)(vmax / 100), (unsigned)(vmax % 100));
  } else {
    snprintf(lineBuf, sizeof(lineBuf), "%s %u.%03u",
             metricName(), (unsigned)(vmax / 1000), (unsigned)(vmax % 1000));
  }
  drawBar(lineBuf);
  u8g2.setDrawColor(1);
  u8g2.drawHLine(4, 49, 120);

  bool got = false;
  uint8_t px = 0;
  uint8_t py = 0;
  for (uint8_t i = 0; i < n; i++) {
    if (!metricActive(start + i)) continue;
    uint32_t x = 4UL + jumpTimeMs(start, i) * 115UL / xMax;
    if (x > 123UL) x = 123UL;
    uint32_t h = 0;
    if (vmax > 0) h = (uint32_t)metricValue(start + i) * 30UL / vmax;
    if (h > 30UL) h = 30UL;
    uint8_t y = (uint8_t)(49 - h);
    if (got) u8g2.drawLine(px, py, (uint8_t)x, y);
    u8g2.drawBox((uint8_t)(x > 1 ? x - 1 : x), (uint8_t)(y > 1 ? y - 1 : y), 3, 3);
    px = (uint8_t)x;
    py = y;
    got = true;
  }

  uint32_t x6 = 4UL + 6000UL * 115UL / xMax;
  if (x6 > 123UL) x6 = 123UL;
  for (uint8_t y = 18; y <= 49; y = (uint8_t)(y + 2)) u8g2.drawPixel((uint8_t)x6, y);
  if (x6 < 100UL) u8g2.drawUTF8((uint8_t)(x6 + 2), 28, "6s");
  else u8g2.drawUTF8((uint8_t)(x6 - 14), 28, "6s");

  drawRow(3, tr(TX_BACK), true, false, false);
  st7920SendFrame();
}

static void drawMultiMenu() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  if (histDetail >= testCount) {
    drawBar(tr(TX_MULTIPLE));
  } else {
    const JumpRecord& head = history[tests[histDetail].start];
    snprintf(lineBuf, sizeof(lineBuf), "%u- %s", (unsigned)head.order, typeName(head.type));
    drawBar(lineBuf);
  }
  u8g2.setDrawColor(1);
  drawRow(0, tr(TX_DATA), multiSel == 0, false, false);
  drawRow(1, tr(TX_GRAPH), multiSel == 1, false, false);
  drawRow(2, tr(TX_BACK), multiSel == 2, false, false);
  st7920SendFrame();
}

// One SCK pulse. High time stays well under the 60 us power-down limit.
static void hxPulse() {
  digitalWrite(PIN_HX_SCK, HIGH);
  delayMicroseconds(2);
  digitalWrite(PIN_HX_SCK, LOW);
  delayMicroseconds(2);
}

static void hxWake() {
  digitalWrite(PIN_HX_SCK, HIGH);
  delayMicroseconds(80);
  digitalWrite(PIN_HX_SCK, LOW);
}

// 24 data bits, then one extra pulse so the next sample stays on channel A, gain 128.
static bool readCellRaw(int32_t* out) {
  if (digitalRead(PIN_HX_DT) == HIGH) return false;
  uint8_t data[3];
  noInterrupts();
  for (uint8_t b = 0; b < 3; b++) {
    uint8_t value = 0;
    uint8_t mask = 0x80;
    while (mask > 0) {
      digitalWrite(PIN_HX_SCK, HIGH);
      delayMicroseconds(2);
      if (digitalRead(PIN_HX_DT)) value |= mask;
      digitalWrite(PIN_HX_SCK, LOW);
      delayMicroseconds(2);
      mask >>= 1;
    }
    data[b] = value;
  }
  hxPulse();
  interrupts();
  uint32_t value = ((uint32_t)data[0] << 16) | ((uint32_t)data[1] << 8) | data[2];
  if (data[0] & 0x80) value |= 0xFF000000UL;
  cellRaw = (int32_t)value;
  cellSeen = true;
  cellLastMs = millis();
  *out = cellRaw;
  return true;
}

static bool averageCell(int32_t* out, uint8_t need) {
  int32_t sum = 0;
  uint8_t n = 0;
  uint32_t t0 = millis();
  while (n < need && (uint32_t)(millis() - t0) < 1500UL) {
    int32_t raw;
    if (readCellRaw(&raw)) {
      sum += raw;
      n++;
    }
  }
  if (n < 4) return false;
  *out = sum / n;
  return true;
}

// Newtons = |raw - zero| / |counts per kg| × configured g × attachments.
// The scale keeps its sign from calibration, but the magnitude does not:
// a push that drives the count up and a push that drives it down both
// rise as the cell leaves the zero. A guessed calibration mass only
// changes this slope.
static uint16_t forceNewtons(int32_t raw) {
  if (!cellCalibrated || countsPerKg == 0) return 0;
  float delta = (float)(raw - cellOffset);
  float per = (float)countsPerKg;
  if (delta < 0.0f) delta = -delta;
  if (per < 0.0f) per = -per;
  float n = (delta / per) * ((float)gMilli / 1000.0f) * (float)mounts;
  if (n > 30000.0f) n = 30000.0f;
  return (uint16_t)(n + 0.5f);
}

static void formatForce(char* dst, size_t n, const char* label, uint16_t newtons) {
  if (label != 0 && label[0] != 0) {
    snprintf(dst, n, "%s %u N", label, (unsigned)newtons);
  } else {
    snprintf(dst, n, "%u N", (unsigned)newtons);
  }
}

// 1 kgf = 9.80665 N, the weight of 1 kg under standard gravity.
static const float STANDARD_G = 9.80665f;

static void kgfParts(uint16_t newtons, uint16_t* whole, uint8_t* tenth) {
  float kgf = (float)newtons / STANDARD_G;
  if (kgf < 0.0f) kgf = 0.0f;
  uint16_t w = (uint16_t)kgf;
  uint8_t t = (uint8_t)((kgf - (float)w) * 10.0f + 0.5f);
  if (t >= 10) {
    w++;
    t = 0;
  }
  *whole = w;
  *tenth = t;
}

static void formatNewtonKgf(char* dst, size_t n, const char* label, uint16_t newtons) {
  uint16_t whole;
  uint8_t tenth;
  kgfParts(newtons, &whole, &tenth);
  snprintf(dst, n, "%s %uN %u.%ukgf",
           label, (unsigned)newtons, (unsigned)whole, (unsigned)tenth);
}

static void saveCellCal() {
  struct Guardado {
    uint16_t magic;
    uint16_t pad;
    int32_t offset;
    int32_t perKg;
  } g;
  g.magic = CELL_MAGIC;
  g.pad = 0;
  g.offset = cellOffset;
  g.perKg = countsPerKg;
  EEPROM.put(EEPROM_CELL, g);
}

static void saveCalKg() {
  struct Guardado {
    uint16_t magic;
    uint16_t deciKg;
  } g;
  g.magic = CAL_KG_MAGIC;
  g.deciKg = calDeciKg;
  EEPROM.put(EEPROM_CAL_KG, g);
}

static void loadCalKg() {
  struct Guardado {
    uint16_t magic;
    uint16_t deciKg;
  } g;
  EEPROM.get(EEPROM_CAL_KG, g);
  if (g.magic == CAL_KG_MAGIC && g.deciKg >= CAL_DECI_MIN && g.deciKg <= CAL_DECI_MAX) {
    calDeciKg = g.deciKg;
    return;
  }
  struct Viejo {
    uint16_t magic;
    uint8_t kg;
  } viejo;
  EEPROM.get(EEPROM_CAL_KG, viejo);
  if (viejo.magic == CAL_KG_MAGIC_V1 && viejo.kg >= 1 && viejo.kg <= 100) {
    calDeciKg = (uint16_t)viejo.kg * 10;
  }
}

static void saveMounts() {
  struct Guardado {
    uint16_t magic;
    uint8_t count;
  } g;
  g.magic = MOUNTS_MAGIC;
  g.count = mounts;
  EEPROM.put(EEPROM_MOUNTS, g);
}

static void loadMounts() {
  struct Guardado {
    uint16_t magic;
    uint8_t count;
  } g;
  EEPROM.get(EEPROM_MOUNTS, g);
  if (g.magic != MOUNTS_MAGIC || g.count < 1 || g.count > 3) return;
  mounts = g.count;
}

static void cycleMounts() {
  mounts = (uint8_t)(mounts % 3 + 1);
  saveMounts();
  dirty = true;
  Serial.print(F("mounts="));
  Serial.println(mounts);
}

static void formatCalMass(char* dst, size_t n) {
  unsigned whole = (unsigned)(calDeciKg / 10);
  unsigned frac = (unsigned)(calDeciKg % 10) * 100;
  snprintf(dst, n, "%u.%03u kg", whole, frac);
}

static void loadCellCal() {
  struct Guardado {
    uint16_t magic;
    uint16_t pad;
    int32_t offset;
    int32_t perKg;
  } g;
  EEPROM.get(EEPROM_CELL, g);
  if (g.magic != CELL_MAGIC || g.perKg == 0) {
    cellCalibrated = false;
    countsPerKg = 0;
    return;
  }
  cellOffset = g.offset;
  countsPerKg = g.perKg;
  cellCalibrated = true;
}

static void saveForceHistory() {
  struct Guardado {
    uint16_t magic;
    uint16_t order;
    uint8_t count;
    uint8_t pad;
    ForceRecord items[FORCE_HIST_MAX];
  } g;
  g.magic = FORCE_MAGIC;
  g.order = forceOrder;
  g.count = forceCount;
  g.pad = 0;
  memcpy(g.items, forceHist, sizeof(g.items));
  EEPROM.put(EEPROM_FORCE, g);
}

static void loadForceHistory() {
  struct Guardado {
    uint16_t magic;
    uint16_t order;
    uint8_t count;
    uint8_t pad;
    ForceRecord items[FORCE_HIST_MAX];
  } g;
  EEPROM.get(EEPROM_FORCE, g);
  if (g.magic != FORCE_MAGIC || g.count > FORCE_HIST_MAX) {
    forceCount = 0;
    forceOrder = 0;
    return;
  }
  forceCount = g.count;
  forceOrder = g.order;
  memcpy(forceHist, g.items, sizeof(forceHist));
}

static int secSlotAddr(uint8_t slot) {
  return EEPROM_SEC_BASE + (int)slot * SEC_STRIDE;
}

static void saveSecDir() {
  struct Dir {
    uint16_t magic;
    uint16_t seq;
    uint8_t next;
    uint8_t pad;
  } d;
  d.magic = SEC_MAGIC;
  d.seq = sdSeq;
  d.next = secNext;
  d.pad = 0;
  EEPROM.put(EEPROM_SEC_DIR, d);
}

static void loadSecDir() {
  struct Dir {
    uint16_t magic;
    uint16_t seq;
    uint8_t next;
    uint8_t pad;
  } d;
  EEPROM.get(EEPROM_SEC_DIR, d);
  memset(secHead, 0, sizeof(secHead));
  if (d.magic != SEC_MAGIC || d.next >= SEC_SLOTS) {
    sdSeq = 0;
    secNext = 0;
    return;
  }
  sdSeq = d.seq;
  secNext = d.next;
  for (uint8_t i = 0; i < SEC_SLOTS; i++) {
    int a = secSlotAddr(i);
    EEPROM.get(a, secHead[i].order);
    EEPROM.get(a + 2, secHead[i].seconds);
    if (secHead[i].seconds > SEC_MAX) {
      secHead[i].order = 0;
      secHead[i].seconds = 0;
    }
  }
}

static void clearSecondTraces() {
  uint16_t zero = 0;
  uint8_t z = 0;
  for (uint8_t i = 0; i < SEC_SLOTS; i++) {
    secHead[i].order = 0;
    secHead[i].seconds = 0;
    int a = secSlotAddr(i);
    EEPROM.put(a, zero);
    EEPROM.put(a + 2, z);
  }
  secNext = 0;
  saveSecDir();
}

static void saveSecondTrace(uint16_t order, uint8_t seconds) {
  if (order == 0 || seconds == 0) return;
  if (seconds > SEC_MAX) seconds = SEC_MAX;
  uint8_t slot = secNext;
  int a = secSlotAddr(slot);
  uint8_t pad = 0;
  uint16_t hidden = 0;
  Serial.println(F("saving second trace"));
  // Publish the order last, so a power loss mid-write cannot mix two tests.
  EEPROM.put(a, hidden);
  EEPROM.put(a + 2, seconds);
  EEPROM.put(a + 3, pad);
  for (uint8_t i = 0; i < seconds; i++) {
    int r = a + 4 + (int)i * SEC_REC;
    uint8_t n = secSamples[i];
    uint8_t padb = 0;
    EEPROM.put(r, secMeanN[i]);
    EEPROM.put(r + 2, secPeakN[i]);
    EEPROM.put(r + 4, secMeanRaw[i]);
    EEPROM.put(r + 8, secPeakRaw[i]);
    EEPROM.put(r + 12, n);
    EEPROM.put(r + 13, padb);
  }
  EEPROM.put(a, order);
  secHead[slot].order = order;
  secHead[slot].seconds = seconds;
  secNext = (uint8_t)((secNext + 1) % SEC_SLOTS);
  saveSecDir();
}

static int secSlotOf(uint16_t order) {
  if (order == 0) return -1;
  for (uint8_t i = 0; i < SEC_SLOTS; i++) {
    if (secHead[i].order == order && secHead[i].seconds > 0) return (int)i;
  }
  return -1;
}

static uint16_t secPeakAt(uint8_t slot, uint8_t i) {
  uint16_t peak = 0;
  int a = secSlotAddr(slot) + 4 + (int)i * SEC_REC + 2;
  EEPROM.get(a, peak);
  return peak;
}

#if defined(BOARD_RAMPS_MEGA)
static File sdLog;

static bool sdDetect() {
  pinMode(PIN_SD_DETECT, INPUT_PULLUP);
  delayMicroseconds(200);
  return digitalRead(PIN_SD_DETECT) == LOW;
}

static void sdWriteHeader(File& f, uint16_t order) {
  f.println(F("# Forsal force log"));
  f.print(F("# seq="));
  f.println(sdSeq);
  f.print(F("# order="));
  f.println(order);
  f.print(F("# g_milli="));
  f.println(gMilli);
  f.print(F("# mounts="));
  f.println(mounts);
  f.print(F("# offset="));
  f.println(cellOffset);
  f.print(F("# counts_per_kg="));
  f.println(countsPerKg);
  f.print(F("# cal_deci_kg="));
  f.println(calDeciKg);
  f.print(F("# duration_s="));
  f.println(forceSeconds);
  f.println(F("# N = abs(raw-offset)/abs(counts_per_kg) * g_milli/1000 * mounts"));
  f.println(F("# offset is the zero taken at the click that started this test"));
  f.println(F("# raw is the signed HX711 count; fit the platform against raw"));
  f.println(F("# t_ms is milliseconds since the click that started this test"));
  f.println(F("# align both records on one sharp load that appears in each"));
}

static char* sdName(char* dst, size_t n, char kind) {
  snprintf(dst, n, "%c%05u.CSV", kind, (unsigned)sdSeq);
  return dst;
}
#endif

static void sdAnnounce(int8_t state) {
  if (sdAnnounced == state) return;
  sdAnnounced = state;
  if (state == 1) Serial.println(F("sd=ok"));
  else if (state == 2) Serial.println(F("sd=fail"));
  else Serial.println(F("sd=none"));
}

static void sdInit(bool ignoreDetect) {
#if defined(BOARD_RAMPS_MEGA)
  if (sdLogging) return;
  if (!ignoreDetect && !sdDetect()) {
    // A serial 's' mount stays up when the detect pin is unwired.
    if (sdForced) return;
    sdReady = false;
    sdAnnounce(0);
    return;
  }
  if (sdReady && !ignoreDetect) return;
  pinMode(PIN_SD_CS, OUTPUT);
  digitalWrite(PIN_SD_CS, HIGH);
  sdReady = SD.begin(PIN_SD_CS);
  if (sdReady) {
    if (ignoreDetect) sdForced = true;
    sdAnnounce(1);
  } else {
    sdForced = false;
    sdAnnounce(2);
  }
#else
  (void)ignoreDetect;
  sdReady = false;
  sdAnnounce(0);
#endif
}

static void sdAbortLog() {
#if defined(BOARD_RAMPS_MEGA)
  bool drop = sdLogging;
  if (sdLogging) {
    sdLog.close();
    sdLogging = false;
  }
  if (drop && sdSeq != 0) {
    char name[13];
    SD.remove(sdName(name, sizeof(name), 'F'));
  }
#endif
  sdWrote = false;
}

// Erases every file in the root and restarts the log numbers at 1.
// The card keeps its existing FAT; this is the device's format.
static bool formatSd() {
#if defined(BOARD_RAMPS_MEGA)
  if (!sdReady) return false;
  if (sdLogging) sdAbortLog();
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(tr(TX_FORMAT));
  u8g2.setDrawColor(1);
  u8g2.drawUTF8(4, 36, "...");
  st7920SendFrame();
  uint16_t last = sdSeq;
  if (last > 200) last = 200;
  for (uint16_t i = 1; i <= last; i++) {
    char name[13];
    snprintf(name, sizeof(name), "F%05u.CSV", (unsigned)i);
    SD.remove(name);
    snprintf(name, sizeof(name), "S%05u.CSV", (unsigned)i);
    SD.remove(name);
  }
  uint8_t guard = 0;
  while (guard < 200) {
    File root = SD.open("/");
    if (!root) return false;
    File entry = root.openNextFile();
    if (!entry) {
      root.close();
      break;
    }
    char name[20];
    strncpy(name, entry.name(), sizeof(name) - 1);
    name[sizeof(name) - 1] = 0;
    bool dir = entry.isDirectory();
    entry.close();
    root.close();
    if (dir) break;
    char* leaf = name;
    if (leaf[0] == '/') leaf++;
    if (leaf[0] == 0 || !SD.remove(leaf)) break;
    guard++;
  }
  sdSeq = 0;
  saveSecDir();
  return true;
#else
  return false;
#endif
}

static void sdStartLog() {
  sdWrote = false;
#if defined(BOARD_RAMPS_MEGA)
  if (sdLogging) sdAbortLog();
  if (!sdReady) return;
  uint16_t next = (uint16_t)(sdSeq + 1);
  if (next == 0) next = 1;
  sdSeq = next;
  saveSecDir();
  char name[13];
  SD.remove(sdName(name, sizeof(name), 'F'));
  sdLog = SD.open(name, FILE_WRITE);
  if (!sdLog) {
    sdReady = false;
    sdForced = false;
    sdAnnounce(2);
    return;
  }
  uint16_t order = (forceOrder < 65535) ? (uint16_t)(forceOrder + 1) : forceOrder;
  sdWriteHeader(sdLog, order);
  sdLog.println(F("t_ms,raw,N"));
  sdLog.flush();
  sdLogging = true;
  Serial.print(F("sd_file="));
  Serial.println(name);
#else
  (void)0;
#endif
}

static void sdFinishLog(uint16_t order) {
#if defined(BOARD_RAMPS_MEGA)
  if (!sdLogging) {
    sdWrote = false;
    return;
  }
  sdLog.flush();
  sdLog.close();
  sdLogging = false;
  sdWrote = true;
  char name[13];
  SD.remove(sdName(name, sizeof(name), 'S'));
  File sec = SD.open(name, FILE_WRITE);
  if (!sec) {
    Serial.println(F("sd=second file fail"));
    return;
  }
  sdWriteHeader(sec, order);
  sec.println(F("sec,n,mean_raw,raw_at_peak,mean_N,peak_N"));
  for (uint8_t i = 0; i < secUsed; i++) {
    char b[64];
    snprintf(b, sizeof(b), "%u,%u,%ld,%ld,%u,%u",
             (unsigned)i, (unsigned)secSamples[i],
             (long)secMeanRaw[i], (long)secPeakRaw[i],
             (unsigned)secMeanN[i], (unsigned)secPeakN[i]);
    sec.println(b);
  }
  sec.flush();
  sec.close();
  Serial.print(F("sd_second="));
  Serial.println(name);
#else
  (void)order;
  sdWrote = false;
#endif
}

static void resetSecAcc() {
  secAccN = 0;
  secAccSumN = 0;
  secAccPeakN = 0;
  secAccSumRaw = 0;
  secAccPeakRaw = 0;
}

static void clearSecRam() {
  memset(secMeanN, 0, sizeof(secMeanN));
  memset(secPeakN, 0, sizeof(secPeakN));
  memset(secMeanRaw, 0, sizeof(secMeanRaw));
  memset(secPeakRaw, 0, sizeof(secPeakRaw));
  memset(secSamples, 0, sizeof(secSamples));
  secUsed = 0;
  secAccOpen = false;
  secAcc = 0;
  resetSecAcc();
}

static void commitSecond(uint8_t sec) {
  if (sec >= SEC_MAX) {
    resetSecAcc();
    return;
  }
  if (secAccN == 0) return;
  secSamples[sec] = (secAccN > 255) ? 255 : (uint8_t)secAccN;
  secMeanN[sec] = (uint16_t)(secAccSumN / secAccN);
  secPeakN[sec] = secAccPeakN;
  secMeanRaw[sec] = secAccSumRaw / (int32_t)secAccN;
  secPeakRaw[sec] = secAccPeakRaw;
  if ((uint8_t)(sec + 1) > secUsed) secUsed = (uint8_t)(sec + 1);
#if defined(BOARD_RAMPS_MEGA)
  if (sdLogging) sdLog.flush();
#endif
  resetSecAcc();
}

static void noteSecond(uint16_t n, int32_t raw, uint32_t elapsed) {
  uint32_t sec32 = elapsed / 1000UL;
  if (forceSeconds > 0 && sec32 >= forceSeconds) sec32 = (uint32_t)forceSeconds - 1;
  if (sec32 >= SEC_MAX) sec32 = SEC_MAX - 1;
  uint8_t sec = (uint8_t)sec32;
  if (!secAccOpen) {
    secAccOpen = true;
    secAcc = sec;
  } else if (sec != secAcc) {
    commitSecond(secAcc);
    secAcc = sec;
  }
  secAccSumN += n;
  if (secAccN < 65535) secAccN++;
  if (n >= secAccPeakN) {
    secAccPeakN = n;
    secAccPeakRaw = raw;
  }
  secAccSumRaw += raw;
#if defined(BOARD_RAMPS_MEGA)
  if (sdLogging) {
    char b[40];
    snprintf(b, sizeof(b), "%lu,%ld,%u",
             (unsigned long)elapsed, (long)raw, (unsigned)n);
    if (sdLog.println(b) == 0) {
      sdLog.close();
      sdLogging = false;
      sdReady = false;
      sdForced = false;
      sdAnnounce(2);
    }
  }
#endif
}

static void clearForceHistory() {
  memset(forceHist, 0, sizeof(forceHist));
  forceCount = 0;
  forceOrder = 0;
  forceWaveValid = false;
  forceWaveUsed = 0;
  saveForceHistory();
  clearSecondTraces();
}

static void saveForceTest() {
  if (forceCount >= FORCE_HIST_MAX) {
    memmove(&forceHist[0], &forceHist[1], (FORCE_HIST_MAX - 1) * sizeof(ForceRecord));
    forceCount = FORCE_HIST_MAX - 1;
  }
  if (forceOrder < 65535) forceOrder++;
  ForceRecord& r = forceHist[forceCount];
  r.order = forceOrder;
  r.seconds = forceSeconds;
  r.pad = 0;
  r.peakN = forcePeak;
  r.meanN = forceSamples ? (uint16_t)(forceSum / forceSamples) : 0;
  forceCount++;
  forceWaveOrder = forceOrder;
  saveForceHistory();
  saveSecondTrace(forceOrder, secUsed);
  Serial.print(F("peak_N="));
  Serial.print(r.peakN);
  Serial.print(F(" mean_N="));
  Serial.println(r.meanN);
}

static void noteForce(uint16_t n, int32_t raw) {
  if (n > forcePeak) forcePeak = n;
  forceSum += n;
  if (forceSamples < 65535) forceSamples++;
  uint32_t elapsed = millis() - forceStartMs;
  noteSecond(n, raw, elapsed);
  uint32_t span = (uint32_t)forceSeconds * 1000UL;
  if (span == 0) return;
  if (elapsed > span) elapsed = span;
  uint32_t idx = elapsed * FORCE_BINS / span;
  if (idx >= FORCE_BINS) idx = FORCE_BINS - 1;
  forceHit[idx] = 1;
  if (n > forceWave[idx]) forceWave[idx] = n;
}

// A bin with no sample is a missed reading, not a measured zero.
// Hold the last real value across those gaps, and fill the start
// with the first sample so the trace does not fall to the axis.
static void closeForceWave() {
  int16_t last = -1;
  for (uint8_t i = 0; i < forceWaveUsed; i++) {
    if (forceHit[i]) last = (int16_t)forceWave[i];
    else if (last >= 0) forceWave[i] = (uint16_t)last;
  }
  uint8_t first = 0;
  while (first < forceWaveUsed && !forceHit[first]) first++;
  if (first > 0 && first < forceWaveUsed) {
    for (uint8_t i = 0; i < first; i++) forceWave[i] = forceWave[first];
  }
}

static void pollCell() {
  int32_t raw;
  if (readCellRaw(&raw)) {
    cellN = forceNewtons(raw);
    if (screen == SCREEN_CELL_TEST && cellPhase == CELL_RUN) {
      noteForce(cellN, raw);
      int32_t mag = (raw >= 0) ? raw : -raw;
      if (mag > rawPeak) rawPeak = mag;
    }
  }
  bool watch = (screen == SCREEN_CELL_CAL) ||
               (screen == SCREEN_CELL_TEST && cellPhase != CELL_RESULT);
  if (watch && (uint32_t)(millis() - cellUiMs) >= 200) {
    cellUiMs = millis();
    if (screen == SCREEN_CELL_TEST && cellPhase == CELL_RUN) {
      dirty = true;
    } else {
      bool fresh = cellSeen && (uint32_t)(millis() - cellLastMs) < 1000UL;
      if (fresh) {
        Serial.print(F("hx="));
        Serial.print(cellRaw);
        Serial.print(F(" N="));
        Serial.println(cellN);
      } else {
        Serial.println(F("hx waiting"));
      }
    }
  }
}

static void openForce() {
  sdInit(false);
  cellPhase = CELL_READY;
  cellSel = 0;
  editingForceTime = false;
  screen = SCREEN_CELL_TEST;
  dirty = true;
}

static void openForceHistory() {
  forceSel = 0;
  screen = SCREEN_CELL_HIST;
  dirty = true;
}

static void finishForce();

static void leaveCell() {
  if (screen == SCREEN_CELL_TEST && cellPhase == CELL_RUN) finishForce();
  cellPhase = CELL_READY;
  editingForceTime = false;
  screen = SCREEN_MENU;
  dirty = true;
}

// Zero is the unloaded cell, not the electrical zero of the HX711.
// A stored offset of 0 leaves a negative rest count far from the zero,
// so a push that moves toward 0 used to show fewer newtons.
static bool tareCell(bool store) {
  int32_t raw;
  if (!averageCell(&raw, 8)) return false;
  cellOffset = raw;
  cellN = 0;
  if (store && cellCalibrated && countsPerKg != 0) saveCellCal();
  Serial.print(F("tare="));
  Serial.println(cellOffset);
  return true;
}

static void startForce() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(tr(TX_FORCE));
  u8g2.setDrawColor(1);
  u8g2.drawUTF8(4, 36, "...");
  st7920SendFrame();
  if (!tareCell(false)) Serial.println(F("cell no sample"));
  forcePeak = 0;
  forceSum = 0;
  forceSamples = 0;
  forceSaved = false;
  forceWaveValid = false;
  forceWaveUsed = 0;
  rawPeak = 0;
  memset(forceWave, 0, sizeof(forceWave));
  memset(forceHit, 0, sizeof(forceHit));
  clearSecRam();
  forceStartMs = millis();
  forceUntil = forceStartMs + (uint32_t)forceSeconds * 1000UL;
  sdStartLog();
  cellPhase = CELL_RUN;
  cellSel = 0;
  cellUiMs = 0;
  dirty = true;
}

static void finishForce() {
  if (cellPhase != CELL_RUN) return;
  if (secAccOpen) {
    commitSecond(secAcc);
    secAccOpen = false;
  }
  bool endedByTime = (int32_t)(millis() - forceUntil) >= 0;
  uint32_t span = (uint32_t)forceSeconds * 1000UL;
  uint32_t elapsed = millis() - forceStartMs;
  if (elapsed > span) elapsed = span;
  uint32_t used = (span == 0) ? 1 : (elapsed * FORCE_BINS / span);
  if (used < 1) used = 1;
  if (used > FORCE_BINS) used = FORCE_BINS;
  forceWaveUsed = (uint8_t)used;
  closeForceWave();
  cellPhase = CELL_RESULT;
  cellSel = 0;
  editingForceTime = false;
  dirty = true;
  if (endedByTime) beep(1200, 40);
  if (!forceSaved && forceSamples > 0) {
    saveForceTest();
    forceSaved = true;
    forceWaveValid = true;
    sdFinishLog(forceOrder);
  } else {
    forceWaveValid = false;
    sdAbortLog();
  }
}

static void openCal() {
  calPhase = CAL_TARE;
  calSel = 0;
  editingCalKg = false;
  calMiss = false;
  screen = SCREEN_CELL_CAL;
  dirty = true;
}

static void paintCalWait() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(tr(TX_CALIBRATE));
  u8g2.setDrawColor(1);
  u8g2.drawUTF8(4, 36, "...");
  st7920SendFrame();
}

static void leaveCal() {
  editingCalKg = false;
  screen = SCREEN_MENU;
  dirty = true;
}

static void onCellClick() {
  if (cellPhase == CELL_RUN) {
    finishForce();
    return;
  }
  if (cellPhase == CELL_RESULT) {
    if (cellSel == 0) {
      cellPhase = CELL_READY;
      cellSel = 0;
      dirty = true;
    } else {
      leaveCell();
    }
    return;
  }
  if (editingForceTime) {
    editingForceTime = false;
    dirty = true;
    return;
  }
  if (cellSel == 0) {
    editingForceTime = true;
    blinkOn = true;
    lastBlinkMs = millis();
    dirty = true;
    return;
  }
  if (cellSel == 1) {
    startForce();
    return;
  }
  leaveCell();
}

static void captureCal() {
  int32_t raw;
  paintCalWait();
  if (!averageCell(&raw, 8)) {
    calMiss = true;
    Serial.println(F("cell no sample"));
    dirty = true;
    return;
  }
  calMiss = false;
  int32_t delta = raw - cellOffset;
  float massKg = (float)calDeciKg / 10.0f;
  if (massKg <= 0.0f || delta == 0) {
    calMiss = true;
    dirty = true;
    Serial.println(F("cal rejected"));
    return;
  }
  float per = (float)delta / massKg;
  if (per >= 0.0f) per += 0.5f;
  else per -= 0.5f;
  countsPerKg = (int32_t)per;
  if (countsPerKg == 0) {
    Serial.println(F("cal rejected"));
    return;
  }
  cellCalibrated = true;
  saveCellCal();
  cellN = forceNewtons(raw);
  Serial.print(F("counts_per_kg="));
  Serial.println(countsPerKg);
  leaveCal();
}

static void onCalClick() {
  if (calPhase == CAL_MASS && editingCalKg) {
    editingCalKg = false;
    dirty = true;
    return;
  }
  if (calPhase == CAL_TARE) {
    if (calSel == 1) {
      leaveCal();
      return;
    }
    paintCalWait();
    if (!tareCell(true)) {
      calMiss = true;
      Serial.println(F("cell no sample"));
      dirty = true;
      return;
    }
    calMiss = false;
    calPhase = CAL_MASS;
    calSel = 0;
    dirty = true;
    return;
  }
  if (calPhase == CAL_MASS) {
    if (calSel == 2) {
      leaveCal();
      return;
    }
    if (calSel == 0) {
      editingCalKg = true;
      blinkOn = true;
      lastBlinkMs = millis();
      dirty = true;
      return;
    }
    saveCalKg();
    calMiss = false;
    calPhase = CAL_CAPTURE;
    calSel = 0;
    dirty = true;
    return;
  }
  if (calSel == 1) leaveCal();
  else captureCal();
}

static uint8_t cellOptionCount() {
  if (cellPhase == CELL_READY) return 3;
  if (cellPhase == CELL_RESULT) return 2;
  return 1;
}

static uint8_t calOptionCount() {
  if (calPhase == CAL_MASS) return 3;
  return 2;
}

static void nudge(uint8_t* target, uint8_t n, int8_t step) {
  if (n < 2 || step == 0) return;
  int16_t s = (int16_t)(*target) + step;
  if (s < 0) s = 0;
  if (s >= (int16_t)n) s = (int16_t)(n - 1);
  if ((uint8_t)s != *target) {
    tic();
    *target = (uint8_t)s;
    dirty = true;
  }
}

// History lists put Back after the last record. The ends meet, so one
// step past the first record lands on Back, and one step past Back
// lands on the first record.
static void wrapSel(uint8_t* target, uint8_t last, int8_t step) {
  if (step == 0) return;
  int16_t n = (int16_t)last + 1;
  if (n < 2) return;
  int16_t s = (int16_t)(*target) + step;
  s %= n;
  if (s < 0) s += n;
  if ((uint8_t)s != *target) {
    tic();
    *target = (uint8_t)s;
    dirty = true;
  }
}

static bool cellScreen() {
  return screen == SCREEN_CELL_TEST || screen == SCREEN_CELL_HIST ||
         screen == SCREEN_CELL_CAL || screen == SCREEN_FORCE_MENU ||
         screen == SCREEN_FORCE_DATA || screen == SCREEN_FORCE_GRAPH;
}

static void applyCellInput() {
  int8_t step = encPending;
  encPending = 0;
  bool longPress = pendingLong;
  bool shortPress = pendingShort && !longPress;
  consumeClicks();

  if (screen == SCREEN_CELL_TEST) {
    if (step != 0 && cellPhase == CELL_READY && editingForceTime) {
      int16_t t = (int16_t)forceSeconds + step;
      if (t < 5) t = 5;
      if (t > 60) t = 60;
      if ((uint8_t)t != forceSeconds) {
        tic();
        forceSeconds = (uint8_t)t;
        dirty = true;
      }
    } else if (step != 0 && cellPhase != CELL_RUN) {
      nudge(&cellSel, cellOptionCount(), step);
    }
    if (longPress) {
      tocLargo();
      leaveCell();
    } else if (shortPress) {
      toc();
      onCellClick();
    }
    return;
  }

  if (screen == SCREEN_CELL_CAL) {
    if (step != 0 && calPhase == CAL_MASS && editingCalKg) {
      int16_t k = (int16_t)calDeciKg + step;
      if (k < (int16_t)CAL_DECI_MIN) k = (int16_t)CAL_DECI_MIN;
      if (k > (int16_t)CAL_DECI_MAX) k = (int16_t)CAL_DECI_MAX;
      if ((uint16_t)k != calDeciKg) {
        tic();
        calDeciKg = (uint16_t)k;
        saveCalKg();
        dirty = true;
      }
    } else if (step != 0) {
      nudge(&calSel, calOptionCount(), step);
    }
    if (longPress) {
      tocLargo();
      leaveCal();
    } else if (shortPress) {
      toc();
      onCalClick();
    }
    return;
  }

  if (screen == SCREEN_CELL_HIST) {
    if (step != 0 && forceCount > 0) wrapSel(&forceSel, forceCount, step);
    if (longPress || (shortPress && (forceCount == 0 || forceSel == forceCount))) {
      if (longPress) tocLargo();
      else toc();
      screen = SCREEN_MENU;
      dirty = true;
    } else if (shortPress) {
      toc();
      forceDetail = (uint8_t)(forceCount - 1 - forceSel);
      forceMenuSel = 0;
      screen = SCREEN_FORCE_MENU;
      dirty = true;
    }
    return;
  }

  if (screen == SCREEN_FORCE_MENU) {
    if (step != 0) nudge(&forceMenuSel, 3, step);
    if (longPress || (shortPress && forceMenuSel == 2)) {
      if (longPress) tocLargo();
      else toc();
      screen = SCREEN_CELL_HIST;
      dirty = true;
    } else if (shortPress && forceMenuSel == 0) {
      toc();
      screen = SCREEN_FORCE_DATA;
      dirty = true;
    } else if (shortPress && forceMenuSel == 1) {
      toc();
      screen = SCREEN_FORCE_GRAPH;
      dirty = true;
    }
    return;
  }

  if (longPress || shortPress) {
    if (longPress) tocLargo();
    else toc();
    screen = SCREEN_FORCE_MENU;
    dirty = true;
  }
}

static bool cellFresh() {
  return cellSeen && (uint32_t)(millis() - cellLastMs) < 1000UL;
}

static void formatLive(char* dst, size_t n) {
  if (!cellFresh()) {
    snprintf(dst, n, "%s", tr(TX_NO_DATA));
    return;
  }
  formatForce(dst, n, 0, cellN);
}

static uint16_t forceSecondsLeft() {
  int32_t d = (int32_t)(forceUntil - millis());
  if (d <= 0) return 0;
  return (uint16_t)(((uint32_t)d + 999UL) / 1000UL);
}

static void drawForceBar(const char* titulo) {
  drawBar(titulo);
  const char* mark = 0;
  if (cellPhase == CELL_RESULT) mark = sdWrote ? "SD" : "SD?";
  else mark = sdReady ? "SD" : "SD?";
  u8g2.setDrawColor(0);
  u8g2.drawUTF8(mark[2] == 0 ? 110 : 100, 12, mark);
  u8g2.setDrawColor(1);
}

static void drawCellTest() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  if (cellPhase == CELL_RUN) {
    snprintf(lineBuf, sizeof(lineBuf), "%u s", (unsigned)forceSecondsLeft());
    drawForceBar(lineBuf);
    u8g2.setDrawColor(1);
    formatLive(lineBuf, sizeof(lineBuf));
    u8g2.drawUTF8(4, 28, lineBuf);
    formatForce(lineBuf, sizeof(lineBuf), tr(TX_PEAK), forcePeak);
    u8g2.drawUTF8(4, 40, lineBuf);
    drawRow(3, tr(TX_CLICK_STOP), true, false, false);
  } else if (cellPhase == CELL_RESULT) {
    uint16_t mean = forceSamples ? (uint16_t)(forceSum / forceSamples) : 0;
    snprintf(lineBuf, sizeof(lineBuf), "%s %us", tr(TX_FORCE), (unsigned)forceSeconds);
    drawForceBar(lineBuf);
    u8g2.setDrawColor(1);
    formatForce(lineBuf, sizeof(lineBuf), tr(TX_PEAK), forcePeak);
    drawRow(0, lineBuf, false, false, false);
    formatForce(lineBuf, sizeof(lineBuf), tr(TX_MEAN), mean);
    drawRow(1, lineBuf, false, false, false);
    drawRow(2, tr(TX_CLICK_AGAIN), cellSel == 0, false, false);
    drawRow(3, tr(TX_BACK), cellSel == 1, false, false);
  } else {
    drawForceBar(tr(TX_FORCE));
    u8g2.setDrawColor(1);
    snprintf(lineBuf, sizeof(lineBuf), "%s %u s", tr(TX_TIME), (unsigned)forceSeconds);
    drawRow(0, lineBuf, cellSel == 0, editingForceTime && !blinkOn, false);
    drawRow(1, tr(TX_CLICK_START), cellSel == 1, false, false);
    drawRow(2, tr(TX_BACK), cellSel == 2, false, false);
  }
  st7920SendFrame();
}

static void drawCellCal() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(tr(TX_CALIBRATE));
  u8g2.setDrawColor(1);
  if (calPhase == CAL_TARE) {
    drawRow(0, tr(calMiss ? TX_NO_DATA : TX_EMPTY), false, false, false);
    drawRow(1, tr(TX_CONFIRM), calSel == 0, false, false);
    drawRow(2, tr(TX_BACK), calSel == 1, false, false);
  } else if (calPhase == CAL_MASS) {
    formatCalMass(lineBuf, sizeof(lineBuf));
    drawRow(0, lineBuf, calSel == 0, editingCalKg && !blinkOn, false);
    drawRow(1, tr(TX_CONFIRM), calSel == 1, false, false);
    drawRow(2, tr(TX_BACK), calSel == 2, false, false);
  } else {
    drawRow(0, tr(calMiss ? TX_NO_DATA : TX_PLACE), false, false, false);
    formatCalMass(lineBuf, sizeof(lineBuf));
    drawRow(1, lineBuf, false, false, false);
    drawRow(2, tr(TX_CONFIRM), calSel == 0, false, false);
    drawRow(3, tr(TX_BACK), calSel == 1, false, false);
  }
  st7920SendFrame();
}

static void drawForceItem(uint8_t y, uint8_t index, bool sel) {
  const ForceRecord& r = forceHist[index];
  if (sel) {
    u8g2.setDrawColor(1);
    u8g2.drawBox(0, y - 10, 128, 24);
    u8g2.setDrawColor(0);
  } else {
    u8g2.setDrawColor(1);
  }
  snprintf(lineBuf, sizeof(lineBuf), "%u- %s", (unsigned)r.order, tr(TX_FORCE));
  u8g2.drawUTF8(4, y, lineBuf);
  uint16_t peakWhole;
  uint16_t meanWhole;
  uint8_t peakTenth;
  uint8_t meanTenth;
  kgfParts(r.peakN, &peakWhole, &peakTenth);
  kgfParts(r.meanN, &meanWhole, &meanTenth);
  snprintf(lineBuf, sizeof(lineBuf), "P %u.%u M %u.%u kgf",
           (unsigned)peakWhole, (unsigned)peakTenth,
           (unsigned)meanWhole, (unsigned)meanTenth);
  u8g2.drawUTF8(4, y + 12, lineBuf);
  u8g2.setDrawColor(1);
}

static void drawForceHistory() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  drawBar(tr(TX_HISTORY));
  u8g2.setDrawColor(1);
  if (forceCount == 0) {
    u8g2.drawUTF8(4, 32, tr(TX_NO_DATA));
    drawRow(3, tr(TX_BACK), true, false, false);
    st7920SendFrame();
    return;
  }
  if (forceSel == forceCount) {
    drawForceItem(26, 0, false);
    drawRow(3, tr(TX_BACK), true, false, false);
  } else {
    drawForceItem(26, (uint8_t)(forceCount - 1 - forceSel), true);
    if ((uint8_t)(forceSel + 1) < forceCount) {
      drawForceItem(50, (uint8_t)(forceCount - 2 - forceSel), false);
    } else {
      drawRow(3, tr(TX_BACK), false, false, false);
    }
  }
  st7920SendFrame();
}

static void drawForceMenu() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  if (forceDetail < forceCount) {
    snprintf(lineBuf, sizeof(lineBuf), "%u- %s",
             (unsigned)forceHist[forceDetail].order, tr(TX_FORCE));
    drawBar(lineBuf);
  } else {
    drawBar(tr(TX_FORCE));
  }
  u8g2.setDrawColor(1);
  drawRow(0, tr(TX_DATA), forceMenuSel == 0, false, false);
  drawRow(1, tr(TX_GRAPH), forceMenuSel == 1, false, false);
  drawRow(2, tr(TX_BACK), forceMenuSel == 2, false, false);
  st7920SendFrame();
}

static void drawForceData() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  if (forceDetail >= forceCount) {
    drawBar(tr(TX_DATA));
    u8g2.setDrawColor(1);
    u8g2.drawUTF8(4, 32, tr(TX_NO_DATA));
  } else {
    const ForceRecord& r = forceHist[forceDetail];
    snprintf(lineBuf, sizeof(lineBuf), "%u- %s", (unsigned)r.order, tr(TX_FORCE));
    drawBar(lineBuf);
    u8g2.setDrawColor(1);
    formatNewtonKgf(lineBuf, sizeof(lineBuf), tr(TX_PEAK), r.peakN);
    drawRow(0, lineBuf, false, false, false);
    formatNewtonKgf(lineBuf, sizeof(lineBuf), tr(TX_MEAN), r.meanN);
    drawRow(1, lineBuf, false, false, false);
    snprintf(lineBuf, sizeof(lineBuf), "%s %u s", tr(TX_TIME), (unsigned)r.seconds);
    drawRow(2, lineBuf, false, false, false);
  }
  drawRow(3, tr(TX_BACK), true, false, false);
  st7920SendFrame();
}

// Coarse graph of a stored per-second trace. One point is that second's peak.
static void drawSecondGraph(uint8_t slot) {
  uint8_t n = secHead[slot].seconds;
  uint16_t vmax = 0;
  for (uint8_t i = 0; i < n; i++) {
    uint16_t v = secPeakAt(slot, i);
    if (v > vmax) vmax = v;
  }
  formatForce(lineBuf, sizeof(lineBuf), tr(TX_PEAK), vmax);
  drawBar(lineBuf);
  u8g2.setDrawColor(1);
  u8g2.drawHLine(4, 49, 120);
  uint8_t denom = (n > 1) ? (uint8_t)(n - 1) : 1;
  bool got = false;
  uint8_t px = 0;
  uint8_t py = 0;
  for (uint8_t i = 0; i < n; i++) {
    uint32_t x = 4UL + (uint32_t)i * 115UL / denom;
    if (x > 123UL) x = 123UL;
    uint16_t v = secPeakAt(slot, i);
    uint32_t h = 0;
    if (vmax > 0) h = (uint32_t)v * 30UL / vmax;
    if (h > 30UL) h = 30UL;
    uint8_t y = (uint8_t)(49 - h);
    if (got) u8g2.drawLine(px, py, (uint8_t)x, y);
    px = (uint8_t)x;
    py = y;
    got = true;
  }
  drawRow(3, tr(TX_BACK), true, false, false);
  st7920SendFrame();
}

// Line chart of a finished force test. The last test uses the fine RAM
// trace. An older test uses its stored per-second peak when one remains.
static void drawForceGraph() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  bool mine = forceDetail < forceCount && forceWaveValid &&
              forceHist[forceDetail].order == forceWaveOrder && forceWaveUsed > 0;
  int slot = -1;
  if (!mine && forceDetail < forceCount) slot = secSlotOf(forceHist[forceDetail].order);
  if (!mine && slot < 0) {
    drawBar(tr(TX_GRAPH));
    u8g2.setDrawColor(1);
    u8g2.drawUTF8(4, 36, tr(TX_NO_DATA));
    drawRow(3, tr(TX_BACK), true, false, false);
    st7920SendFrame();
    return;
  }
  if (!mine) {
    drawSecondGraph((uint8_t)slot);
    return;
  }
  uint16_t vmax = 0;
  for (uint8_t i = 0; i < forceWaveUsed; i++) {
    if (forceWave[i] > vmax) vmax = forceWave[i];
  }
  formatForce(lineBuf, sizeof(lineBuf), tr(TX_PEAK), vmax);
  drawBar(lineBuf);
  u8g2.setDrawColor(1);
  u8g2.drawHLine(4, 49, 120);
  uint8_t denom = (forceWaveUsed > 1) ? (uint8_t)(forceWaveUsed - 1) : 1;
  bool got = false;
  uint8_t px = 0;
  uint8_t py = 0;
  for (uint8_t i = 0; i < forceWaveUsed; i++) {
    uint32_t x = 4UL + (uint32_t)i * 115UL / denom;
    if (x > 123UL) x = 123UL;
    uint32_t h = 0;
    if (vmax > 0) h = (uint32_t)forceWave[i] * 30UL / vmax;
    if (h > 30UL) h = 30UL;
    uint8_t y = (uint8_t)(49 - h);
    if (got) u8g2.drawLine(px, py, (uint8_t)x, y);
    px = (uint8_t)x;
    py = y;
    got = true;
  }
  drawRow(3, tr(TX_BACK), true, false, false);
  st7920SendFrame();
}

static void render() {
  if (screen == SCREEN_SPLASH) drawSplash();
  else if (screen == SCREEN_CELL_TEST) drawCellTest();
  else if (screen == SCREEN_CELL_CAL) drawCellCal();
  else if (screen == SCREEN_CELL_HIST) drawForceHistory();
  else if (screen == SCREEN_FORCE_MENU) drawForceMenu();
  else if (screen == SCREEN_FORCE_DATA) drawForceData();
  else if (screen == SCREEN_FORCE_GRAPH) drawForceGraph();
  else if (screen == SCREEN_MAT_HIST) drawHistory();
  else if (screen == SCREEN_HIST_DATA) drawData();
  else if (screen == SCREEN_GRAPH) drawGraph();
  else if (screen == SCREEN_MULTI_MENU) drawMultiMenu();
  else if (screen == SCREEN_CLEAR) drawClear();
  else if (screen == SCREEN_FORMAT) drawFormat();
  else if (screen == SCREEN_JUMP) drawJump();
  else drawMenu();
}

void setup() {
  pinMode(PIN_EN_A, INPUT_PULLUP);
  pinMode(PIN_EN_B, INPUT_PULLUP);
  pinMode(PIN_CLICK, INPUT_PULLUP);
  pinMode(PIN_BEEPER, OUTPUT);
  digitalWrite(PIN_BEEPER, LOW);
  pinMode(PIN_CONTACT, INPUT_PULLUP);
  contactLevel = (uint8_t)digitalRead(PIN_CONTACT);
  pinMode(PIN_HX_DT, INPUT_PULLUP);
  pinMode(PIN_HX_SCK, OUTPUT);
  digitalWrite(PIN_HX_SCK, LOW);
  hxWake();
  {
    int irq = digitalPinToInterrupt(PIN_CONTACT);
    if (irq != NOT_AN_INTERRUPT) {
      attachInterrupt(irq, isrContact, CHANGE);
      contactIrq = true;
    }
  }

  encState = 0;
  if (digitalRead(PIN_EN_A)) encState |= 0x02;
  if (digitalRead(PIN_EN_B)) encState |= 0x01;

  Serial.begin(115200);
  delay(200);
  loadHistory();
  loadSpeaker();
  loadCellCal();
  loadCalKg();
  loadMounts();
  loadForceHistory();
  loadSecDir();
  Serial.println(F("Forsal 1.0"));
  Serial.println(F("Turn: cursor or value. Click: enter."));
  Serial.println(F("Long click: back or cancel."));
  Serial.println(F("Serial: 'b' beep, 'i' encoder, 's' SD."));
  sdInit(false);

  // At 4.2 V the startup beep can reset the ST7920.
  // The panel is initialised afterwards, as Marlin does.
  startupTune();
  st7920Begin();
  splashUntil = millis() + 4000;
  drawSplash();
  dirty = false;
}

void loop() {
  serviceBeep();
  readEncoder();
  readClick();
  readSerial();
  readContact();
  pollCell();
  applyInput();

  if (screen == SCREEN_SPLASH && (int32_t)(millis() - splashUntil) >= 0) {
    screen = SCREEN_MENU;
    dirty = true;
  }
  if (screen == SCREEN_JUMP && jumpType == TYPE_MULTI &&
      jumpPhase != PHASE_READY && jumpPhase != PHASE_RESULT) {
    // Redraw once per remaining second, then close the series at zero.
    static uint16_t lastSecond = 0xFFFF;
    if ((int32_t)(millis() - multiUntil) >= 0) {
      jumpPhase = (jumpCount > 0) ? PHASE_RESULT : PHASE_READY;
      jumpSel = 0;
      lastSecond = 0xFFFF;
      dirty = true;
    } else {
      uint16_t seg = secondsLeft();
      if (seg != lastSecond) {
        lastSecond = seg;
        dirty = true;
      }
    }
  }
  if (screen == SCREEN_CELL_TEST && cellPhase == CELL_RUN &&
      (int32_t)(millis() - forceUntil) >= 0) {
    finishForce();
  }
  if ((editing || editingTime || editingForceTime || editingCalKg) && (uint32_t)(millis() - lastBlinkMs) >= 350) {
    lastBlinkMs = millis();
    blinkOn = !blinkOn;
    dirty = true;
  }
  if (dirty) {
    render();
    dirty = false;
  }
}
