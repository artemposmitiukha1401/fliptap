#include "config.h"
#include "game.h"
#include "hardware.h"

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
