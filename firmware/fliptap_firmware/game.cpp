#include "game.h"

#include <Arduino.h>
#include <stdio.h>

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
