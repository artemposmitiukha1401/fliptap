#pragma once

#include <Arduino.h>
#include <stdint.h>

constexpr uint8_t NUM_HATCHES = 6;

// Verified PCB shield pin mapping (fliptap PCB 3D STEP)
constexpr uint8_t PIN_BTN[NUM_HATCHES] = {2, 3, 4, 5, A0, A1};
constexpr uint8_t PIN_BTN_START = 6;
constexpr uint8_t PIN_SERVO[NUM_HATCHES] = {7, 8, 9, 10, 12, 13};
constexpr uint8_t PIN_LED_DATA = 11;
constexpr uint8_t PIN_BUZZER = A2;
constexpr uint8_t PIN_ENTROPY = A3; // Spare unconnected analog pin

// I2C 16x2 LCD configuration (some backpacks use 0x3F instead of 0x27).
// Note: Shield OLED header order is 1:GND, 2:5V, 3:SCL, 4:SDA.
constexpr uint8_t LCD_I2C_ADDR = 0x27;
constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;

// Mirrored SG90 horn geometry: left column (0,2,4) vs right column (1,3,5).
constexpr uint8_t SERVO_CLOSED_ANGLE[NUM_HATCHES] = {130, 50, 130, 50, 130, 50};
constexpr uint8_t SERVO_OPEN_ANGLE[NUM_HATCHES] = {55, 125, 55, 125, 55, 125};

// Power budget & timing parameters (IP5306 2.4 A rail + NeoPixel safety)
constexpr uint16_t SERVO_SETTLE_MS = 450;
constexpr uint16_t SERVO_STAGGER_MS = 120;
constexpr uint8_t LED_BRIGHTNESS = 120;
constexpr uint16_t DEBOUNCE_MS = 25;
constexpr uint16_t START_HOLD_MENU_MS = 650;
constexpr uint16_t START_HOLD_ABORT_MS = 1200;
constexpr uint16_t COUNTDOWN_STEP_MS = 700;

// Game tuning parameters
constexpr uint8_t MAX_LIVES = 3;
constexpr uint16_t REFLEX_INIT_WINDOW_MS = 2000;
constexpr uint16_t REFLEX_MIN_WINDOW_MS = 550;
constexpr uint16_t REFLEX_STEP_MS = 60;

constexpr uint8_t TRAP_CHANCE_PCT = 30;
constexpr uint16_t TRAP_GO_INIT_MS = 1800;
constexpr uint16_t TRAP_GO_MIN_MS = 650;
constexpr uint16_t TRAP_HOLD_INIT_MS = 1200;
constexpr uint16_t TRAP_HOLD_MIN_MS = 700;
constexpr uint16_t TRAP_STEP_MS = 45;

constexpr uint8_t SPRINT_TARGET_COUNT = 20;
constexpr uint16_t SPRINT_WRONG_PENALTY_MS = 500;

constexpr uint16_t ROUND_PAUSE_MIN_MS = 300;
constexpr uint16_t ROUND_PAUSE_MAX_MS = 700;

struct RgbColor {
  uint8_t r;
  uint8_t g;
  uint8_t b;
};

constexpr RgbColor COLOR_OFF = {0, 0, 0};
constexpr RgbColor COLOR_GREEN = {0, 255, 40};
constexpr RgbColor COLOR_RED = {255, 0, 0};
constexpr RgbColor COLOR_BLUE = {0, 80, 255};
constexpr RgbColor COLOR_CYAN = {0, 220, 255};
constexpr RgbColor COLOR_YELLOW = {255, 180, 0};
constexpr RgbColor COLOR_MAGENTA = {255, 0, 180};

enum GameMode : uint8_t {
  MODE_REFLEX = 0,
  MODE_COLOR_TRAP = 1,
  MODE_SPEED_SPRINT = 2,
  MODE_COUNT = 3
};

enum AppState : uint8_t {
  STATE_MENU = 0,
  STATE_COUNTDOWN = 1,
  STATE_PLAYING = 2,
  STATE_GAME_OVER = 3
};

enum StartEvent : uint8_t {
  START_NONE = 0,
  START_SHORT_PRESS = 1,
  START_LONG_HOLD = 2
};

constexpr uint16_t EEPROM_MAGIC = 0xC301;
constexpr int EEPROM_SCORE_ADDR = 0;

struct HighScores {
  uint16_t magic;
  uint16_t reflexBest;
  uint16_t trapBest;
  uint32_t sprintBestMs; // 0 means no completed sprint yet
};
