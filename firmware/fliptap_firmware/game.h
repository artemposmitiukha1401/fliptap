#pragma once

#include <stdint.h>

#include "config.h"
#include "hardware.h"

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
