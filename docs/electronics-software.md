# Electronics & Haptic Cues

**Why:** Documenting the electronic components and the wiring helps you plan how to connect the circuit and spot inconsistencies (wrong pins, a missing ground, too little power for an actuator) before you build or debug it.

*(TODO: Template — document your electronic components in `docs/Parts.yaml`, wiring, Arduino code, visual/interactive experience, and haptic cue parameters. See [Technical Stack](technical-stack.md) for power, KiCad, Serial protocol, and Wokwi guidelines, and [Lab Components](lab-components.md) for available lab hardware.)*

## Electronic Components

GitBuilding aggregates the parts referenced below (defined in `docs/Parts.yaml`) into the unified [Bill of Materials](index_BOM.html). *(TODO: Replace or expand this starter example with your team's full hardware list — inputs, second haptic actuator, external DC power supply, drivers, etc. See [Bill of Materials: How It Is Built](repository-workflow.md#bill-of-materials-how-it-is-built).)*

- [Arduino UNO R4](Parts.yaml#Arduino_UNO_R4){Qty: 1, Cat: Electronics}
- [USB-C Data Cable](Parts.yaml#USB_C_Data_Cable){Qty: 1, Cat: Electronics}
- [Iduino Vibration Motor Module (TC-9520268)](Parts.yaml#Vibration_Motor_Iduino){Qty: 1, Cat: Electronics}
- [Jumper Wires (M-F)](Parts.yaml#Jumper_Wires_Kit){Qty: 3, Cat: Electronics}

## Wiring & Circuit Documentation

- **KiCad Schematic** <span style="display:inline-block;padding:1px 7px;margin-left:4px;font-size:0.78em;font-weight:600;border-radius:10px;background:#fef3c7;color:#92400e;border:1px solid #fcd34d;vertical-align:middle;">optional</span> — Starter Schematic (Arduino + Vibromotor): `electronics/haptic_controller.kicad_sch` ([Open fullscreen in KiCanvas](https://kicanvas.org/?github=https://github.com/JuanOlaya/advanced-topics-in-hci/blob/main/electronics/haptic_controller.kicad_sch)). *(TODO: Replace `electronics/haptic_controller.kicad_sch` with your team's schematic and optional `electronics/schematic.pdf`.)*

<script>try{localStorage.setItem("kc:prefs:theme",JSON.stringify({val:"kicad"}));}catch(e){}</script>
<script type="module" src="https://kicanvas.org/kicanvas/kicanvas.js"></script>
<div style="border:1px solid #cbd5e1;border-radius:8px;overflow:hidden;margin:12px 0 20px 0;background:#f5f4ef;">
  <kicanvas-embed src="electronics/haptic_controller.kicad_sch" theme="kicad" controls="basic" controlslist="nooverlay" style="display:block;width:100%;height:460px;"></kicanvas-embed>
</div>

- **Wiring Photo:** *(TODO: Add a clear top-down photo of your wired electronics — on a breadboard or directly connected with jumper wires — in `docs/images/` and embed it here.)*

## Haptic Cue Library

*(TODO: Replace the example rows with your implemented haptic cues and tuned parameters (see [Vibrotactile Design Guidelines](vibrotactile-design-guidelines.md) for industry guidelines and the 71 cues of `vibrotactile_cues_manager.ino`, and [Technical Stack](technical-stack.md) for the starter Serial protocol).)*

| Cue Name | Triggering Event | Actuator & Modality | Tuned Parameters (Intensity / Frequency / Angle / Duration) | Serial Command <span style="display:inline-block;padding:1px 7px;margin-left:4px;font-size:0.78em;font-weight:600;border-radius:10px;background:#fef3c7;color:#92400e;border:1px solid #fcd34d;vertical-align:middle;">optional</span> |
| :--- | :--- | :--- | :--- | :--- |
| *(TODO: example)* Wall impact (<span class="cue-id">15</span> Heavy Impact) | Player hits obstacle | Vibration motor — cutaneous <span class="output-tag">vibration</span> | 255/255 intensity, 130 ms pulse | `V15` |
| *(TODO: example)* Heavy lift | Picking up heavy object | MG90S micro servo — kinesthetic <span class="output-tag">shape</span> <span class="output-tag">motion</span> | Rotate lever to 45° while held | `S45` |

## Arduino Code & Visual Experience

- **Arduino Code:** *(TODO: Link to your Arduino / ESP32 code in `firmware/` (link path, e.g. `../firmware/arduino_uno_r4/starter_haptic_controller/starter_haptic_controller.ino`) and briefly describe the main loop and actuator control.)*
- **Visual / Interactive Experience:** *(TODO: State whether you use p5.js — recommended for 2D experiences because it runs online in the browser, embeds cleanly in your documentation, and connects directly to your haptic controller via WebSerial — Processing, Unity 3D, or Three.js; link to `software/`, and briefly explain how interactive events communicate with the microcontroller. Showcase screenshots and your playable web/p5.js embed in [Demo & Results](demo-results.md).)*
