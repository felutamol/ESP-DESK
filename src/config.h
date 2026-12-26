#pragma once
#include <Arduino.h>

// ===================== PINOUT ESP32-C3 SUPERMINI =====================
constexpr int8_t PIN_TFT_SCK  = 4;
constexpr int8_t PIN_TFT_SDA  = 6;   // MOSI
constexpr int8_t PIN_TFT_RST  = 10;
constexpr int8_t PIN_TFT_DC   = 7;
constexpr int8_t PIN_TFT_CS   = 5;   // Terkonfirmasi CS active-LOW (bukan BLK)
constexpr int8_t PIN_BTN_INT  = 1;   // Tombol Interrupt (INPUT_PULLUP -> GND)

constexpr int8_t PIN_TFT_BL   = 3;   // Backlight LED langsung (PWM, aktif-HIGH)

// Pin cadangan untuk PCB final
constexpr int8_t PIN_BAT_ADC  = 0;   // ADC1_CH0 untuk tegangan baterai

// ===================== OPSI HARDWARE =====================
#define USE_BAT_ADC           0      // 0 = tes USB/breadboard, 1 = PCB final (divider di GPIO0)
#define USE_LOW_CPU_CLOCK     1
#define CPU_MHZ               80

// ===================== KALIBRASI MODUL 1.8" 128x160 V1.1 (ST7735S) =====================
#define USE_PANEL_ST7735S     1

constexpr uint16_t TFT_W            = 128;
constexpr uint16_t TFT_H            = 160;
constexpr uint16_t PANEL_MEM_W      = 132;
constexpr uint16_t PANEL_MEM_H      = 162;
constexpr int16_t  PANEL_OFFSET_X   = 0;
constexpr int16_t  PANEL_OFFSET_Y   = 0;
constexpr bool     PANEL_RGB_ORDER  = true;      // BGR (merah/biru tertukar jika false)
constexpr bool     PANEL_INVERT     = false;
constexpr uint8_t  PANEL_ROTATION   = 0;         // Portrait. Rotasi 2 butuh kalibrasi offset ulang

constexpr uint8_t  PANEL_SPI_MODE   = 0;
constexpr uint32_t SPI_FREQ_WRITE   = 27000000;  // clock aktual dibulatkan ke pembagi 80 MHz
// DMA menggunakan SPI_DMA_CH_AUTO di src/lgfx_setup.hpp

// ===================== BACKLIGHT =====================
constexpr uint32_t BL_PWM_FREQ      = 12000;     // Hz
constexpr uint8_t  BL_PWM_CHANNEL   = 0;         // LEDC channel (tidak dipakai fitur lain)
constexpr uint8_t  BL_BRIGHTNESS    = 230;       // default 0-255 (bisa diubah dari web)
constexpr uint8_t  BL_MIN_USER      = 30;        // batas bawah slider web
constexpr uint8_t  BL_DIM           = 60;        // saat chibi tidur / BLE ON
constexpr uint8_t  BL_LOWBAT        = 80;        // batas maksimum saat baterai lemah
constexpr int      BL_FADE_STEP     = 4;         // perubahan per 10 ms
constexpr uint32_t BL_PREVIEW_MS    = 3000;      // pratinjau slider saat BLE ON
constexpr int      BAT_LOW_PCT      = 25;        // masuk mode redup di bawah ini
constexpr int      BAT_OK_PCT       = 30;        // keluar mode redup
constexpr uint32_t BAT_CHECK_MS     = 5000;

// ===================== HEMAT DAYA (aktif hanya saat baterai terdeteksi) =====================
constexpr uint32_t IDLE_SLEEP_MS    = 10UL * 60UL * 1000UL;  // ekspresi tidur + redup
constexpr uint32_t IDLE_DEEP_MS     = 30UL * 60UL * 1000UL;  // deep sleep

// ===================== TIMING & FPS =====================
constexpr uint32_t TARGET_FRAME_MS  = 40;    // 25 FPS (38 = ~26,3 FPS, 36 = ~27,8 FPS)
constexpr uint32_t SLEEP_FRAME_MS   = 100;   // 10 FPS saat chibi tidur
constexpr uint32_t EDGE_DEBOUNCE_MS = 30;
constexpr uint32_t CLICK_WIN_MS     = 350;
constexpr uint32_t LONG_PRESS_MS    = 1500;

// ===================== FITUR =====================
#define AUTO_SLEEP      0      // 1 = tidur otomatis setelah idle (default simulator: mati)
#define FUR_TUFT        1      // bulu telinga
#define AUTO_BLINK      1
constexpr uint32_t SLEEP_IDLE_MS  = 10000;
constexpr uint32_t BOOT_MS        = 2400;   // lama sapaan "Ohayou!"

// ===================== BLE UPLOAD (BURST MODE) =====================
constexpr const char* BLE_DEVICE_NAME = "MiniDesk-C3"; // wajib diawali "MiniDesk" (cocok filter web)
constexpr size_t      MAX_JPG_BYTES   = 24576;         // maks 24 KB per foto
constexpr size_t      MAX_CARD_JSON   = 3072;          // maks 3 KB per kartu (UTF-8 Jepang/Korea)