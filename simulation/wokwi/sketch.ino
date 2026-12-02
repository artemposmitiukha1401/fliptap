// FlipTap (Hatch Box v3) - Single-file Wokwi Arduino Uno Simulation Sketch
// Verified PCB shield pin mapping (fliptap PCB 3D STEP)

#include <Arduino.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <Wire.h>
#include <EEPROM.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>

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

// Power budget & timing parameters (IP5306 rail + NeoPixel safety)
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
  bool isOpen = false;
  bool isAttached = false;
  bool hasPendingMove = false;
  bool pendingOpen = false;
  uint32_t scheduledAtMs = 0;
  uint32_t moveStartMs = 0;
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

// Note: Never memset servos_ because each Servo object holds a constructor-assigned servoIndex.
Hardware::Hardware()
    : lcd_(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS),
      pixels_(NUM_HATCHES, PIN_LED_DATA, NEO_GRB + NEO_KHZ800),
      ledsDirty_(false),
      toneCount_(0),
      toneIndex_(0),
      toneStepStartMs_(0),
      toneActive_(false) {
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

enum PlayPhase : uint8_t {
  PHASE_WAIT_NEXT = 0,
  PHASE_TARGET_ACTIVE = 1
};

class GameEngine {
public:
  explicit GameEngine(Hardware& hw);

  void begin(uint32_t nowMs);
  void update(uint32_t nowMs);

private:
  Hardware& hw_;
  HighScores scores_;

  AppState state_;
  GameMode mode_;
  PlayPhase phase_;

  uint8_t countdownVal_;
  uint32_t phaseStartMs_;
  uint32_t pauseDurationMs_;

  uint16_t score_;
  uint8_t lives_;
  uint8_t activeHatch_;
  uint8_t lastHatch_;
  bool isTrap_;
  uint16_t activeWindowMs_;
  uint32_t targetOpenedAtMs_;

  uint32_t reactionSumMs_;
  uint16_t reactionHits_;
  uint32_t sprintStartMs_;
  uint32_t sprintPenaltyMs_;
  uint32_t finalSprintMs_;
  bool isNewBest_;

  uint32_t flashOffAtMs_;
  uint8_t flashHatch_;
  uint32_t lastLcdRefreshMs_;

  void enterMenu();
  void enterCountdown(uint32_t nowMs);
  void enterPlaying(uint32_t nowMs);
  void enterGameOver(uint32_t nowMs);

  void updateMenu(uint32_t nowMs);
  void updateCountdown(uint32_t nowMs);
  void updatePlaying(uint32_t nowMs);
  void updateGameOver(uint32_t nowMs);
  void updateFlash(uint32_t nowMs);

  void spawnTarget(uint32_t nowMs);
  void handleActiveTarget(uint32_t nowMs);
  void registerHit(uint32_t nowMs);
  void registerMistake(uint32_t nowMs, bool closeActive);
  void closeTargetAndPause(uint32_t nowMs);

  void renderMenuLcd();
  void renderPlayingLcd(uint32_t nowMs);
  void renderGameOverLcd();

  uint8_t pickRandomHatch() const;
  RgbColor pickReflexColor() const;
  uint16_t calcWindowMs(uint16_t initMs, uint16_t minMs, uint16_t stepMs) const;
  static void formatCentis(uint32_t ms, char* buf, uint8_t size);
};

namespace {
constexpr uint8_t INVALID_HATCH = 0xFF;

const char* modeTitle(GameMode mode) {
  switch (mode) {
    case MODE_REFLEX:
      return ">1.Reflex";
    case MODE_COLOR_TRAP:
      return ">2.Color Trap";
    case MODE_SPEED_SPRINT:
      return ">3.Speed Sprint";
    default:
      return ">FlipTap";
  }
}
} // namespace

GameEngine::GameEngine(Hardware& hw)
    : hw_(hw),
      state_(STATE_MENU),
      mode_(MODE_REFLEX),
      phase_(PHASE_WAIT_NEXT),
      countdownVal_(3),
      phaseStartMs_(0),
      pauseDurationMs_(0),
      score_(0),
      lives_(MAX_LIVES),
      activeHatch_(INVALID_HATCH),
      lastHatch_(INVALID_HATCH),
      isTrap_(false),
      activeWindowMs_(0),
      targetOpenedAtMs_(0),
      reactionSumMs_(0),
      reactionHits_(0),
      sprintStartMs_(0),
      sprintPenaltyMs_(0),
      finalSprintMs_(0),
      isNewBest_(false),
      flashOffAtMs_(0),
      flashHatch_(INVALID_HATCH),
      lastLcdRefreshMs_(0) {
  scores_.magic = EEPROM_MAGIC;
  scores_.reflexBest = 0;
  scores_.trapBest = 0;
  scores_.sprintBestMs = 0;
}

void GameEngine::begin(uint32_t nowMs) {
  hw_.loadScores(scores_);
  phaseStartMs_ = nowMs;
  enterMenu();
}

void GameEngine::update(uint32_t nowMs) {
  updateFlash(nowMs);
  switch (state_) {
    case STATE_MENU:
      updateMenu(nowMs);
      break;
    case STATE_COUNTDOWN:
      updateCountdown(nowMs);
      break;
    case STATE_PLAYING:
      updatePlaying(nowMs);
      break;
    case STATE_GAME_OVER:
      updateGameOver(nowMs);
      break;
  }
}

void GameEngine::enterMenu() {
  state_ = STATE_MENU;
  activeHatch_ = INVALID_HATCH;
  hw_.clearLeds();
  hw_.clearTargetPresses();
  renderMenuLcd();
}

void GameEngine::enterCountdown(uint32_t nowMs) {
  state_ = STATE_COUNTDOWN;
  countdownVal_ = 3;
  phaseStartMs_ = nowMs;
  hw_.closeAllHatchesStaggered(nowMs);
  hw_.clearLeds();
  hw_.clearTargetPresses();
  hw_.playCountdownBeep(false);
  hw_.showLines("Get Ready!", "       3        ");
}

void GameEngine::enterPlaying(uint32_t nowMs) {
  state_ = STATE_PLAYING;
  phase_ = PHASE_WAIT_NEXT;
  score_ = 0;
  lives_ = MAX_LIVES;
  activeHatch_ = INVALID_HATCH;
  lastHatch_ = INVALID_HATCH;
  isTrap_ = false;
  reactionSumMs_ = 0;
  reactionHits_ = 0;
  sprintStartMs_ = 0;
  sprintPenaltyMs_ = 0;
  finalSprintMs_ = 0;
  isNewBest_ = false;
  phaseStartMs_ = nowMs;
  pauseDurationMs_ = 250;
  lastLcdRefreshMs_ = 0;
  hw_.clearTargetPresses();
  renderPlayingLcd(nowMs);
}

void GameEngine::enterGameOver(uint32_t nowMs) {
  state_ = STATE_GAME_OVER;
  activeHatch_ = INVALID_HATCH;
  hw_.closeAllHatchesStaggered(nowMs);
  hw_.clearLeds();
  hw_.clearTargetPresses();

  isNewBest_ = false;
  if (mode_ == MODE_REFLEX && score_ > scores_.reflexBest) {
    scores_.reflexBest = score_;
    isNewBest_ = true;
  } else if (mode_ == MODE_COLOR_TRAP && score_ > scores_.trapBest) {
    scores_.trapBest = score_;
    isNewBest_ = true;
  } else if (mode_ == MODE_SPEED_SPRINT) {
    bool better = (scores_.sprintBestMs == 0 || finalSprintMs_ < scores_.sprintBestMs);
    if (finalSprintMs_ > 0 && better) {
      scores_.sprintBestMs = finalSprintMs_;
      isNewBest_ = true;
    }
  }
  if (isNewBest_) {
    hw_.saveScores(scores_);
  }

  hw_.playGameOverSound(isNewBest_);
  renderGameOverLcd();
}

void GameEngine::updateMenu(uint32_t nowMs) {
  StartEvent ev = hw_.pollStartEvent(START_HOLD_MENU_MS, nowMs);
  if (ev == START_LONG_HOLD) {
    mode_ = static_cast<GameMode>((static_cast<uint8_t>(mode_) + 1) % MODE_COUNT);
    hw_.playMenuTick();
    renderMenuLcd();
    return;
  }
  if (ev == START_SHORT_PRESS) {
    enterCountdown(nowMs);
  }
}

void GameEngine::updateCountdown(uint32_t nowMs) {
  if (nowMs - phaseStartMs_ < COUNTDOWN_STEP_MS) {
    return;
  }
  phaseStartMs_ = nowMs;
  if (countdownVal_ > 1) {
    countdownVal_--;
    hw_.playCountdownBeep(false);
    char line1[LCD_COLS + 1];
    snprintf(line1, sizeof(line1), "       %u        ", countdownVal_);
    hw_.showLines("Get Ready!", line1);
    return;
  }
  if (countdownVal_ == 1) {
    countdownVal_ = 0;
    hw_.playCountdownBeep(true);
    hw_.showLines("      GO!       ", "                ");
    return;
  }
  enterPlaying(nowMs);
}

void GameEngine::updatePlaying(uint32_t nowMs) {
  if (hw_.pollStartEvent(START_HOLD_ABORT_MS, nowMs) == START_LONG_HOLD) {
    hw_.closeAllHatchesStaggered(nowMs);
    hw_.playMenuTick();
    enterMenu();
    return;
  }

  if (phase_ == PHASE_WAIT_NEXT) {
    if (nowMs - phaseStartMs_ >= pauseDurationMs_) {
      spawnTarget(nowMs);
    }
  } else {
    handleActiveTarget(nowMs);
  }

  if (state_ == STATE_PLAYING && nowMs - lastLcdRefreshMs_ >= 100) {
    renderPlayingLcd(nowMs);
    lastLcdRefreshMs_ = nowMs;
  }
}

void GameEngine::updateGameOver(uint32_t nowMs) {
  StartEvent ev = hw_.pollStartEvent(START_HOLD_MENU_MS, nowMs);
  if (ev == START_SHORT_PRESS) {
    enterCountdown(nowMs);
    return;
  }
  if (ev == START_LONG_HOLD) {
    hw_.playMenuTick();
    enterMenu();
  }
}

void GameEngine::updateFlash(uint32_t nowMs) {
  if (flashHatch_ == INVALID_HATCH) {
    return;
  }
  if (static_cast<int32_t>(nowMs - flashOffAtMs_) >= 0) {
    if (state_ != STATE_PLAYING || flashHatch_ != activeHatch_) {
      hw_.setLed(flashHatch_, COLOR_OFF);
    } else if (mode_ == MODE_SPEED_SPRINT) {
      hw_.setLed(flashHatch_, COLOR_CYAN);
    }
    flashHatch_ = INVALID_HATCH;
  }
}

void GameEngine::spawnTarget(uint32_t nowMs) {
  activeHatch_ = pickRandomHatch();
  lastHatch_ = activeHatch_;
  targetOpenedAtMs_ = nowMs;
  phase_ = PHASE_TARGET_ACTIVE;
  hw_.clearTargetPresses();

  RgbColor ledColor = COLOR_GREEN;
  isTrap_ = false;
  if (mode_ == MODE_REFLEX) {
    ledColor = pickReflexColor();
    activeWindowMs_ = calcWindowMs(REFLEX_INIT_WINDOW_MS, REFLEX_MIN_WINDOW_MS, REFLEX_STEP_MS);
  } else if (mode_ == MODE_COLOR_TRAP) {
    isTrap_ = (random(100) < TRAP_CHANCE_PCT);
    ledColor = isTrap_ ? COLOR_RED : COLOR_GREEN;
    activeWindowMs_ = isTrap_
                          ? calcWindowMs(TRAP_HOLD_INIT_MS, TRAP_HOLD_MIN_MS, TRAP_STEP_MS)
                          : calcWindowMs(TRAP_GO_INIT_MS, TRAP_GO_MIN_MS, TRAP_STEP_MS);
  } else {
    ledColor = COLOR_CYAN;
    activeWindowMs_ = 0;
    if (sprintStartMs_ == 0) {
      sprintStartMs_ = nowMs;
    }
  }

  hw_.setLed(activeHatch_, ledColor);
  hw_.setHatch(activeHatch_, true, nowMs);
  renderPlayingLcd(nowMs);
  lastLcdRefreshMs_ = nowMs;
}

void GameEngine::handleActiveTarget(uint32_t nowMs) {
  if (hw_.wasTargetPressed(activeHatch_)) {
    if (isTrap_) {
      registerMistake(nowMs, true);
    } else {
      registerHit(nowMs);
    }
    return;
  }

  for (uint8_t i = 0; i < NUM_HATCHES; i++) {
    if (i != activeHatch_ && hw_.wasTargetPressed(i)) {
      registerMistake(nowMs, mode_ != MODE_SPEED_SPRINT);
      return;
    }
  }

  if (activeWindowMs_ > 0 && (nowMs - targetOpenedAtMs_ >= activeWindowMs_)) {
    if (isTrap_) {
      score_++;
      hw_.playResistSound();
      closeTargetAndPause(nowMs);
    } else {
      registerMistake(nowMs, true);
    }
  }
}

void GameEngine::registerHit(uint32_t nowMs) {
  score_++;
  reactionSumMs_ += (nowMs - targetOpenedAtMs_);
  reactionHits_++;
  hw_.playHitSound();

  if (mode_ == MODE_SPEED_SPRINT && score_ >= SPRINT_TARGET_COUNT) {
    finalSprintMs_ = (nowMs - sprintStartMs_) + sprintPenaltyMs_;
    enterGameOver(nowMs);
    return;
  }
  closeTargetAndPause(nowMs);
}

void GameEngine::registerMistake(uint32_t nowMs, bool closeActive) {
  hw_.playMissSound();
  if (mode_ == MODE_SPEED_SPRINT) {
    sprintPenaltyMs_ += SPRINT_WRONG_PENALTY_MS;
    flashHatch_ = activeHatch_;
    flashOffAtMs_ = nowMs + 180;
    hw_.setLed(activeHatch_, COLOR_RED);
    return;
  }

  flashHatch_ = activeHatch_;
  flashOffAtMs_ = nowMs + 220;
  hw_.setLed(activeHatch_, COLOR_RED);

  if (lives_ > 0) {
    lives_--;
  }
  if (lives_ == 0) {
    enterGameOver(nowMs);
    return;
  }
  if (closeActive) {
    hw_.setHatch(activeHatch_, false, nowMs);
    activeHatch_ = INVALID_HATCH;
    phase_ = PHASE_WAIT_NEXT;
    phaseStartMs_ = nowMs;
    pauseDurationMs_ = random(ROUND_PAUSE_MIN_MS, ROUND_PAUSE_MAX_MS + 1);
  }
  renderPlayingLcd(nowMs);
}

void GameEngine::closeTargetAndPause(uint32_t nowMs) {
  hw_.setLed(activeHatch_, COLOR_OFF);
  hw_.setHatch(activeHatch_, false, nowMs);
  activeHatch_ = INVALID_HATCH;
  phase_ = PHASE_WAIT_NEXT;
  phaseStartMs_ = nowMs;
  pauseDurationMs_ = (mode_ == MODE_SPEED_SPRINT)
                         ? 180
                         : static_cast<uint32_t>(random(ROUND_PAUSE_MIN_MS, ROUND_PAUSE_MAX_MS + 1));
  renderPlayingLcd(nowMs);
}

void GameEngine::renderMenuLcd() {
  char line1[LCD_COLS + 1];
  if (mode_ == MODE_REFLEX) {
    snprintf(line1, sizeof(line1), "Best:%-3u Hold:Md", scores_.reflexBest);
  } else if (mode_ == MODE_COLOR_TRAP) {
    snprintf(line1, sizeof(line1), "Best:%-3u Hold:Md", scores_.trapBest);
  } else if (scores_.sprintBestMs > 0) {
    char tbuf[10];
    formatCentis(scores_.sprintBestMs, tbuf, sizeof(tbuf));
    snprintf(line1, sizeof(line1), "Best:%-6s H:Md", tbuf);
  } else {
    snprintf(line1, sizeof(line1), "Best:--.--s H:Md");
  }
  hw_.showLines(modeTitle(mode_), line1);
}

void GameEngine::renderPlayingLcd(uint32_t nowMs) {
  char line0[LCD_COLS + 1];
  char line1[LCD_COLS + 1];

  if (mode_ == MODE_SPEED_SPRINT) {
    uint32_t elapsed = (sprintStartMs_ == 0) ? 0 : (nowMs - sprintStartMs_) + sprintPenaltyMs_;
    char tbuf[10];
    formatCentis(elapsed, tbuf, sizeof(tbuf));
    snprintf(line0, sizeof(line0), "Sprint %2u/%-2u    ", score_, SPRINT_TARGET_COUNT);
    snprintf(line1, sizeof(line1), "Time:%-8s   ", tbuf);
    hw_.showLines(line0, line1);
    return;
  }

  const char* label = (mode_ == MODE_REFLEX) ? "Reflex" : "Trap";
  snprintf(line0, sizeof(line0), "%-6s Sc:%-4u  ", label, score_);
  snprintf(line1, sizeof(line1), "Lives:%u/%u       ", lives_, MAX_LIVES);
  hw_.showLines(line0, line1);
}

void GameEngine::renderGameOverLcd() {
  char line0[LCD_COLS + 1];
  char line1[LCD_COLS + 1];
  uint16_t avgMs = (reactionHits_ > 0) ? static_cast<uint16_t>(reactionSumMs_ / reactionHits_) : 0;

  if (mode_ == MODE_SPEED_SPRINT) {
    char tbuf[10];
    formatCentis(finalSprintMs_, tbuf, sizeof(tbuf));
    snprintf(line0, sizeof(line0), isNewBest_ ? "NEW BEST %s" : "Time: %s", tbuf);
  } else {
    uint16_t best = (mode_ == MODE_REFLEX) ? scores_.reflexBest : scores_.trapBest;
    if (isNewBest_) {
      snprintf(line0, sizeof(line0), "NEW BEST! Sc:%u", score_);
    } else {
      snprintf(line0, sizeof(line0), "Sc:%-3u Best:%-3u", score_, best);
    }
  }
  snprintf(line1, sizeof(line1), "Avg:%-4ums START", avgMs);
  hw_.showLines(line0, line1);
}

uint8_t GameEngine::pickRandomHatch() const {
  uint8_t candidate = static_cast<uint8_t>(random(NUM_HATCHES));
  if (candidate == lastHatch_) {
    candidate = static_cast<uint8_t>((candidate + 1 + random(NUM_HATCHES - 1)) % NUM_HATCHES);
  }
  return candidate;
}

RgbColor GameEngine::pickReflexColor() const {
  static const RgbColor palette[] = {COLOR_GREEN, COLOR_BLUE, COLOR_CYAN, COLOR_YELLOW, COLOR_MAGENTA};
  constexpr uint8_t count = sizeof(palette) / sizeof(palette[0]);
  return palette[(score_ / 5) % count];
}

uint16_t GameEngine::calcWindowMs(uint16_t initMs, uint16_t minMs, uint16_t stepMs) const {
  uint32_t drop = static_cast<uint32_t>(score_) * stepMs;
  if (drop >= initMs || (initMs - drop) < minMs) {
    return minMs;
  }
  return static_cast<uint16_t>(initMs - drop);
}

void GameEngine::formatCentis(uint32_t ms, char* buf, uint8_t size) {
  uint32_t cs = ms / 10;
  snprintf(buf, size, "%lu.%02lus", static_cast<unsigned long>(cs / 100),
           static_cast<unsigned long>(cs % 100));
}

Hardware hardware;
GameEngine game(hardware);

void setup() {
  randomSeed(analogRead(PIN_ENTROPY));
  hardware.begin();
  game.begin(millis());
}

void loop() {
  uint32_t nowMs = millis();
  hardware.update(nowMs);
  game.update(nowMs);
}
