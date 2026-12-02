#pragma once

#include <Adafruit_NeoPixel.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <stdint.h>

#include "config.h"

struct ButtonState {
  bool stablePressed;
  bool lastRawPressed;
  bool edgeTriggered;
  uint32_t lastChangeMs;
};

struct StartButtonState {
  bool stablePressed;
  bool lastRawPressed;
  bool holdReported;
  uint32_t lastChangeMs;
  uint32_t pressStartMs;
};

struct ServoSlot {
  Servo servo;
  bool isOpen;
  bool isAttached;
  bool hasPendingMove;
  bool pendingOpen;
  uint32_t scheduledAtMs;
  uint32_t moveStartMs;
};

struct ToneStep {
  uint16_t freqHz;
  uint16_t durationMs;
};

class Hardware {
public:
  Hardware();

  void begin();
  void update(uint32_t nowMs);

  // Servo control
  void setHatch(uint8_t idx, bool open, uint32_t nowMs);
  void closeAllHatchesStaggered(uint32_t nowMs);

  // Addressable RGB LED control
  void setLed(uint8_t idx, RgbColor color);
  void clearLeds();

  // Button polling
  bool wasTargetPressed(uint8_t idx) const;
  void clearTargetPresses();
  StartEvent pollStartEvent(uint16_t holdThresholdMs, uint32_t nowMs);

  // Non-blocking passive buzzer
  void playTone(uint16_t freqHz, uint16_t durationMs);
  void playMenuTick();
  void playCountdownBeep(bool isGo);
  void playHitSound();
  void playResistSound();
  void playMissSound();
  void playGameOverSound(bool isNewBest);

  // 16x2 I2C LCD
  void showLines(const char* line0, const char* line1);

  // Persistent high scores
  void loadScores(HighScores& out) const;
  void saveScores(const HighScores& scores);

private:
  static constexpr uint8_t TONE_QUEUE_CAP = 4;

  LiquidCrystal_I2C lcd_;
  Adafruit_NeoPixel pixels_;
  ServoSlot servos_[NUM_HATCHES];
  ButtonState buttons_[NUM_HATCHES];
  StartButtonState startBtn_;

  bool ledsDirty_;
  ToneStep toneQueue_[TONE_QUEUE_CAP];
  uint8_t toneCount_;
  uint8_t toneIndex_;
  uint32_t toneStepStartMs_;
  bool toneActive_;

  char lcdCache_[LCD_ROWS][LCD_COLS + 1];

  void updateButtons(uint32_t nowMs);
  void updateStartButton(uint32_t nowMs);
  void updateServos(uint32_t nowMs);
  void updateBuzzer(uint32_t nowMs);
  void flushLeds();
  void enqueueTone(uint16_t freqHz, uint16_t durationMs);
  void startMelody(const ToneStep* steps, uint8_t count);
  static void formatLcdLine(const char* src, char* dst);
};
