#include "hardware.h"

#include <Arduino.h>
#include <EEPROM.h>
#include <Wire.h>
#include <string.h>

Hardware::Hardware()
    : lcd_(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS),
      pixels_(NUM_HATCHES, PIN_LED_DATA, NEO_GRB + NEO_KHZ800),
      ledsDirty_(false),
      toneCount_(0),
      toneIndex_(0),
      toneStepStartMs_(0),
      toneActive_(false) {
  memset(servos_, 0, sizeof(servos_));
  memset(buttons_, 0, sizeof(buttons_));
  memset(&startBtn_, 0, sizeof(startBtn_));
  memset(toneQueue_, 0, sizeof(toneQueue_));
  memset(lcdCache_, 0, sizeof(lcdCache_));
}

void Hardware::begin() {
  for (uint8_t i = 0; i < NUM_HATCHES; i++) {
    pinMode(PIN_BTN[i], INPUT_PULLUP);
  }
  pinMode(PIN_BTN_START, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  Wire.begin();
  lcd_.init();
  lcd_.backlight();

  pixels_.begin();
  pixels_.setBrightness(LED_BRIGHTNESS);
  clearLeds();
  flushLeds();

  // Force initial staggered closure on boot so all hatches start closed.
  uint32_t nowMs = millis();
  for (uint8_t i = 0; i < NUM_HATCHES; i++) {
    servos_[i].isOpen = true;
  }
  closeAllHatchesStaggered(nowMs);
}

void Hardware::update(uint32_t nowMs) {
  updateButtons(nowMs);
  updateStartButton(nowMs);
  updateServos(nowMs);
  updateBuzzer(nowMs);
  flushLeds();
}

void Hardware::setHatch(uint8_t idx, bool open, uint32_t nowMs) {
  if (idx >= NUM_HATCHES) {
    return;
  }
  ServoSlot& slot = servos_[idx];
  if (slot.isOpen == open && !slot.hasPendingMove) {
    return;
  }
  slot.hasPendingMove = true;
  slot.pendingOpen = open;
  slot.scheduledAtMs = nowMs;
}

void Hardware::closeAllHatchesStaggered(uint32_t nowMs) {
  uint8_t staggerSlot = 0;
  for (uint8_t i = 0; i < NUM_HATCHES; i++) {
    ServoSlot& slot = servos_[i];
    bool needsClose = slot.isOpen || (slot.hasPendingMove && slot.pendingOpen);
    if (!needsClose) {
      continue;
    }
    slot.hasPendingMove = true;
    slot.pendingOpen = false;
    slot.scheduledAtMs = nowMs + static_cast<uint32_t>(staggerSlot) * SERVO_STAGGER_MS;
    staggerSlot++;
  }
}

void Hardware::setLed(uint8_t idx, RgbColor color) {
  if (idx >= NUM_HATCHES) {
    return;
  }
  pixels_.setPixelColor(idx, pixels_.Color(color.r, color.g, color.b));
  ledsDirty_ = true;
}

void Hardware::clearLeds() {
  pixels_.clear();
  ledsDirty_ = true;
}

bool Hardware::wasTargetPressed(uint8_t idx) const {
  if (idx >= NUM_HATCHES) {
    return false;
  }
  return buttons_[idx].edgeTriggered;
}

void Hardware::clearTargetPresses() {
  for (uint8_t i = 0; i < NUM_HATCHES; i++) {
    buttons_[i].edgeTriggered = false;
  }
}

StartEvent Hardware::pollStartEvent(uint16_t holdThresholdMs, uint32_t nowMs) {
  if (startBtn_.stablePressed && !startBtn_.holdReported) {
    if (nowMs - startBtn_.pressStartMs >= holdThresholdMs) {
      startBtn_.holdReported = true;
      return START_LONG_HOLD;
    }
  }
  if (!startBtn_.stablePressed && startBtn_.pressStartMs != 0) {
    bool wasHeld = startBtn_.holdReported;
    startBtn_.pressStartMs = 0;
    startBtn_.holdReported = false;
    return wasHeld ? START_NONE : START_SHORT_PRESS;
  }
  return START_NONE;
}

void Hardware::playTone(uint16_t freqHz, uint16_t durationMs) {
  ToneStep step = {freqHz, durationMs};
  startMelody(&step, 1);
}

void Hardware::playMenuTick() {
  playTone(1100, 45);
}

void Hardware::playCountdownBeep(bool isGo) {
  if (isGo) {
    playTone(1568, 180);
    return;
  }
  playTone(880, 90);
}

void Hardware::playHitSound() {
  const ToneStep steps[] = {{1047, 45}, {1568, 70}};
  startMelody(steps, 2);
}

void Hardware::playResistSound() {
  const ToneStep steps[] = {{988, 40}, {1319, 55}};
  startMelody(steps, 2);
}

void Hardware::playMissSound() {
  const ToneStep steps[] = {{240, 110}, {160, 170}};
  startMelody(steps, 2);
}

void Hardware::playGameOverSound(bool isNewBest) {
  if (isNewBest) {
    const ToneStep fanfare[] = {{1047, 90}, {1319, 90}, {1568, 90}, {2093, 240}};
    startMelody(fanfare, 4);
    return;
  }
  const ToneStep endTone[] = {{523, 120}, {392, 120}, {330, 220}};
  startMelody(endTone, 3);
}

void Hardware::showLines(const char* line0, const char* line1) {
  char buf0[LCD_COLS + 1];
  char buf1[LCD_COLS + 1];
  formatLcdLine(line0, buf0);
  formatLcdLine(line1, buf1);

  if (strncmp(buf0, lcdCache_[0], LCD_COLS) != 0) {
    memcpy(lcdCache_[0], buf0, LCD_COLS + 1);
    lcd_.setCursor(0, 0);
    lcd_.print(buf0);
  }
  if (strncmp(buf1, lcdCache_[1], LCD_COLS) != 0) {
    memcpy(lcdCache_[1], buf1, LCD_COLS + 1);
    lcd_.setCursor(0, 1);
    lcd_.print(buf1);
  }
}

void Hardware::loadScores(HighScores& out) const {
  EEPROM.get(EEPROM_SCORE_ADDR, out);
  if (out.magic != EEPROM_MAGIC) {
    out.magic = EEPROM_MAGIC;
    out.reflexBest = 0;
    out.trapBest = 0;
    out.sprintBestMs = 0;
  }
}

void Hardware::saveScores(const HighScores& scores) {
  EEPROM.put(EEPROM_SCORE_ADDR, scores);
}

void Hardware::updateButtons(uint32_t nowMs) {
  for (uint8_t i = 0; i < NUM_HATCHES; i++) {
    ButtonState& btn = buttons_[i];
    btn.edgeTriggered = false;
    bool rawPressed = (digitalRead(PIN_BTN[i]) == LOW);
    if (rawPressed != btn.lastRawPressed) {
      btn.lastRawPressed = rawPressed;
      btn.lastChangeMs = nowMs;
      continue;
    }
    if (nowMs - btn.lastChangeMs < DEBOUNCE_MS) {
      continue;
    }
    if (rawPressed != btn.stablePressed) {
      btn.stablePressed = rawPressed;
      if (rawPressed) {
        btn.edgeTriggered = true;
      }
    }
  }
}

void Hardware::updateStartButton(uint32_t nowMs) {
  bool rawPressed = (digitalRead(PIN_BTN_START) == LOW);
  if (rawPressed != startBtn_.lastRawPressed) {
    startBtn_.lastRawPressed = rawPressed;
    startBtn_.lastChangeMs = nowMs;
    return;
  }
  if (nowMs - startBtn_.lastChangeMs < DEBOUNCE_MS) {
    return;
  }
  if (rawPressed != startBtn_.stablePressed) {
    startBtn_.stablePressed = rawPressed;
    if (rawPressed) {
      startBtn_.pressStartMs = (nowMs == 0) ? 1 : nowMs;
      startBtn_.holdReported = false;
    }
  }
}

void Hardware::updateServos(uint32_t nowMs) {
  for (uint8_t i = 0; i < NUM_HATCHES; i++) {
    ServoSlot& slot = servos_[i];
    if (slot.hasPendingMove && static_cast<int32_t>(nowMs - slot.scheduledAtMs) >= 0) {
      slot.hasPendingMove = false;
      if (!slot.isAttached) {
        slot.servo.attach(PIN_SERVO[i]);
        slot.isAttached = true;
      }
      uint8_t angle = slot.pendingOpen ? SERVO_OPEN_ANGLE[i] : SERVO_CLOSED_ANGLE[i];
      slot.servo.write(angle);
      slot.isOpen = slot.pendingOpen;
      slot.moveStartMs = nowMs;
    }
    if (slot.isAttached && (nowMs - slot.moveStartMs >= SERVO_SETTLE_MS)) {
      // Detach once settled to eliminate idle holding current and Timer1/NeoPixel jitter.
      slot.servo.detach();
      slot.isAttached = false;
    }
  }
}

void Hardware::updateBuzzer(uint32_t nowMs) {
  if (!toneActive_) {
    return;
  }
  if (nowMs - toneStepStartMs_ < toneQueue_[toneIndex_].durationMs) {
    return;
  }
  toneIndex_++;
  if (toneIndex_ >= toneCount_) {
    noTone(PIN_BUZZER);
    toneActive_ = false;
    return;
  }
  toneStepStartMs_ = nowMs;
  tone(PIN_BUZZER, toneQueue_[toneIndex_].freqHz);
}

void Hardware::flushLeds() {
  if (!ledsDirty_) {
    return;
  }
  pixels_.show();
  ledsDirty_ = false;
}

void Hardware::enqueueTone(uint16_t freqHz, uint16_t durationMs) {
  if (toneCount_ < TONE_QUEUE_CAP) {
    toneQueue_[toneCount_++] = {freqHz, durationMs};
  }
}

void Hardware::startMelody(const ToneStep* steps, uint8_t count) {
  if (count == 0) {
    return;
  }
  toneCount_ = 0;
  toneIndex_ = 0;
  for (uint8_t i = 0; i < count && i < TONE_QUEUE_CAP; i++) {
    enqueueTone(steps[i].freqHz, steps[i].durationMs);
  }
  toneStepStartMs_ = millis();
  toneActive_ = true;
  tone(PIN_BUZZER, toneQueue_[0].freqHz);
}

void Hardware::formatLcdLine(const char* src, char* dst) {
  uint8_t i = 0;
  while (i < LCD_COLS && src && src[i] != '\0') {
    dst[i] = src[i];
    i++;
  }
  while (i < LCD_COLS) {
    dst[i] = ' ';
    i++;
  }
  dst[LCD_COLS] = '\0';
}
