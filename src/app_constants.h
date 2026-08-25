#pragma once

#include <Arduino.h>

struct PlasticOption {
  const char *name;
  const char *code;
};

struct TypeReadAlias {
  const char *code;
  const char *brand;
  const char *materialType;
  const char *name;
};

struct ColorOption {
  const char *name;
  const char *hex;
  uint16_t rgb565;
};

struct WeightOption {
  const char *name;
  const char *code;
  uint16_t grams;
};

enum ActiveField {
  FIELD_TYPE = 0,
  FIELD_COLOR = 1
};

enum MessageTone {
  TONE_OK,
  TONE_ERROR,
  TONE_BOOT,
  TONE_DETECT
};

// ---- Распиновка ESP32-C3 SuperMini ----
// Дисплей и RC522 висят на одной шине SPI (SCK/MOSI общие), разделяются пинами CS.
// На C3 SPI разведён через GPIO-матрицу, поэтому пины выбраны из свободных.

#define RFID_SS_PIN 10
#define RFID_RST_PIN 3
#define RFID_SCK_PIN 6
#define RFID_MISO_PIN 2
#define RFID_MOSI_PIN 7
#define BUZZER_PIN 20
#define BTN_PIN 0

#define TFT_CS_PIN 5
#define TFT_DC_PIN 4
// RST дисплея заведён на 3V3, а не на GPIO: GC9A01 сбрасывается своей схемой
// power-on-reset при подаче питания (см. Arduino_GC9A01(..., GFX_NOT_DEFINED, ...)
// в app_state.cpp), отдельный аппаратный сброс не нужен. Пин GPIO1 освобождён
// под АЦП — см. BATTERY_ADC_PIN.
// Дисплею MISO не нужен, тактирование и данные общие с RC522
#define TFT_SCK_PIN RFID_SCK_PIN
#define TFT_MOSI_PIN RFID_MOSI_PIN

// ---- Батарея ----
// Делитель 100к+100к с B+ аккумулятора на GND, средняя точка на GPIO1
// (освободился после отказа от аппаратного RST дисплея).
#define BATTERY_ADC_PIN 1
#define BATTERY_DIVIDER_RATIO 2.0f
#define BATTERY_READ_INTERVAL_MS 5000
#define UI_BATTERY_Y 26

// ---- Автосон ----
// Нет активности (кнопка, метка рядом) — уходим в light sleep, будим кнопкой.
#define IDLE_SLEEP_MS 60000UL

// По умолчанию библиотека гонит GC9A01 на 40 МГц. Это рассчитано на пайку по PCB;
// у нас шина общая с RC522 и разведена dupont-проводами, поэтому берём с запасом.
// Если картинка не сыпется — можно поднять до 40000000.
#define TFT_SPI_FREQ 27000000

#define BTN_DEBOUNCE_MS 50
#define SHORT_PRESS_MIN_MS 40
#define LONG_PRESS_MS 650
#define TAG_POLL_MS 40
#define TAG_PRESENCE_CHECK_MS 500
#define REPEAT_UID_COOLDOWN_MS 1200
#define RFID_REINIT_MS 3000
#define TAG_NEARBY_TIMEOUT_MS 8000
#define TAG_AUTO_WRITE_DELAY_MS 1000
#define TAG_AUTO_WRITE_DURATION_MS 3000

#define COLOR_BLACK 0x0000
#define COLOR_WHITE 0xFFFF
#define COLOR_CYAN 0x07FF
#define COLOR_MUTED 0x7BEF

#define UI_CENTER_X 120
#define UI_CENTER_Y 120
#define UI_RING_OUTER_R 115
#define UI_RING_INNER_R 110
#define UI_GENERIC_Y 56
#define UI_TYPE_Y 92
#define UI_COLOR_Y 134
#define UI_STATUS_Y 182
#define UI_WEIGHT_Y 198
#define UI_COUNTDOWN_Y 154
#define UI_ARROW_TIP_X 40
#define UI_ARROW_BASE_X 30

extern const PlasticOption kTypeDb[];
extern const TypeReadAlias kTypeReadMap[];
extern const uint8_t kSelectableTypeDbIdx[];
extern const ColorOption kColors[];
extern const WeightOption kWeightOptions[];
extern const uint8_t kTypeDbCount;
extern const uint8_t kTypeCount;
extern const uint8_t kColorCount;
extern const uint8_t kTypeReadMapCount;

const PlasticOption &getSelectableTypeOption(uint8_t selectableIdx);
int8_t hexCharToNibble(char c);
bool parseTagHexToRgb565(const String &hex7, uint16_t &rgb565Out);
String typeNameFromCode(const String &code6);
String brandNameFromCode(const String &code6);
int8_t typeIndexFromCode(const String &code6);
String colorNameFromHex(const String &hex7);
int8_t colorIndexFromHex(const String &hex7);
