# FlipTap (Hatch Box v3)

![FlipTap 3D Enclosure Render](docs/renders/render_01_all_hatches_open.jpg)

FlipTap (Hatch Box v3) is a portable, battery-powered mechatronic reaction game built by team **MechLab Odesa** for **Hardware Hackathon Odessa (H2O VI, 2026)**. Concealing six backlit arcade pushbuttons beneath `SG90` motorized hatches on a `15°` sloped deck eliminates peripheral pre-aiming and pairs fast physical movement with cognitive Go/No-Go color rules across timed game modes.

## Project Links and Documentation

* **Final Submission Google Doc:** https://docs.google.com/document/d/1yiy41nwOjHy9jsMoDBFD7z2WHfR5u8pI2SOrcOoV2Xc/edit
* **Primary Wokwi Simulation:** https://wokwi.com/projects/482195158018719745
* **Earlier Wokwi Prototype Reference:** https://wokwi.com/projects/481279905861645313
* **Full Markdown Documentation:** [docs/FlipTap_H2O_VI_2026_Final_Submission.md](docs/FlipTap_H2O_VI_2026_Final_Submission.md)
* **Final Submission PDF:** [docs/FlipTap_H2O_VI_2026_Final_Submission.pdf](docs/FlipTap_H2O_VI_2026_Final_Submission.pdf)

## Team MechLab Odesa

| Member | Role and Focus |
| :--- | :--- |
| **Артём (Artem)** | Team Lead, Wokwi simulation project, firmware integration, and documentation |
| **Илья (Ilya)** | Fusion 360 enclosure mechanics, hatch geometry, fasteners, and 6-hatch kinematics |
| **Андрей (Andrey)** | Component selection, Fusion 360 Electronics schematic/PCB routing, and Wokwi validation |
| **Саша (Sasha / Sasa)** | Three.js 3D web demonstration, Hatch Box v3 parametric CAD, and build documentation pack |

## Hardware Specifications

* **Enclosure:** `300 × 261 × 144 mm` PETG housing with a `15°` sloped top deck, four-part split at `X = 160` and `Y = 95` (`256 × 256 mm` print beds), `19 × M3 × 12` seam screws, and `10` M3 brass heat-set top panel fasteners.
* **Hatch Mechanism:** Six `58 × 52 × 3 mm` shutters driven `0°` to `90°` by `SG90` micro servos over `1:1` parallelogram linkages (`16 mm` horn/lever, `35.0 mm` M2 linkage rod).
* **Controller and Shield:** Arduino Uno R3 (`ATmega328P`) paired with a custom `100 × 100 mm` two-layer `fliptap` THT expansion shield (`Q1` reverse-polarity P-MOSFET guard, `D1` `1N5819` isolation, `R1` `330 Ω`, `C1` `1000 µF`, `C2` `220 µF`, `C3` `100 nF`).
* **User Interface:** Six `30 mm` translucent arcade buttons backlit by `WS2812D-F5` RGB LEDs, one unlit `24 mm` `START` button, a `16×2` `LCD1602` display (`PCF8574T` I2C `0x27`), and a `12 mm` passive piezo buzzer (`tone()` on `A2`).
* **Power Supply:** `1S2P` 18650 Li-ion pack (`3.0` to `4.2 V`) with `IP5306-I2C` `5 V / 2.1 A` USB-C charger/boost and spliced I2C always-on standby control.

## Repository Structure

| Path | Contents |
| :--- | :--- |
| [firmware/fliptap_firmware/](firmware/fliptap_firmware/) | Non-blocking `millis()` Arduino Uno firmware (`Reflex`, `Color Trap`, `Speed Sprint`) and upload guide |
| [simulation/wokwi/](simulation/wokwi/) | Browser simulation sketch (`sketch.ino`), wiring (`diagram.json`), and library manifest (`libraries.txt`) |
| [cad/](cad/) | 3D STEP assemblies for Hatch Box v3 (closed/open states) and the custom `fliptap` shield PCB |
| [docs/](docs/) | Final H2O VI submission (Markdown and PDF), build documentation pack, Appendix A/Б, and Checklist 1 |
| [docs/drawings/](docs/drawings/) | Five A3 engineering sheets (`HB3-A.1`, `HB3-A.2`, `HB3-B.1` to `HB3-B.3`) and early concept sketches |
| [docs/renders/](docs/renders/) | Nine CAD enclosure renders and hardware visualization images |

## Quick Start

### Arduino Uno Firmware

1. Open [firmware/fliptap_firmware/fliptap_firmware.ino](firmware/fliptap_firmware/fliptap_firmware.ino) in the Arduino IDE.
2. Install **LiquidCrystal I2C** (Frank de Brabander) and **Adafruit NeoPixel** (Adafruit) from the Library Manager.
3. Select **Board: Arduino Uno**, connect via USB Type-B, verify servo horns are centered or detached before first boot, and upload.

### Wokwi Simulation

Open the [Primary Wokwi Simulation](https://wokwi.com/projects/482195158018719745) or load the files in [simulation/wokwi/](simulation/wokwi/) directly into a Wokwi Arduino Uno project (`S` or Start button begins a 30 s round, buttons `1` to `6` hit active hatches).
