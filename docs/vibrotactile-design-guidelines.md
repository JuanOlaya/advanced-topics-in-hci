<!-- COURSE GUIDE (READ-ONLY): Do not modify this file during student project work. -->
# Vibrotactile Design Guidelines

*(Course Guide — read-only; students do not need to edit this page.)*

Vibrotactile feedback is haptic feedback delivered through vibration, such as the vibration motors in phones and game controllers. Use these industry guidelines and the starter Arduino code to design vibration cues that are clear, expressive, and comfortable.

<style>
.cue-tag {
  display: inline-block;
  padding: 1px 8px;
  font-size: 0.76rem;
  font-weight: 600;
  line-height: 1.4;
  white-space: nowrap;
  vertical-align: middle;
  color: #ffffff;
}
.cue-ui       { background: #2563eb; }
.cue-impact   { background: #dc2626; }
.cue-feedback { background: #b45309; }
.cue-envelope { background: #047857; }
.cue-surface  { background: #7c3aed; }
.cue-access   { background: #475569; }
table td:last-child code {
  display: inline-block;
  min-width: 1.6em;
  text-align: center;
  padding: 0 5px;
  margin-right: 2px;
  background: #ffffff;
  border: 1px solid #475569;
  border-radius: 999px;
  font-size: 0.78em;
  font-weight: 600;
  color: #1e293b;
  line-height: 1.45;
  vertical-align: baseline;
}
</style>

## Core Principles

- **Transient vs. continuous:** Use short, crisp pulses for discrete events (clicks, collisions, confirmations) and continuous vibration for sustained sensations (engine, textures, resistance).
- **One pattern, one meaning:** Map each pattern to a single event so users learn what it communicates; do not reuse a pattern for unrelated events.
- **Restraint and contrast:** Use subtle feedback for frequent actions and keep the strongest effects for rare or critical moments. Leave short silences between effects so the skin can rest.
- **How the hand feels vibration:** Receptors deep in the skin (Pacinian corpuscles) detect vibration across the palm and fingers, so one motor per grip is usually enough.
- **Synchronize with visuals and sound:** Play haptics in time with the related visual or audio event.
- **Accessibility:** Let users turn haptics off and adjust their intensity, and never use haptics as the only channel for information.

## Guidelines by Company

| Company | Guideline | Key ideas |
| :--- | :--- | :--- |
| Apple | [Playing Haptics](https://developer.apple.com/design/human-interface-guidelines/playing-haptics), [Designing for games](https://developer.apple.com/design/human-interface-guidelines/designing-for-games) | Transient vs. continuous; success / warning / error; light / medium / heavy impacts; subtle haptics on touch down and up for game controls |
| Google | [Android Haptics Design Principles](https://developer.android.com/develop/ui/views/haptics/haptics-principles) | Clear, crisp, brief feedback; simple state changes (confirm / reject); avoid long, buzzy vibrations |
| Meta | [Haptics best practices](https://developers.meta.com/vr/design/haptics-best-practices/), [Designing Haptics](https://developers.meta.com/vr/documentation/unreal/unreal-haptics-design-guidelines/) | Intensity, rhythm, spatiality, and silence; extend perception or build realism; never haptics without a visual or audio cue |
| Microsoft | [Xbox Accessibility Guideline 110](https://learn.microsoft.com/en-us/xbox/accessibility/xbox-accessibility-guidelines/110) | Haptics on/off and adjustable intensity; haptics must not be the only channel for information |
| Razer | [Interhaptics — Haptic Design for Video Games](https://doc.wyvrn.com/docs/interhaptics-sdk/guides-and-tutorials/haptic-design-for-video-games/) | Effects for typical game events (weapons, vehicles, explosions, footsteps on different surfaces), often designed from the sound effect so haptics follow the audio |

- **More accessibility:** [Game Accessibility Guidelines — toggle / slider for any haptics](https://gameaccessibilityguidelines.com/include-toggle-slider-for-any-haptics/).
- **Haptic authoring tools (envelope / attack design):** [Meta Haptics Studio](https://developers.meta.com/vr/documentation/unity/haptics-studio/), [Razer / Interhaptics Haptic Composer](https://doc.wyvrn.com/docs/interhaptics-sdk/haptic-composer/), [Syntacts](https://www.syntacts.org/) (ADSR, open source), and [Macaron](https://hapticdesign.github.io/macaron/) (web editor).

## Vibrotactile Cues Manager (`vibrotactile_cues_manager.ino`)

### Quick Start & Serial Commands

- **Code & Interactive Player:** `firmware/arduino_uno_r4/vibrotactile_cues_manager/vibrotactile_cues_manager.ino` ([GitHub Gist](https://gist.github.com/JuanOlaya/19d38309abf783e5848dd28bf05e0185)). Preview all 71 cues with a live PWM waveform, loop mode, and intensity control in the [Haptic Cues Player](demo-results.md#interactive-experience-video-game) — with or without an Arduino (Android Chrome also triggers the phone's motor as an on/off approximation; source: `software/p5js/haptic_cues_player/`).
- **Wiring:** Vibration motor module on pin `9`, onboard LED on pin `13` for `+LED` cues — see the Starter Schematic (Arduino + Vibromotor) in [Electronics & Haptic Cues](electronics-software.md#wiring-circuit-documentation).
- **Serial Commands (`115200 baud`):** `1`–`71` (or `V1`–`V71`) triggers a cue (cancels and replaces the active one; does not resume it); `0` stops the motor and prints the menu; `I50` / `I75` / `I100` scales intensity (Xbox XAG 110); `P<0–255>` holds a raw PWM for calibration.

### How It Works (Architecture & ERM Hardware)

- **Non-Blocking Cue Engine:** Combines a finite state machine (FSM) with `millis()` (never `delay()`), data-driven `{pwm, durationMs, led}` waveform tables (the same principle as Android `VibrationEffect`, Apple `.ahap`, and Razer `.haps`), and a monophonic *last-trigger-wins* policy so new events respond immediately without queueing stale vibrations.
- **ERM Actuator Physics:** The Iduino Vibration Motor Module (TC-9520268) is an **Eccentric Rotating Mass (ERM)** motor — a small DC motor with an off-center weight whose rotation creates vibration. It has one control parameter (speed/voltage), so vibration frequency (~90–180 Hz) rises with strength and cannot be set separately (unlike wideband LRAs / voice coils in iPhone, Switch HD Rumble, PS5 DualSense, or VR controllers); rhythm, duration, and envelope carry the meaning.
- **PWM, Intensity & Motor Threshold (`MIN_PWM`):** **PWM** (*Pulse Width Modulation*, `0–255` on Arduino pin `D9`) is the electrical control signal (0–100% duty cycle) driving the motor, whereas **Intensity** (`50% / 75% / 100%`) is the perceptual strength multiplier (Xbox XAG 110). Because ERM motors typically stall below ~PWM `60` (~24% duty), non-zero outputs stay at or above `MIN_PWM` and Intensity scales only the active range above it. Calibrate for your motor by sending `P40`–`P80` and setting `MIN_PWM` to the lowest feelable value.

### The 71 Cues by Category

*(For per-cue descriptions, exact durations, PWM ranges, and details on the 56 step-table vs. 15 procedural/stochastic cues, see the [Vibrotactile Cues Reference](vibrotactile-cues-reference.md).)*

| Category | Design idea | Cues |
| :--- | :--- | :--- |
| <span class="cue-tag cue-ui">UI</span> | Brief, crisp pulses for frequent actions and discrete steps (Apple, Google) | `1` Click, `2` Double Click, `8` Tick-Tick Nav, `21` Press & Release, `22` Soft Detent, `23` Hard Stop, `24` Toggle, `25` Dial Ratchet, `58` Long Press, `59` Pick Up / Drop, `60` Scroll Inertia, `61` Slider Step |
| <span class="cue-tag cue-impact">Impacts</span> | Intensity and duration convey weight; strongest effects for rare events (Apple, Meta, Razer) | `14` Light, `16` Medium, `15` Heavy Impact, `26` Recoil, `27` Damage / Hit, `28` Bounce, `29` Shield Block, `30` Explosion, `31` Heavy Footstep, `67` Landing / Jump Thud, `70` Attention Tap / Knock |
| <span class="cue-tag cue-feedback">Game Feedback</span> | Distinct patterns for positive and negative outcomes, synced with the LED (Apple, Google) | `4` Success, `13` Warning, `5` Error, `32` Coin, `33` Level Up, `34` Unlock, `35` Combo, `36` Power Down, `18` Power-Up / Spin, `9` SOS, `50` Countdown / Low Health, `68` Reload / Click-Clack |
| <span class="cue-tag cue-envelope">Waves &amp; Forces</span> | Smooth amplitude changes and a short silence before a release (Apple, Google, Meta) | `6` Breathing, `7` Fade In / Out, `3` Heartbeat, `66` Tremor / Shiver, `17` Charge & Release, `19` Decay, `20` Double Swell, `37` Bow Draw, `38` Spring Snap, `39` Magnet Snap, `40` Overheat, `69` Drag |
| <span class="cue-tag cue-surface">Surfaces &amp; Textures</span> | Varying PWM and timing render surfaces and environments (Meta, Razer) | `10` Smooth Road, `11` Gravel, `12` Cobblestone, `64` Rumble Strip, `41` Engine Idle, `71` Engine Rev, `42` Raindrops, `43` Ice, `44` Water Ripple, `45` Sand, `62` Wind / Turbulence, `63` Snow Crunch, `65` Wooden Bridge |
| <span class="cue-tag cue-access">Guidance</span> | Rhythm and silence encode direction, distance, and urgency without looking (Meta, Microsoft) | `46` Proximity Far, `47` Proximity Near, `48` Turn Left, `49` Turn Right, `51` Slight Turn, `52` Sharp Turn, `53` On Course, `54` Wrong Way, `55` Arrived, `56` Obstacle / Stop, `57` U-Turn |

*(Tip: In the [Haptic Cues Player](demo-results.md#interactive-experience-video-game), compare `1` Click, `4` Success, `6` Breathing, and `11` Gravel Road to feel how timing and intensity shape perception. A single motor cannot show direction by location, so compare two time-based encodings: `48` / `49` code the side by pulse length (short-long vs. long-short), and `51` / `52` code the turn angle by the gap between two pulses.)*
