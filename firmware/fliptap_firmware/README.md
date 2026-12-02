# FlipTap Firmware (`Hatch_Box_v3`)

Arduino Uno firmware for the FlipTap six-hatch reaction trainer.

## Files

* `fliptap_firmware.ino`: Sketch entry point (`setup` / `loop`).
* `config.h`: Pin assignments, servo calibration angles, timing limits, and color palette.
* `hardware.h` / `hardware.cpp`: Non-blocking servo scheduler, debounced buttons, WS2812B LED driver, passive buzzer tone queue, I2C LCD cache, and EEPROM storage.
* `game.h` / `game.cpp`: State machine and three game modes (`Reflex`, `Color Trap`, `Speed Sprint`).

## Required Libraries

Install these libraries in the Arduino IDE Library Manager (in addition to built-in `Servo`, `Wire`, and `EEPROM`):

* **LiquidCrystal I2C** by Frank de Brabander
* **Adafruit NeoPixel** by Adafruit

## Upload Instructions

1. Open `fliptap_firmware.ino` in the Arduino IDE.
2. Select **Board: Arduino Uno**.
3. Connect a USB Type-B cable to the rear enclosure port.
4. Before first upload with mechanical linkages attached, verify or detach servo horns so initial startup centering does not bind the shutters.
5. Click **Upload**.

## Controls

* **Menu**: Tap `START` to start the selected game mode. Hold `START` (~0.65 s) to cycle between `1.Reflex`, `2.Color Trap`, and `3.Speed Sprint`.
* **In-Game**: Press the illuminated button inside an open hatch. In `Color Trap`, press **green** targets and ignore **red** trap hatches until they close. Hold `START` (~1.2 s) at any time to abort back to the menu.
* **Game Over**: Tap `START` to replay the same mode, or hold `START` (~0.65 s) to return to the menu.

## Calibration Notes

* **Servo angles (`config.h`)**: Left-column hatches (`1, 3, 5` -> array indices `0, 2, 4`) and right-column hatches (`2, 4, 6` -> indices `1, 3, 5`) have mirrored SG90 mounting orientations. Adjust `SERVO_CLOSED_ANGLE` and `SERVO_OPEN_ANGLE` per channel in `config.h` until each shutter sits flush when closed and clears the top panel (~90 degrees) when open.
* **I2C LCD address (`config.h`)**: Default is `LCD_I2C_ADDR = 0x27`. Change to `0x3F` if your I2C backpack uses the alternate PCF8574A address. Confirm `Cable_I2C_LCD` matches the shield `OLED` header pin order (`1:GND, 2:5V, 3:SCL, 4:SDA`).
