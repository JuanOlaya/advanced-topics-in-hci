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

## Haptic Cues Manager (`Haptic_Cues_Manager.ino`)

- **Code:** `firmware/arduino_uno_r4/Haptic_Cues_Manager/Haptic_Cues_Manager.ino` (also as a [GitHub Gist](https://gist.github.com/JuanOlaya/19d38309abf783e5848dd28bf05e0185)). It uses `millis()` instead of `delay()`, so the Arduino stays responsive while a cue plays.
- **Commands (Serial Monitor, `115200 baud`):** `1`–`70` starts a cue, immediately cancelling and replacing the active one (it does not resume afterward); `0` stops the motor and prints the menu; `I50` / `I75` / `I100` sets the intensity (Xbox Accessibility Guideline 110); `P<0-255>` holds a raw PWM for calibration.
- **Actuator:** The Iduino Vibration Motor Module (TC-9520268) is an ERM with one parameter, intensity (PWM 0–255). Its vibration frequency (about 90–180 Hz) follows the motor speed and cannot be set separately, so rhythm, duration, and envelope do the rest. Wideband actuators (voice coils, wideband LRAs) set intensity and frequency separately, as in the iPhone, Nintendo Switch (HD Rumble), PS5 DualSense, and modern VR controllers.
- **Motor threshold (`MIN_PWM`):** ERM motors usually stop spinning below about PWM 60 of 255 (about 24 % duty cycle), so non-zero outputs never go lower and the intensity scales only the range above it; curves keep their shape and cues never fade into silence. Tune `MIN_PWM` for your motor: send `P40`, `P50`, `P60`, `P70`, `P80` and use the lowest value you can still feel.
- **Wiring:** Vibration motor module on pin `9`, onboard LED on pin `13` for cues marked "+LED". See the Starter Schematic (Arduino + Vibromotor) in [Electronics & Haptic Cues](electronics-software.md#wiring-circuit-documentation).
- **Try it:** The [Haptic Cues Player](demo-results.md#interactive-experience-video-game) plays all 70 cues with a live PWM waveform, a loop mode, and intensity control, with or without an Arduino; on Android phones (Chrome), the phone's own motor also vibrates, as an on/off approximation (source: `software/p5js/haptic_cues_player/`).

### The 70 Cues by Category

| Category | Design idea | Cues |
| :--- | :--- | :--- |
| <span class="cue-tag cue-ui">UI</span> | Brief, crisp pulses for frequent actions and discrete steps (Apple, Google) | `1` Click, `2` Double Click, `8` Tick-Tick Nav, `21` Press & Release, `22` Soft Detent, `23` Hard Stop, `24` Toggle, `25` Dial Ratchet, `58` Long Press, `59` Pick Up / Drop, `60` Scroll Inertia, `61` Slider Step |
| <span class="cue-tag cue-impact">Impacts</span> | Intensity and duration convey weight; strongest effects for rare events (Apple, Meta, Razer) | `14` Light, `16` Medium, `15` Heavy Impact, `26` Recoil, `27` Damage / Hit, `28` Bounce, `29` Shield Block, `30` Explosion, `31` Heavy Footstep, `67` Landing / Jump Thud, `70` Attention Tap / Knock |
| <span class="cue-tag cue-feedback">Game Feedback</span> | Distinct patterns for positive and negative outcomes, synced with the LED (Apple, Google) | `4` Success, `13` Warning, `5` Error, `32` Coin, `33` Level Up, `34` Unlock, `35` Combo, `36` Power Down, `18` Power-Up / Spin, `9` SOS, `50` Countdown / Low Health, `68` Reload / Click-Clack |
| <span class="cue-tag cue-envelope">Waves &amp; Forces</span> | Smooth amplitude changes and a short silence before a release (Apple, Google, Meta) | `6` Breathing, `7` Fade In / Out, `3` Heartbeat, `66` Tremor / Shiver, `17` Charge & Release, `19` Decay, `20` Double Swell, `37` Bow Draw, `38` Spring Snap, `39` Magnet Snap, `40` Overheat, `69` Drag |
| <span class="cue-tag cue-surface">Surfaces &amp; Textures</span> | Varying PWM and timing render surfaces and environments (Meta, Razer) | `10` Smooth Road, `11` Gravel, `12` Cobblestone, `64` Rumble Strip, `41` Engine Idle, `42` Raindrops, `43` Ice, `44` Water Ripple, `45` Sand, `62` Wind / Turbulence, `63` Snow Crunch, `65` Wooden Bridge |
| <span class="cue-tag cue-access">Guidance</span> | Rhythm and silence encode direction, distance, and urgency without looking (Meta, Microsoft) | `46` Proximity Far, `47` Proximity Near, `48` Turn Left, `49` Turn Right, `51` Slight Turn, `52` Sharp Turn, `53` On Course, `54` Wrong Way, `55` Arrived, `56` Obstacle / Stop, `57` U-Turn |

*(Tip: In the Haptic Cues Player, compare `1` Click, `4` Success, `6` Breathing, and `11` Gravel Road to feel how timing and intensity shape perception. A single motor cannot show direction by location, so compare two time-based encodings: `48` / `49` code the side by pulse length (short-long vs. long-short), and `51` / `52` code the turn angle by the gap between two pulses.)*
