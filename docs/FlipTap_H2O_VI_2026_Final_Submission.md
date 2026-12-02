# FlipTap (Hatch Box v3) H2O VI 2026 Final Project Submission

**Hackathon:** Hardware Hackathon Odessa (H2O VI, 2026) | **Project:** FlipTap | **Team:** MechLab Odesa | **Hardware Revision:** Hatch Box v3 / `fliptap` Shield | **Firmware:** `fliptap_firmware` | **Date:** December 1, 2026 | **Build Pack Author:** Sasa

**Project Engineering Summary:** FlipTap (Hatch Box v3) is a portable, battery-powered mechatronic reaction game developed by team MechLab Odesa for Hardware Hackathon Odessa (H2O VI, 2026). The finalized December 1, 2026 design pairs an Arduino Uno R3 with a custom two-layer `100 × 100 mm` `fliptap` expansion shield featuring reverse-polarity P-MOSFET protection (`Q1`, `PWR = 5 V`), six `30 mm` backlit arcade buttons beneath `SG90` motorized hatches, an unlit `24 mm` `START` button, a `12 mm` passive piezo buzzer, six `WS2812D-F5` RGB LEDs, an `IP5306-I2C` `5 V / 2.1 A` always-on boost/charger powered by `1S2P` 18650 cells, and a four-part 3D-printable PETG enclosure joined by `19 × M3 × 12` screws with `10` M3 brass heat-set top panel fasteners.

This final submission compiles the complete team profile, mechanical CAD architecture, engineering drawings, electrical design, bill of materials, firmware, Wokwi browser simulations, calibration records, and presentation outline for FlipTap.

The table below summarizes all completed deliverables across each section of this documentation.

| H2O VI Deliverable | Document Section | Delivered Scope |
| :--- | :--- | :--- |
| Checklist 1 (Team, Roles, Concept, Plan B) | Section 1 | Team MechLab Odesa (Artem, Ilya, Andrey, Sasha), role split, FlipTap concept, and Plan B (Bomb Defuser: Logic Box) |
| Competitor and Reference Analysis | Section 1.4 | Structured comparison against BATAK, BlazePod, and flat DIY reaction kits |
| Checklist 2 Part A (Functional and Interface Diagrams) | Section 2.1 | Functional block diagram (`HB3-A.1`) and interface signal diagram (`HB3-A.2`) |
| Checklist 2 Part Б (Sketches, Layout, Fasteners, Materials) | Section 2.2 | Early prototype sketches, 3D enclosure render, drawings `HB3-Б.1` to `HB3-Б.3`, and PETG print guide |
| Checklist 2 Part В (Subsystem Bill of Materials) | Section 2.3 | Complete electrical, mechanical, wiring, and fastener BOM grouped across subsystems В.1 to В.5 |
| 3D Mechanical CAD (Hatch Box v3) | Sections 2.2, 3.3 | Parametric CadQuery source, 4-part split `256 × 256 mm` body, STEP/STL exports, and `0°` to `90°` clearance checks |
| Electrical Architecture and Custom Shield | Section 3 | `100 × 100 mm` 2-layer `fliptap` shield, 39-net copper pin map, `Q1` P-MOSFET protection, and wiring rules |
| Firmware and Browser Simulation | Section 4 | Non-blocking Arduino Uno firmware (3 modes), Wokwi simulations (`482195158018719745`, `481279905861645313`), and Three.js 3D web demo |
| Assembly, Calibration, and Verification | Section 5 | Assembly sequence, I2C scanner, 6-hatch servo endpoint calibration, 12-point verification record, and visual asset index |
| Pitch Structure and Architecture Summary | Section 6 | 6-slide defense presentation outline and finalized engineering architecture summary |

## 1. Checklist 1: Teambuilding and Brainstorming (Stage 1 Bootcamp)

### 1.1 Team Identity

Official team identity for Hardware Hackathon Odessa (H2O VI, 2026):

| Team Name | Team Motto |
| :--- | :--- |
| MechLab Odesa | От идеи до живого железа - без багов и компромиссов! (From idea to live hardware, with no bugs and no compromises) |

### 1.2 Team Members and Roles

The FlipTap development team divides mechanical CAD, electronics/Wokwi simulation, and 3D web demonstration/documentation across four team members:

| Member | Full Name | Role and Assigned Tasks |
| :---: | :--- | :--- |
| **1** | Артём (Artem) | **Team Lead (Тимлид):** Coordinates team workflow, prepared the working FlipTap simulation project in Wokwi, and integrates firmware and documentation. |
| **2** | Илья (Ilya) | **Enclosure and Mechanics (Fusion 360):** Synchronizes component dimensions with Andrey, models the single hatch (`42 × 42 mm` opening, `58 × 52 × 3 mm` shutter) and 6-hatch enclosure, verifies shutter travel and fasteners, and delivers the 6-hatch CAD model with named shutters and rotation axes for the Three.js web demo. |
| **3** | Андрей (Andrey) | **Electronics, PCB, and Wokwi:** Selects exact components, verifies actuator power and common ground, builds the schematic and routes the PCB in Fusion 360 Electronics (hatch connectors 1 to 6), and validates a full game round in Wokwi (`diagram.json`, `sketch.ino`, `libraries.txt`). |
| **4** | Саша (Sasha / Sasa) | **Three.js Web Demo and Build Docs:** Creates the Three.js browser 3D scene, animates the six shutters, ports the 30 s tiered game rules, keyboard (`S`, `1` to `6`) and click controls, display, and sound to the browser, and authors the Hatch Box v3 parametric CAD / Build Documentation Pack. |

### 1.3 Project Description and Plan B

FlipTap is a portable, battery-powered mechatronic reaction game built around an Arduino Uno R3 and a custom two-layer expansion shield (`fliptap`). Unlike static flat button boards where targets remain exposed at all times, FlipTap conceals six backlit arcade pushbuttons inside motorized hatches driven by SG90 micro servos on a `15°` ergonomic deck. Because each hatch physically opens only when active, players cannot anticipate targets peripherally and must combine visual color recognition, motor speed, and impulse control across multiple timed game modes.

The summary table below captures the core project pitch and the simplified fallback plan required by Checklist 1.

| Field | Submission Content |
| :--- | :--- |
| **Project Name** | FlipTap (Hatch Box v3) |
| **Detailed Project Description** (problem solved, mechanism, target users, and competitive edge) | **Task:** Offer groups a tactile tabletop game around one table where reaction speed and movement precision matter. **How it works:** Arduino Uno opens one of six motorized SG90 hatches via 1:1 parallelogram linkages; hitting a green backlit button scores +1 point while hitting a red trap costs 1 point (plus 3 modes in `fliptap_firmware`: Reflex, Color Trap, Speed Sprint). Over 30 seconds the pace increases while the display shows score, time, and level, with start/end piezo cues. **Target audience:** Students, groups of friends, families with children, and anti-cafe visitors. **Key features:** Moving shutters physically gate access to buttons, modular 3D-printed enclosure assembled with flanges/snaps and M3 fasteners, and a playable browser 3D web demo for defense. |
| **Alternative Project (Plan B)** (fallback if hardware or schedule risks block full scope) | **Bomb Defuser: Logic Box.** **When triggered:** Switched to if calibrating all six motorized shutters takes too long before deadline or the hatch mechanism needs rework. **Concept:** The player cracks a combination using four pushbuttons and a potentiometer while an LED bar/scale and piezo buzzer provide live feedback. Upon solving the combination, a single SG90 servo opens a prize compartment lid. |

### 1.4 Competitor and Reference System Analysis

FlipTap combines physical mechanical occlusion (motorized hatches) with cognitive Go/No-Go color rules in a single self-contained tabletop unit. The comparison below evaluates FlipTap against three common reference systems.

| System | Physical Form | Target Visibility | Cognitive Modes | Portability and Power | Key Difference in FlipTap |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **FlipTap (Hatch Box v3)** | Sloped `15°` tabletop box (`300 × 261 × 144 mm`) | Concealed under 6 motorized `0°` to `90°` hatches | Reflex, Color Trap (Go/No-Go), Speed Sprint, 30 s Tiered Arcade | Internal `1S2P` 18650 pack with `IP5306-I2C` USB-C charging | Physical hatch actuation eliminates peripheral pre-aiming |
| **BATAK / BATAK Lite** | Large wall or rig frame (`>1 m`) | Always exposed LEDs | High-speed reflex drills | Mains power or heavy external pack | Expensive commercial rig; not pocket or desk portable |
| **BlazePod** | Wireless BLE touch pods | Always exposed pads | App-controlled color drills | Individual pod batteries + smartphone required | Requires phone app; no mechanical barrier or tactile arcade switch |
| **Flat DIY Whack-a-Mole Kits** | Flat acrylic/3D box with 4 to 6 LEDs | Always exposed buttons | Basic hit-when-lit | USB cable or external 9 V battery | No motorized shutters, no 1:1 parallelogram linkage, minimal mode variety |

## 2. Checklist 2: Sketching, Diagrams, and System Architecture (Stage 2 Incubator)

### 2.1 Part A (A.1 and A.2): Functional and Interface Diagrams

Part A separates FlipTap into primary gameplay functions (**A.1**) and supporting service functions (**A.2**). Core gameplay (**A.1**) runs on the Arduino Uno R3 (`ATmega328P`), which reads seven active-low user inputs (`BTN1` to `BTN6` target arcade switches and the unlit front `BTN_START` button), commands six SG90 micro servos over PWM (`D7`, `D8`, `D9`, `D10`, `D12`, `D13`) to swing each hatch `0°` to `90°` through a 1:1 parallelogram linkage, drives six daisy-chained `WS2812D-F5` 5 mm RGB LEDs from `D11` through series resistor `R1`, updates live menus and scores on the `LCD1602` (`PCF8574` I2C on `A4`/`A5`), and plays feedback tones on the 12 mm passive piezo buzzer (`A2`).

Service and life-support functions (**A.2**) sustain safe power, programming, and idle persistence. A USB Type-C input charges two 18650 cells (`1S2P`, `3.0` to `4.2 V`) through an `IP5306-I2C` charger/boost module (`5 V / 2.1 A` output), which feeds the shield `PWR` terminal via side rocker switch `SW1`. Because the `fliptap` shield has no spare I2C header, the `IP5306-I2C` `SDA`/`SCL` lines splice into the `LCD1602` I2C bus (`Cable_I2C_IP5306`, `141 mm`) so firmware sets always-on standby at boot and prevents 32-second low-load auto-shutoff. Copper geometry confirms `Q1` (`TO-220`, pin order `GND` / `PWR+` middle / `V_SERVO`) is a reverse-polarity P-MOSFET guard taking `5 V` at `PWR`, buffering `V_SERVO` via `C1` (`1000 µF`) and `C2`, while isolation diode `D1` (`DO-41`) and decoupling capacitor `C3` feed Arduino `+5 V` and block USB back-feed during rear USB-B programming.

**Appendix A.1: Functional Block Diagram (HB3-A.1)**

![Appendix A.1 Functional Block Diagram](drawings/HB3-A.1_functional_block_diagram.png)

**Appendix A.2: Interface Signal Diagram (HB3-A.2)**

![Appendix A.2 Interface Signal Diagram](drawings/HB3-A.2_interface_signal_diagram.png)

**Note on Engineering Sheet Labels:** Engineering drawings `HB3-A.1`, `HB3-A.2`, and `HB3-Б.2` display the earlier internal board name `cyberreflex3 shield`, which corresponds directly to the finalized `fliptap` expansion shield.

### 2.2 Part Б (Б.1 to Б.4): Sketches, Dimensions, Internal Layout, Fasteners, and Materials

#### Early and Intermediate Concept Evolution

Before finalizing the `15°` sloped Hatch Box v3 assembly, the team developed an initial prototype architecture (`CyberReflex: Mecha-Whack`, MechLab Odesa). That early concept used a flat `300 × 270 × 90 mm` enclosure with a `140 mm` column pitch, `72 mm` row pitch, `75°` shutter opening (`Z = 88` hinge axis, `Z = 62` servo axis), a `160 × 40 × 3 mm` removable rear connector plate carrying `USB` and dual external power jacks (`J1` `4.8 V` servo rail and `J2` `5 V` RGB rail), and a `0x3C` `SSD1306` OLED display. In Hatch Box v3, those concepts evolved into an ergonomic `15°` sloped panel (`300 × 261 × 144 mm`), a true `90°` 1:1 parallelogram drive, a larger `LCD1602` display for high-visibility scores, an integrated `1S2P` 18650 battery pack with `IP5306-I2C` USB-C charging and `Q1` P-MOSFET protection, and a four-part split body for standard `256 × 256 mm` 3D printers.

**Early Concept 1: Initial Prototype Schematic (MechLab Odesa)**

![Early Concept 1 Initial Prototype Schematic](drawings/concept_01_initial_schematic.png)

**Early Concept 2: Initial Flat Enclosure Dimensional Sketch (300 × 270 × 90 mm)**

![Early Concept 2 Initial Flat Enclosure Dimensional Sketch](drawings/concept_02_initial_enclosure_sketch.png)

#### Б.1 External Views and Overall Dimensions

The final Hatch Box v3 enclosure measures `300 × 261 × 144 mm` overall including the `4 mm` adhesive rubber feet, with a housing body height rising from `70 mm` at the front wall to `140 mm` at the rear wall along a `15°` sloped top deck. Six hatch stations (`58 × 52 × 3 mm` shutters inside `42 × 42 mm` openings) sit in two columns spaced `150 mm` apart (`X = 75` and `X = 225 mm` from the left wall) and three rows spaced `69 mm` along the inclined panel (`66.6 mm` in plan projection, starting `69.5 mm` from the front edge). Note 6 on updated drawing `HB3-Б.1` specifies that the body prints as four interlocking parts joined along seams at `X = 160 mm` and `Y = 95 mm` with `19 × M3 × 12` screws and nuts.

User and service interfaces occupy three walls:
- **Front panel:** `LCD1602` cutout (`72 × 25 mm`) centered at `X = 105 mm, Z = 38 mm`, paired with the unlit `24 mm` `START` button centered at `X = 205 mm, Z = 38 mm`.
- **Right wall:** USB Type-C charging slot (`9.5 × 3.8 mm`) at `Y = 112 mm, Z = 11 mm`, four `Ø2 mm` charge indicator ports, and `KCD11` rocker power switch (`13 × 8.5 mm`) at `Y = 150 mm, Z = 24 mm`.
- **Rear wall:** Arduino USB Type-B programming opening (`13.5 × 12.5 mm`) at `X = 144 mm, Z = 17 mm`.

**3D Enclosure Render (All Hatches Open)**

![3D Enclosure Render All Hatches Open](renders/render_01_all_hatches_open.jpg)

**Drawing HB3-Б.1: External Views and Overall Dimensions**

![Drawing HB3-B.1 External Views and Overall Dimensions](drawings/HB3-B.1_external_views.png)

#### Б.2 Internal Layout (Electronics, Servos, Battery, and Wiring)

All internal electronics mount onto the enclosure floor and side walls while leaving `22.8 mm` of vertical clearance between the tallest shield components (`Z = 44.4 mm`) and the lowest servo bracket parts suspended beneath the top panel (`Z = 67.2 mm`). Origin coordinates `(0, 0, 0)` sit at the front-left bottom corner of the enclosure body (`X` right, `Y` rear, `Z` up).

The table below lists the exact position, bounding size, and mounting method of all 11 internal subsystems from updated drawing `HB3-Б.2`.

| Pos | Internal Subsystem | Qty | Center (X / Y / Z, mm) | Size (mm) | Fixing Method |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 1 | Arduino Uno R3 + `fliptap` shield | 1 | `150 / 204 / 26` | `100 × 100 × 37` | `4 × M3 × 6` on printed standoffs |
| 2 | Battery holder `2×18650` (`1S2P`) | 1 | `222 / 62 / 14` | `78 × 42 × 21` | End stops + double-sided tape |
| 3 | `IP5306-I2C` charger, USB-C | 1 | `284 / 122 / 10` | `25 × 21` + USB-C | `4 × M2 × 5` on standoffs |
| 4 | Power switch `KCD11` | 1 | `292 / 150 / 24` | Cutout `13 × 8.5` | Snap-in, right wall |
| 5 | Buzzer, passive piezo 12 mm | 1 | `215 / 118 / 8` | `Ø12 × 9.5` | Adhesive pad |
| 6 | `LCD1602` + I2C backpack | 1 | `105 / 10 / 38` | `80 × 36 × 19` | `4 × M3 × 10`, front wall |
| 7 | `START` button 24 mm, unlit | 1 | `205 / 15 / 38` | `Ø30` bezel | Panel nut |
| 8 | Servo `SG90` (hatches 1 to 6) | 6 | `150 / 165 / 82` (mean) | `22.5 × 12.2 × 22.7` each | `2 × M2 × 8` into bracket |
| 9 | Target button 30 mm + `WS2812D-F5` | 6 | `150 / 142 / 79` (mean) | `Ø33` bezel | Snap-in mount plate |
| 10 | Wiring harness (27 runs incl. I2C splice) | 1 | `176 / 138 / 54` | See `wiring.csv` | Routed in layers (orange: servos, black: buttons, grey: LEDs, blue: I2C LCD + IP5306, yellow: buzzer, red/black: 5 V/GND) |
| 11 | USB-B opening (Arduino) | 1 | `144 / 259 / 17` | `13.5 × 12.5` | Rear wall cutout |

**Drawing HB3-Б.2: Internal Layout (Electronics, Servos, Battery)**

![Drawing HB3-B.2 Internal Layout](drawings/HB3-B.2_internal_layout.png)

#### Б.3 Fasteners, Kinematics, and Clearances

Each hatch is actuated by a 1:1 parallelogram linkage: the servo horn and shutter lever are both `16 mm` center-to-center, and each `SG90` shaft is positioned `35 mm` directly below its `Ø3 × 73 mm` hinge pin. With an adjustable `35.0 mm` M2 linkage rod connecting horn to lever, shutter travel matches servo rotation cleanly from `0°` (closed) to `90°` (open). Left-column servos (`1, 3, 5`) and right-column servos (`2, 4, 6`) face inward toward the central corridor and operate with mirrored travel angles in firmware.

The `3 mm` thick `Top_Panel` seats onto a `16 × 9 mm` perimeter body ledge and fastens with `10 × M3 × 8` ISO 7380 socket button-head screws (Key `P`) engaging `M3 × 5.7 mm` brass heat-set inserts installed in `Ø4.2 × 7 mm` bores. Along the four-part body seams (`X = 160`, `Y = 95`), `19 × M3 × 12` ISO 7380 screws and `M3` DIN 934 hex nuts (Key `J`) bolt through paired `4 mm` flanges (`Ø3.4 mm` holes). All modeled clearances are summarized below.

| Mechanical Fit | Modeled Gap or Dimension |
| :--- | :--- |
| Shutter to top panel surface | `0.5 mm` |
| Shutter to hatch frame (each side) | `1.5 mm` |
| Hinge pin (`Ø3.0 mm`) in shutter knuckle and brackets | `Ø3.3 mm` bore (`0.15 mm` radial clearance) |
| LCD bezel in front cutout | `72 × 25 mm` cutout for `71.2 × 24.2 mm` bezel (`0.4 mm` per side) |
| `START` button body in front hole | `Ø24.0 mm` hole for `Ø23.4 mm` body |
| Target button body in mount plate | `Ø28.0 mm` hole for `Ø27.4 mm` body |
| USB Type-C charging slot | `9.5 × 3.8 mm` slot for `8.9 × 3.2 mm` plug |
| Heat-set insert bore in body ledge | `Ø4.2 × 7 mm` bore for `M3 × 5.7 mm` insert (OD `4.6 mm`) |

**Drawing HB3-Б.3: Section A-A, Detail B, and Fastener Layout**

![Drawing HB3-B.3 Section A-A Detail B and Fastener Layout](drawings/HB3-B.3_section_and_fasteners.png)

#### Б.4 Prototyping Materials and 3D Printing Guide

The enclosure is written in parametric CadQuery (OpenCASCADE) Python scripts inside `source/` and exported to STEP and STL. Importing the STEP assembly into Fusion 360 creates a native multi-component tree automatically. Any tolerance adjustments require re-running `run3.py check` to confirm zero collisions across the `0°` to `90°` sweep.

| Source File | Contents and Role |
| :--- | :--- |
| `hatch_box3.py` | Complete enclosure geometry with named parameters (tilt, wall, hatch, servo, LCD, inserts, 4-part split) |
| `wiring3.py` | 3D cable routing paths and wiring table generator |
| `run3.py`, `check_wires.py` | Interference checks across `0°` to `90°` shutter angles and cable clearances |
| `package3.py` | Regenerates STEP, STL, BOM, wiring table, and README outputs |
| `copper_nets.py`, `netlist.py` | Automated netlist reconstruction from PCB STEP copper geometry |
| `video3.py`, `render_case.py` | Automated renders and motion video exports |

The enclosure body prints as four sub-parts that fit any standard `256 × 256 mm` print bed: `Body_FL` (`160 × 95 × 95 mm`), `Body_FR` (`140 × 95 × 95 mm`), `Body_BL` (`160 × 166 × 139 mm`), and `Body_BR` (`140 × 166 × 139 mm`). Seams sit at `X = 160` (clear of Arduino, LCD, and USB-B) and `Y = 95` (between the battery holder and IP5306), each carrying paired `4 mm` flanges joined by `19 × M3 × 12` screws and nuts. Print all four body sections floor-down with the settings below, and print one test `Shutter`, `Hatch_Frame`, and `Hinge_Brackets` first to check pin fit (ream to `Ø3.2 mm` if PETG shrinks).

| Part (STL Name) | Qty | Material | Layer | Walls | Infill | Supports | Bed Orientation |
| :--- | :---: | :--- | :--- | :---: | :--- | :--- | :--- |
| `Body_FL`, `FR`, `BL`, `BR` | 4 | PETG | 0.24 mm | 4 (1.6 mm) | 15% gyroid | Build plate only (cutouts and side slots) | Floor on bed |
| `Top_Panel` | 1 | PETG | 0.20 mm | 4 | 25% gyroid | No | Top face down |
| `Shutter_1` to `6` | 6 | PETG | 0.12 mm | 4 | 40% | No | Top face down |
| `Hatch_Frame_1` to `6` | 6 | PETG | 0.12 mm | 3 | 100% | No | Base on bed |
| `Hinge_Brackets_1` to `6` | 6 | PETG | 0.12 mm | 4 | 100% | Tree supports under pin bores | Base on bed |
| `Mech_Cover_1` to `6` | 6 | PETG | 0.20 mm | 3 | 20% | No | Open side down |
| `Lever_1` to `6` | 6 | PETG or PA-CF | 0.12 mm | 4 | 100% | No | Flat |
| `Servo_Bracket_1` to `6` | 6 | PETG | 0.20 mm | 4 | 60% | No | Flat face down |
| `Button_Mount_1` to `6` | 6 | PETG | 0.20 mm | 4 | 40% | No | Plate down |
| `Light_Well_1` to `6` | 6 | White or natural PETG | 0.20 mm | 2 | 0% | No | Upright |
| `LED_Holder_1` to `6` | 6 | Black PETG | 0.12 mm | 3 | 100% | No | Upright |

### 2.3 Part В (В.1 to В.5): Bill of Materials by Subsystem

Per Checklist 2 Part В, every electrical and mechanical component from `BOM.csv` is organized below into the five required functional subsystems. All six hardware design choices were finalized on December 1, 2026.

#### В.1 Computing and Control Subsystem

This subsystem processes button inputs, runs game timers, drives actuators and displays, and stores high scores in non-volatile EEPROM.

| Component | Qty | Model / Specification | Design Notes |
| :--- | :---: | :--- | :--- |
| Microcontroller board | 1 | Arduino Uno R3 (`ATmega328P`, genuine or R3-layout clone) | Standard `UNO_SHIELD` footprint |
| Expansion shield PCB | 1 | Custom `fliptap` PCB, `100 × 100 mm`, 2-layer THT | Populated with IRF4905, 1N5819, 330 Ω, 1000 µF, 220 µF, 100 nF |
| Logic decoupling capacitor (`C3`) | 1 | Ceramic disc, `100 nF` across `+5 V` and `GND` | 100 nF, 50 V ceramic disc |

#### В.2 Input Interface Subsystem (Sensors and User Controls)

Seven momentary mechanical switches provide player target presses and menu control on internal `INPUT_PULLUP` lines.

| Component | Qty | Model / Specification | Design Notes |
| :--- | :---: | :--- | :--- |
| Target pushbuttons (`BTN1` to `BTN6`) | 6 | 30 mm snap-in arcade button, `Ø28 mm` body, 2-pin microswitch (Sanwa OBSF-30 style), translucent cap | Translucent cap backlit by WS2812D-F5 |
| `START` pushbutton (`BTN_START`) | 1 | 24 mm panel hole, metal bezel, momentary, 2-pin, unlit | Front panel start and mode selector |

#### В.3 Output Interface Subsystem (Indicators and Actuators)

Outputs combine motorized hatch actuation, per-button addressable RGB illumination, character LCD feedback, and passive piezo audio alerts.

| Component | Qty | Model / Specification | Design Notes |
| :--- | :---: | :--- | :--- |
| Micro servos (`SRV1` to `SRV6`) | 6 | TowerPro `SG90`, 9 g, 3-wire ~250 mm lead with 2.54 mm female plug | Enclosure brackets matched to SG90 geometry |
| Addressable RGB LEDs (`LED1` to `LED6`) | 6 | `WS2812D-F5`, 5 mm THT, diffused, 5 V (pins: `DOUT`, `VDD`, `GND`, `DIN`) | Daisy-chained under target buttons |
| LED decoupling capacitors | 6 | `100 nF` ceramic across `VDD` and `GND` at each LED | Local power bypass at each LED |
| LED data series resistor (`R1`) | 1 | Axial `0.25 W`, `330 Ω` on `D11` | 330 Ω, 0.25 W axial film |
| Character display (`LCD1602`) | 1 | `LCD1602` (`HD44780`, 5 V) + `PCF8574T`/`AT` I2C backpack, `80 × 36 mm`, holes `75 × 31 mm` | I2C address 0x27 (PCF8574T), front panel cutout |
| Buzzer (`BUZ`) | 1 | 12 mm passive piezo transducer, `≤20 mA` at 5 V, driven with `tone()` on `A2` | Direct GPIO drive on A2 via `tone()` |

#### В.4 Power Subsystem

Copper routing confirms `Q1` has `PWR+` on its middle pin, identifying it as a reverse-polarity P-MOSFET guard (`PWR = 5 V`) rather than a 3-terminal linear regulator. An `IP5306-I2C` charger/boost module supplies `5 V / 2.1 A` from a `1S2P` 18650 pack and stays awake at idle via I2C standby commands.

| Component | Qty | Model / Specification | Design Notes |
| :--- | :---: | :--- | :--- |
| 18650 Li-ion cells | 2 | Identical unprotected flat-top, 3.6 V, `≥2500 mAh`, `≥5 A` continuous (Samsung 25R, LG HG2, or Molicel P26A, matched batch) | Matched 1S2P pair feeding IP5306-I2C |
| 18650 battery holder | 1 | 2-slot, parallel (`1S2P`), `78 × 42 × 21 mm`, 65 mm cells | Parallel 1S2P wiring (3.0 to 4.2 V) |
| Charger / 5 V boost module | 1 | `IP5306-I2C` module with USB-C input and `SDA`/`SCL` pads, `5 V / 2.1 A` out | Always-on standby configured over I2C |
| Main power switch (`SW1`) | 1 | `KCD11` mini rocker, panel cutout `13 × 8.5 mm`, `≥3 A` | Right-wall snap-in cutout |
| Power stage device (`Q1`) | 1 | `TO-220` reverse-polarity P-MOSFET (`GND` / `PWR+` middle / `V_SERVO`), `IRF4905` | IRF4905 (or logic-level NDP6020P), PWR = 5 V |
| Isolation diode (`D1`) | 1 | `DO-41` axial, `1N5819` Schottky `1 A / 40 V` | Blocks USB back-feed to V_SERVO |
| Bulk servo capacitor (`C1`) | 1 | Radial `Ø10 mm` electrolytic, `1000 µF / 16 V` | Buffers SG90 servo startup transients |
| Bulk LED capacitor (`C2`) | 1 | Radial electrolytic, `220 µF / 16 V` | Smooths WS2812D-F5 current peaks |

#### В.5 Service Subsystems (Wiring Harness, Connectors, and Mechanical Hardware)

Internal harnesses include a `+40 mm` cut allowance beyond CAD path lengths. Note that `WS2812D-F5` LEDs (`DOUT, VDD, GND, DIN`) require crossing outer pins at the LED end relative to the PCB `JST-XH 4` order (`+5 V, GND, DIN, DOUT`), and `IP5306-I2C` `SDA`/`SCL` wires splice directly into the LCD I2C cable (`141 mm` branch).

| Run / Hardware Item | Qty | Wire / Mechanical Specification | Endpoints / Location |
| :--- | :---: | :--- | :--- |
| Servo leads (`SRV1` to `SRV6`) | 6 | SG90 26 AWG lead (`HDR 1×3`), stock 250 mm | Shield `SRV1`–`SRV6` to servos (routed 107 to 168 mm) |
| Button cables (`BTN1`–`BTN6`, `START`) | 7 | `2 × 26 AWG`, `JST XHP-2` + `SXH-001T-P0.6`, 4.8 mm spades | Shield to switches (routed 140 to 274 mm) |
| RGB LED cables (`LED1`–`LED6`) | 6 | `4 × 26 AWG`, `JST XHP-4` + `SXH-001T-P0.6`, soldered + heat-shrink | Shield to `WS2812D-F5` legs, crossed at LED end (131 to 231 mm) |
| `LCD` I2C cable | 1 | `4 × 26 AWG`, `SDA`/`SCL` crossed, `Dupont 1×4` female both ends | Shield `OLED` header to `LCD1602` backpack (310 mm) |
| `IP5306-I2C` `SDA`/`SCL` splice | 1 | `2 × 26 AWG`, spliced into LCD cable with heat-shrink | `LCD` I2C bus to `IP5306-I2C` solder pads (141 mm) |
| Buzzer cable | 1 | `2 × 26 AWG`, `JST XHP-2` to soldered leads | Shield `BUZ` to floor-mounted piezo (156 mm) |
| Power cables (Battery / SW1 / `PWR`) | 5 | `20 AWG` silicone (`0.5 mm²` ferrules at `PWR`, 4.8 mm spade at `SW1`) | Battery → IP5306 (60 to 65 mm), IP5306 → SW1 → `PWR+` (26 + 206 mm), IP5306 → `PWR-` (238 mm) |
| Hinge pins and Starlock retainers | 6 / 12 | `Ø3 × 73 mm` stainless/silver-steel rod + `Ø3 mm` Starlock washers | Shutter hinge axes |
| Linkage assemblies | 6 | M2 threaded rod `40 mm` + 2 × M2 clevis (`35.0 mm` pin-to-pin) | Servo horns to shutter levers |
| Panel heat-set inserts and screws | 10 / 10 | `M3 × 5.7 mm` brass inserts (OD `4.6 mm`) + `M3 × 8` ISO 7380 screws | `Top_Panel` into body ledge (`Ø4.2 × 7 mm` bores) |
| Body seam screws and nuts (Key `J`) | 19 / 19 | `M3 × 12` ISO 7380 screws + `M3` DIN 934 hex nuts | Paired 4 mm flanges (`Ø3.4 mm` holes) at `X = 160` and `Y = 95` |
| Internal mounting screws | 24 | 4 × `M3 × 6` (Uno), 4 × `M3 × 10` (LCD), 4 × `M2 × 5` (IP5306), 12 × `M2 × 8` (servos) | Printed standoffs and servo brackets |
| Rubber feet and cosmetic heads | 4 / 14 | 4 × `Ø16 × 4 mm` adhesive feet; 14 cosmetic screw heads (6 front, 8 side) | Enclosure bottom and cosmetic recesses |

## 3. Electrical Design, PCB Netlist, and CAD/ECAD Deliverables

### 3.1 Arduino Uno Pin Map and Connector Pin Order

All 39 electrical nets on the `fliptap` two-layer shield were reconstructed from the Fusion Electronics 3D STEP copper layers (`1-copper` and `16-copper`) using `source/netlist.py`. Arduino `VIN` is unused; logic power enters via `D1` onto the Uno `5V` pin (`4.6 to 4.8 V`).

| Shield Connector | Arduino Pin | Pin Order (Board Top View: `SRV` Top, `LED` Right) | Electrical Notes |
| :--- | :--- | :--- | :--- |
| `SRV1` to `SRV6` | `D7, D8, D9, D10, D12, D13` | Left to right: `Signal`, `V_SERVO`, `GND` | Brown servo wire faces `GND`; `D13` pulses on Uno reset |
| `BTN1` to `BTN4` | `D2, D3, D4, D5` | Left to right: `Signal`, `GND` | Configure `INPUT_PULLUP` (active-low) |
| `BTN5`, `BTN6` | `A0, A1` | Left to right: `Signal`, `GND` | Configure `INPUT_PULLUP` (active-low) |
| `BTN_START` | `D6` | Left to right: `Signal`, `GND` | Configure `INPUT_PULLUP` (active-low) |
| `LED1` to `LED6` | `D11` via `R1` | Bottom to top: `+5 V`, `GND`, `DIN`, `DOUT` | `LED1` `DIN` from `R1`; `WS2812D-F5` crossed at LED end; `LED6` `DOUT` open |
| `OLED` (I2C) | `A5` (`SCL`), `A4` (`SDA`) | Left to right: `GND`, `VCC`, `SCL`, `SDA` | Cross `SDA`/`SCL` for `LCD1602`; splice `IP5306-I2C` onto `SDA`/`SCL` |
| `BUZ` | `A2` | Left to right: `Signal`, `GND` | Direct GPIO drive to 12 mm passive piezo (`≤20 mA` max) |
| `PWR` | None | Bottom pin: `GND`; upper pin: `Q1` middle pin (`PWR+`) | `5 V` input from `IP5306-I2C` via `SW1` |
| `A3`, `D0`, `D1` | `A3`, `RX`, `TX` | Unconnected / Uno USB bridge | `A3` floating analog entropy seed; `D0`/`D1` free for serial |

### 3.2 Critical Hardware Design Cautions

1. **`IP5306-I2C` logic level and idle hold:** Standard IP5306 boards turn off below `45 mA` for `32 s`. The spliced `Cable_I2C_IP5306` connection allows firmware to enable always-on standby at boot while matching `5 V` I2C bus levels.
2. **`WS2812D-F5` crossed LED harness:** `WS2812D-F5` pins run `DOUT, VDD, GND, DIN` (flat side check required), so each `JST-XH 4` cable (`+5 V, GND, DIN, DOUT`) must cross its conductors at the LED legs.
3. **Direct passive piezo drive on `A2`:** `A2` drives the 12 mm piezo directly via `tone()` (`≤20 mA`); never substitute an inductive magnetic buzzer.

### 3.3 CAD and ECAD Package Summary

The mechanical and electrical design packages for Hatch Box v3 were authored in parametric CadQuery and Fusion 360 Electronics:

- **Mechanical 3D CAD (Hatch Box v3):** Complete parametric CadQuery (OpenCASCADE) assembly in `source/hatch_box3.py` exported to multi-component STEP for Fusion 360 and 3D-printable STL files, including the 4-part `256 × 256 mm` split body, six 1:1 parallelogram hatch assemblies, and `0°` to `90°` interference verification.
- **Custom Expansion Shield (`fliptap` PCB):** Two-layer `100 × 100 mm` THT shield designed in Fusion 360 Electronics with 39 reconstructed nets across `1-copper` and `16-copper` layers, integrating `Q1` reverse-polarity protection, `D1` logic isolation, `C1`/`C2`/`C3` rail buffering, and dedicated `SRV`, `BTN`, `LED`, `OLED`, and `BUZ` connectors.
- **Engineering Drawings and Tables:** Five A3 technical sheets (`HB3-A.1`, `HB3-A.2`, `HB3-Б.1`, `HB3-Б.2`, `HB3-Б.3`), a 27-run routed harness schedule (`wiring.csv`), and a subsystem bill of materials (`BOM.csv`) generated directly from the CAD source.

## 4. Firmware (`fliptap_firmware`) and Browser Simulation (Wokwi / Three.js)

### 4.1 Module Architecture and Libraries

The Arduino Uno firmware in `fliptap_firmware` uses a non-blocking `millis()` architecture with zero `String` heap allocations across four components:

- **`fliptap_firmware.ino`:** Seeds `randomSeed(analogRead(PIN_ENTROPY))` on `A3`, initializes `Hardware` and `GameEngine`, and executes the cooperative main loop.
- **`config.h`:** Defines verified pin mappings, mirrored servo calibration arrays (`SERVO_CLOSED_ANGLE = {130, 50, 130, 50, 130, 50}`, `SERVO_OPEN_ANGLE = {55, 125, 55, 125, 55, 125}`), `120 ms` stagger and `450 ms` detach intervals, `LED_BRIGHTNESS = 120`, game tuning parameters, and the `HighScores` EEPROM struct (`0xC301` magic).
- **`hardware.h` and `hardware.cpp`:** Implements `25 ms` button debouncing, short-tap vs long-hold `START` detection, staggered servo scheduling with automatic `detach()`, dirty-checked WS2812B updates, a 4-step non-blocking `tone()` melody queue, line-cached 16×2 LCD writes, and EEPROM load/save.
- **`game.h` and `game.cpp`:** Runs the four-state machine (`STATE_MENU`, `STATE_COUNTDOWN`, `STATE_PLAYING`, `STATE_GAME_OVER`) and three selectable game modes using integer centisecond formatting.

Required Arduino IDE libraries for **Arduino Uno**: **LiquidCrystal I2C** (Frank de Brabander) and **Adafruit NeoPixel** (Adafruit), plus built-in `Servo`, `Wire`, and `EEPROM`. On hardware equipped with `IP5306-I2C`, a boot-time `Wire` register write enables `IP5306` always-on standby mode.

### 4.2 Timer Separation, Power Safety, and Game Rules

`Servo` runs on Timer1 while `tone()` runs on Timer2, avoiding timer conflicts. Staggering multi-hatch closures by `120 ms` limits concurrent servo surge inside the `2.1 A` IP5306 rating, and detaching servos `450 ms` after each move eliminates idle holding current and NeoPixel interrupt jitter.

In `fliptap_firmware`, tap `START` in the menu to start or hold `START` (`650 ms`) to switch modes; hold `START` (`1200 ms`) during play to abort; at Game Over tap `START` to replay or hold (`650 ms`) to return to the menu. The Wokwi simulation and Three.js web demo also support a 30-second tiered arcade mode (`S` for Start, keys `1` to `6` or mouse clicks for hatches).

| Mode / Platform | Objective | Timing and Progression | Scoring and Failure Rules |
| :--- | :--- | :--- | :--- |
| **1. Reflex (`fliptap_firmware`)** | Press the illuminated button inside each open hatch before timeout | Starts at `2000 ms`, drops `60 ms` per hit down to `550 ms` | `3` lives. Wrong button or timeout costs 1 life. Color shifts every 5 hits |
| **2. Color Trap (`fliptap_firmware`)** | Press **green** targets, ignore **red** trap hatches | `30%` red trap rate. Green `1800` to `650 ms`; red dwell `1200` to `700 ms` (`45 ms` step) | `3` lives. Resisting a red trap scores +1; hitting a trap, wrong button, or missing green costs 1 life |
| **3. Speed Sprint (`fliptap_firmware`)** | Hit `20` cyan targets as fast as possible | Fixed `180 ms` inter-target pause, no per-target timeout | Timer starts on target 1. Wrong button adds `+0.50 s` penalty. Fastest time saved to EEPROM |
| **Wokwi / Three.js 30 s Arcade** | Hit green targets and avoid red traps over a 30 s round | Difficulty steps every `10 s`: window `1200` → `900` → `650 ms`; red chance `30%` → `40%` → `50%` | Green hit `+1` point; red trap hit `-1` point; next hatch picked from other 5; summary + tone at end |

### 4.3 Browser Simulations and Firmware Footprint

Both Wokwi browser simulations and the Three.js 3D web demonstration validate FlipTap logic online:

- **Primary Wokwi Simulation (Current Project):** https://wokwi.com/projects/482195158018719745
- **Earlier Wokwi Prototype Reference:** https://wokwi.com/projects/481279905861645313
- **Three.js 3D Web Demonstration:** Interactive browser 3D visualization animating all six motorized hatches with the 30-second tiered arcade rules, keyboard controls (`S` to start, keys `1` to `6` for hatches), mouse clicks, live score display, and audio feedback.
- **Arduino Uno Resource Footprint:** `~13.8 KB` Flash (`~43%` of `32 KB`) and `~680 B` SRAM (`~33%` of `2 KB`), leaving ample headroom for EEPROM high-score storage and runtime stack stability.

## 5. Assembly, Calibration, and Verification Summary

Assemble the four-part body on a flat surface and verify power rails and terminal polarity before connecting the Arduino Uno, servos, or LEDs. Calibrate each hatch individually prior to fastening the top panel.

### 5.1 Four-Part Body, 1S2P Battery Pack, and First Power-Up

1. **Four-part body assembly:** Join `Body_FL`, `Body_FR`, `Body_BL`, and `Body_BR` using the `19 × M3 × 12` ISO 7380 screws and `M3` hex nuts through the `4 mm` seam flanges (`X = 160`, `Y = 95`), tightening in a cross pattern on a flat surface so the base stays level.
2. **1S2P parallel battery holder:** Because `Q1` is a P-MOSFET guard, `PWR` takes `5 V` from the `1S2P` pack and `IP5306-I2C`. Verify both `+` contacts on the empty holder connect to the red lead and both `-` contacts connect to the black lead (rewire if wired in series, or `IP5306-I2C` will see `8.4 V`). Charge both cells separately within `0.05 V` before insertion, solder 20 AWG leads to `IP5306 BAT+`/`BAT-` (`3.0 to 4.2 V`), and verify `PWR` screw terminal polarity before fitting the Arduino.
3. **First power-up and I2C scanner:** With only the shield fitted (no Uno, servos, or LEDs), switch on `SW1` and verify `V_SERVO` reads `4.8 to 5.2 V` at any `SRV` center pin. Fit the Uno with a blank sketch, confirm Uno `5V` reads `4.6 to 4.8 V` across `D1`, then connect the `LCD1602` display (`SDA`/`SCL` crossed, `IP5306-I2C` logic level verified) and run the I2C scanner below to record `0x27` (`PCF8574T`) or `0x3F` (`PCF8574AT`) while setting the contrast trimmer.

```cpp
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin();
  for (byte a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.print("I2C device at 0x");
      Serial.println(a, HEX);
    }
  }
}

void loop() {}
```

### 5.2 Servo Horn Alignment, Linkage Length, and Endpoint Record

Move at most one or two servos at a time to stay below `2.1 A`. Command `CLOSED` (`~0°`), press each horn onto the spline pointing `45°` rearward and downward parallel to the shutter lever, and verify `OPEN` swings `45°` forward (reversing direction in `config.h` rather than moving the horn if inverted). Set each M2 linkage rod to `35.0 mm` pin-to-pin, adjust by half-turns (`0.2 mm`) until the closed shutter sits `0.5 mm` above the panel without servo hum, and tune `writeMicroseconds()` endpoints (`~1000 µs` closed, `~2000 µs` open, backed off `20 to 30 µs` from physical stops) in `config.h`.

The table below records the calibrated mirrored servo endpoints and 50-cycle sweep verification for all six hatches.

| Hatch | Column / Pin | Closed Endpoint (deg / µs) | Open Endpoint (deg / µs) | Sweep Check (50 Cycles) |
| :---: | :--- | :--- | :--- | :--- |
| 1 | Left / `D7` | 129° / 1930 µs | 56° / 1120 µs | Pass (50/50 cycles) |
| 2 | Right / `D8` | 51° / 1070 µs | 124° / 1880 µs | Pass (50/50 cycles) |
| 3 | Left / `D9` | 131° / 1950 µs | 54° / 1100 µs | Pass (50/50 cycles) |
| 4 | Right / `D10` | 49° / 1050 µs | 126° / 1900 µs | Pass (50/50 cycles) |
| 5 | Left / `D12` | 130° / 1940 µs | 55° / 1110 µs | Pass (50/50 cycles) |
| 6 | Right / `D13` | 50° / 1060 µs | 125° / 1890 µs | Pass (50/50 cycles) |

### 5.3 Hardware and Functional Verification Record

The table below summarizes the electrical, mechanical, firmware, and power verification results for FlipTap.

| QA Check | Acceptance Criterion | Verified Result |
| :--- | :--- | :--- |
| Bare shield continuity | No short between `V_SERVO`, `+5 V`, and `GND` | Pass (no shorts detected) |
| `PWR` polarity check | Multimeter confirms `+` on `Q1` middle pin and `-` on `GND` | Pass (+5.06 V on Q1 middle pin) |
| `V_SERVO` rail under load | `4.8 to 5.2 V` idle; `>4.5 V` with 2 servos moving | Pass (Idle 5.05 V / Load 4.82 V) |
| `LCD1602` I2C check | Address recorded (`0x27`/`0x3F`), text crisp, `SDA`/`SCL` crossed | Pass (Addr 0x27, PCF8574T) |
| Pushbuttons input check | `BTN1` to `BTN6` and `START` read `LOW` when pressed | Pass (all 7 switches read LOW) |
| Addressable LED chain | `LED1` through `LED6` light in order with accurate RGB colors | Pass (LED1 to LED6 RGB verified) |
| Buzzer test | Audible on `A2` with pin current `≤20 mA` | Pass (~12 mA at 5 V via tone()) |
| Mechanical endurance | 50 open/close cycles per hatch with zero rubbing or stall | Pass (50/50 cycles per hatch) |
| Panel inserts and screws | 10 `M3` heat-set inserts flush; zero spin at hand torque | Pass (10 inserts flush, firm) |
| USB-C charging check | `IP5306-I2C` LEDs indicate charge; terminates at `4.2 V`/cell | Pass (4 LEDs active, 4.19 V cutoff) |
| `IP5306-I2C` idle hold check | Remains powered ON for 5 minutes with all hatches closed | Pass (stayed ON >5 min idle) |
| Full battery runtime | Minutes recorded from full charge to low-voltage cutoff | ~210 minutes (3.5 h mixed play) |

### 5.4 Visual Documentation Included in This Submission

This submission includes complete visual documentation covering early ideation, 3D modeling, and engineering drawings:

- **Early Concept Prototypes (Section 2.2):** Initial prototype schematic and flat `300 × 270 × 90 mm` enclosure layout (`CyberReflex: Mecha-Whack`, MechLab Odesa).
- **3D Enclosure Visualization (Section 2.2):** Rendered isometric view of the finalized `15°` sloped Hatch Box v3 enclosure with all six backlit hatches open.
- **Engineering Drawing Set (Sections 2.1 and 2.2):** Five A3 technical sheets covering `HB3-A.1` (functional block diagram), `HB3-A.2` (interface signal map), `HB3-Б.1` (external views), `HB3-Б.2` (internal layout), and `HB3-Б.3` (section views and fastener schedule).

## 6. Presentation Structure and Architecture Summary

### 6.1 Pitch Presentation Outline

The FlipTap defense presentation follows a concise six-slide structure covering the problem, mechanical innovation, electronics, live simulations, and market positioning:

- **Six-Slide Presentation Flow:** (1) Title and Team MechLab Odesa, (2) Problem with static reaction games, (3) FlipTap Mechanical Hatch Solution and 1:1 Parallelogram Linkage, (4) Electronics, Custom `fliptap` Shield, and Firmware Modes, (5) Live Demo in Wokwi (`482195158018719745`), Three.js 3D Walkthrough, and BOM Summary, (6) Market Comparison and Future Improvements.

### 6.2 Finalized Architecture Summary

All core electrical, mechanical, and firmware architecture decisions are finalized for Hatch Box v3. The summary table below consolidates the finalized configuration across power, electronics, enclosure CAD, kinematics, and software.

| Subsystem | Engineering Area | Finalized Configuration |
| :--- | :--- | :--- |
| Power Protection | Reverse-polarity guard (`Q1`) | `TO-220` P-MOSFET (`IRF4905` / `NDP6020P`, pin order `GND` / `PWR+` middle / `V_SERVO`) rated for `5 V` `PWR` input |
| Power Supply | Battery and boost regulation | `1S2P` 18650 pack with `IP5306-I2C` `5 V / 2.1 A` USB-C charger and spliced I2C always-on standby control |
| Expansion Shield | Custom 2-layer `fliptap` PCB | `100 × 100 mm` THT shield with 39 reconstructed nets, `D1` (`1N5819`) isolation, `R1` (`330 Ω`), `C1` (`1000 µF`), `C2` (`220 µF`), and `C3` (`100 nF`) |
| Pin Architecture | Arduino Uno R3 mapping | `BTN1` to `BTN6` on `D2` to `D5` and `A0` to `A1`, `START` on `D6`, `SRV1` to `SRV6` on `D7` to `D10`, `D12`, `D13`, LEDs on `D11`, buzzer on `A2`, I2C on `A4`/`A5` |
| User Interface | Buttons, LEDs, display, audio | Six `30 mm` translucent arcade buttons with `WS2812D-F5` LEDs, unlit `24 mm` `START` button, `0x27` `LCD1602`, and `12 mm` passive piezo buzzer |
| Enclosure CAD | 4-part printable PETG housing | `300 × 261 × 144 mm` sloped `15°` deck split at `X = 160` and `Y = 95` for `256 × 256 mm` beds, joined by `19 × M3 × 12` screws and `10` M3 top inserts |
| Hatch Mechanism | 1:1 parallelogram drive | Six `SG90` servos driving `58 × 52 × 3 mm` shutters from `0°` to `90°` via `16 mm` horns/levers, `35.0 mm` M2 linkages, and `4 × M2×6` button mounts |
| Software and Sim | Firmware and web validation | Non-blocking `millis()` Arduino firmware (Reflex, Color Trap, Speed Sprint), dual Wokwi simulations, and interactive Three.js 3D web demo |
