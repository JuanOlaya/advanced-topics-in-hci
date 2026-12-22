<!-- COURSE GUIDE (READ-ONLY): Do not modify this file during student project work. -->
# Technical Stack

*(Course Guide — read-only; students do not need to edit this page.)*

This page summarizes the core tools and technical workflows used across the semester project. For strictly voluntary simulators and AI guidelines, see [Optional Tools & AI](optional-ai-tools.md).

## Core Course Tools

| Area | Tool | Purpose |
| :--- | :--- | :--- |
| Microcontroller | Arduino UNO, ESP32, or Raspberry Pi | Input reading, haptic actuator driving, and serial communication (powered with an external DC supply). |
| Visual / Interactive Experience | p5.js *(recommended for 2D)*, Processing, Unity 3D, or Three.js | Video game or interactive experience with mechanics, collisions, visuals, and communication with the haptic controller. p5.js is recommended for 2D because it runs online in the browser, embeds in your documentation, and connects directly via WebSerial (see course p5.js examples on [OpenProcessing](https://openprocessing.org/class/99387)). |
| 3D Modelling | [Autodesk Fusion](https://www.autodesk.com/products/fusion-360/overview) | Free BHT educational license for modeling two hollow halves with wall-connected M3 screw/insert supports and exporting `.stl` files for Bambu Studio / 3D printing. |
| 3D Printing (Slicing) | [Bambu Studio](https://bambulab.com/en/download/studio) | Preview `.stl` files, verify wall thickness and wall-connected screw/insert supports, generate printer supports automatically, and export the `.3mf` file sent to the Bambu 3D printer. |
| Electronics Schematic <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#fef3c7;color:#92400e;border:1px solid #fcd34d;vertical-align:middle;">optional</span> | [KiCad](https://www.kicad.org/) + [KiCanvas](https://kicanvas.org/) | Optional `.kicad_sch` wiring schematics inspected directly in the browser (custom PCB is not required, but welcome if needed). |
| Documentation & BOM | [GitBuilding](https://gitbuilding.io/) | Step-by-step hardware documentation and unified Bill of Materials published on GitHub Pages (or exported as a PDF for private submissions). |

---

## Course Technical Workflows

### Electronics, Power & Microcontroller Placement

- **External Power Supply:** Power the microcontroller and high-current actuators (servos, DC/stepper motors) using an external regulated DC power supply with a shared ground (`GND`) — no internal battery pack is required.
- **Microcontroller Placement (Recommended):** Especially when your controller is compact, keep the Arduino / ESP32 outside the 3D-printed housing (connected via a clean cable bundle) instead of squeezing the board inside. This reduces mechanical and wiring complexity and makes debugging easier.
- **KiCad & KiCanvas Schematic** <span style="display:inline-block;padding:1px 7px;margin-left:4px;font-size:0.78em;font-weight:600;border-radius:10px;background:#fef3c7;color:#92400e;border:1px solid #fcd34d;vertical-align:middle;">optional</span> — Creating a KiCad wiring schematic is optional this semester (a custom PCB is not required; breadboard and modular wiring are sufficient, though a PCB is welcome if needed). If you create one, store `.kicad_pro` and `.kicad_sch` in `electronics/`, export `electronics/schematic.pdf`, and inspect it in the browser via [KiCanvas](https://kicanvas.org/). Note that KiCad's Electrical Rules Check (ERC) only checks electrical connectivity (such as unconnected pins or shorted outputs) — it does not automatically warn you if your circuit design is missing a resistor, flyback diode, transistor/MOSFET, or decoupling capacitor.

### Serial Communication (Arduino UNO ↔ Visual Experience)

- **Course Reference Connection:** In this course, the serial port connection between Processing and Arduino (`115200 baud`, `processing.serial.*`) is demonstrated — see `firmware/arduino_uno_r4/starter_haptic_controller/starter_haptic_controller.ino` and `software/processing/haptic_host.pde`.
- **Self-Directed Alternatives:** Teams choosing p5.js (`software/p5js/`), Unity 3D (`software/unity/`), or Three.js (WebSerial / WebSocket) are welcome to explore and set up that connection independently.
- **Starter Serial Protocol (`vibrotactile_cues_manager.ino`, `115200 baud`):** The 71-cue vibrotactile starter sketch (`firmware/arduino_uno_r4/vibrotactile_cues_manager/vibrotactile_cues_manager.ino`, also used by the [Haptic Cues Player](demo-results.md#interactive-experience-video-game)) uses simple non-blocking commands without commas:

| Command | Meaning | Example |
| :--- | :--- | :--- |
| `<1–71>` or `V<1–71>` | Trigger one of the 71 vibrotactile cues (cancels and replaces the active cue; does not resume it) | `15` or `V15` |
| `0` | Stop motor immediately and print the cue menu | `0` |
| `I<25–100>` | Set global intensity scale in % (accessibility / XAG 110) | `I75` |
| `P<0–255>` | Hold raw PWM value for `MIN_PWM` calibration | `P60` |

*(For a minimal custom-command starter using `P,<intensity>,<ms>`, `S<angle>` on UNO R4, and `X`, see `firmware/arduino_uno_r4/starter_haptic_controller/starter_haptic_controller.ino`, `firmware/esp32/haptic_controller_esp32.ino`, `software/processing/haptic_host.pde`, and `software/p5js/sketch.js`.)*

### 3D Modelling & 3D Printing (Autodesk Fusion, Bambu Studio & GLASBOX)

- **Autodesk Fusion:** Provides a free educational license using your BHT Berlin email address. Model your housing split into two hollow halves (`Shell` / `Split Body`), include wall-connected screw and threaded insert supports for all internal components (especially servos, vibration motors, and sensors) and for joining the two halves (M3 is the standard; M2, M2.5, or M4 as needed for small servo flanges — avoid tape or hot glue), make supporting rings thick enough around the threaded inserts, and remember to leave a cable exit hole/opening for the wires going out to the external Arduino/ESP32. Do not model printer supports in CAD.
- **Bambu Studio Preview & `.3mf` Export:** Import your `.stl` into [Bambu Studio](https://bambulab.com/en/download/studio), select the target Bambu printer profile (`0.4 mm` nozzle, `PLA`, `0.20mm Standard`), open **Support** and tick **Enable support** (e.g., `tree(auto)`), click **Slice plate** to inspect wall thickness, wall-connected screw/insert supports, and estimated print time in **Preview**, and then click **Export plate sliced file** to export the `.3mf` file sent to the Bambu 3D printer.
- **GLASBOX Makerspace:** [GLASBOX](https://projekt.bht-berlin.de/zukunftstadt/glasbox) is open every Wednesday, 14:00–18:00, where the team can help you improve your 3D model and 3D print your prototype.
