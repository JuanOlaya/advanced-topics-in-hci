<!-- COURSE GUIDE (READ-ONLY): Do not modify this file during student project work. -->
# Vibrotactile Cues Reference (All 71 Cues)

*(Course Guide — read-only companion to [Vibrotactile Design Guidelines](vibrotactile-design-guidelines.md). Try all 71 cues live in the [Haptic Cues Player](demo-results.md#interactive-experience-video-game) or upload `firmware/arduino_uno_r4/vibrotactile_cues_manager/vibrotactile_cues_manager.ino`.)*

## Step-Table vs. Procedural / Stochastic Cues

`vibrotactile_cues_manager.ino` uses two complementary engines (both non-blocking via `millis()`):

- **Step-Table Cues (56 cues):** Defined as compact arrays of `{pwm, durationMs, led}` keyframes (`PATTERN_CUES[]`). Exact, repeatable timing — ideal for UI clicks, impacts, notifications, envelopes, and guidance codes.
- **Procedural & Stochastic Cues (15 cues):** Computed on the fly inside `updateCue()` using mathematical waves (sine/ramp) or `random()` variations. Ideal for longer continuous envelopes, biofeedback, and organic physical textures that would be tedious to hardcode step-by-step.

### The 15 Procedural & Stochastic Cues

| ID | Cue Name | Category | Engine | Duration | PWM Range | How It Works |
| :-: | :--- | :--- | :--- | :---: | :---: | :--- |
| <span class="cue-id">6</span> | Breathing | Waves & Forces | Procedural | ~1.26 s | `60–255` | Single smooth sinusoidal breath cycle (calm biofeedback / idle wave). |
| <span class="cue-id">7</span> | Fade In / Out | Waves & Forces | Procedural | 1.95 s | `60–255` | Linear ramp up from MIN_PWM to full power and back down. |
| <span class="cue-id">66</span> | Tremor / Shiver | Waves & Forces | Procedural | ~1.26 s | `70–240` | Six rapid ~5 Hz sine cycles conveying shiver, cold, or nervous tremor. |
| <span class="cue-id">10</span> | Smooth Road | Surfaces & Textures | Procedural | 8.0 s | `120–140` | Steady, low-amplitude alternating buzz for smooth asphalt driving. |
| <span class="cue-id">11</span> | Gravel Road | Surfaces & Textures | Stochastic | ~4.5 s | `170–255` | Irregular randomized bursts and short gaps simulating loose gravel. |
| <span class="cue-id">12</span> | Cobblestone | Surfaces & Textures | Procedural | 3.8 s | `255 / 0` | Heavy periodic thumps with 120 ms gaps simulating cobblestone blocks. |
| <span class="cue-id">41</span> | Engine Idle | Surfaces & Textures | Procedural | 3.48 s | `65–85` | Very soft low-RPM vehicle throb right above MIN_PWM (pairs with #71 Engine Rev). |
| <span class="cue-id">42</span> | Raindrops | Surfaces & Textures | Stochastic | ~3.74 s | `120–175` | Sparse, light randomized taps separated by long pauses like raindrops. |
| <span class="cue-id">43</span> | Ice / Slippery | Surfaces & Textures | Procedural | 3.51 s | `90 / 155` | Ultra-light continuous glide with occasional micro-catch pulses for ice. |
| <span class="cue-id">44</span> | Water Ripple | Surfaces & Textures | Procedural | ~1.88 s | `75–155` | Two gentle, low-amplitude sine waves evoking water ripples. |
| <span class="cue-id">45</span> | Sand / Rough Grit | Surfaces & Textures | Stochastic | ~3.8 s | `125–195` | Continuous fine-grained random modulation without zero gaps for sand/grit. |
| <span class="cue-id">62</span> | Wind / Turbulence | Surfaces & Textures | Stochastic | 3.6 s | `70–200` | Smoothed random-walk gusts simulating wind or aerial turbulence. |
| <span class="cue-id">63</span> | Snow Crunch | Surfaces & Textures | Stochastic | ~2.85 s | `150–230` | Clusters of crisp micro-bursts separated by step pauses for crunching snow. |
| <span class="cue-id">64</span> | Rumble Strip | Surfaces & Textures | Procedural | 3.0 s | `255 / 0` | Fast, strong regular bumps simulating a highway rumble strip. |
| <span class="cue-id">65</span> | Wooden Bridge | Surfaces & Textures | Stochastic | ~3.84 s | `170–220` | Medium plank thumps with slightly uneven gaps like crossing a wooden bridge. |

---

## Complete 71-Cue Catalog

### UI (12 cues)

| ID | Cue Name | Engine | Duration | PWM Range | LED (D13) | Description |
| :-: | :--- | :--- | :---: | :---: | :---: | :--- |
| <span class="cue-id">1</span> | Click | Step table | 65 ms | `255` | — | Single crisp high-intensity selection click for UI taps or button presses. |
| <span class="cue-id">2</span> | Double Click | Step table | 210 ms | `255` | — | Two crisp clicks with an 80 ms gap for double-tap or secondary confirmation. |
| <span class="cue-id">8</span> | Tick-Tick Nav | Step table | 850 ms | `255` | — | Five evenly spaced ticks for menu scrolling or discrete navigation detents. |
| <span class="cue-id">21</span> | Press & Release | Step table | 260 ms | `140–230` | — | Asymmetric press-and-release feel: firmer press (230) followed by a lighter release (140). |
| <span class="cue-id">22</span> | Soft Detent | Step table | 50 ms | `130` | — | Low-intensity gentle detent for subtle UI hover or snap points. |
| <span class="cue-id">23</span> | Hard Stop / Limit | Step table | 175 ms | `160–255` | Yes | Strong mechanical boundary stop with a brief secondary bounce (+LED). |
| <span class="cue-id">24</span> | Toggle On / Off | Step table | 175 ms | `125–240` | Yes | Ascending two-step pulse indicating a switch/toggle state change (+LED). |
| <span class="cue-id">25</span> | Dial Ratchet | Step table | 375 ms | `170–220` | — | Four quick rising clicks mimicking a mechanical rotary dial or ratchet. |
| <span class="cue-id">58</span> | Long Press | Step table | 540 ms | `70–255` | — | Gradual build-up during hold ending in a crisp confirmation snap. |
| <span class="cue-id">59</span> | Pick Up / Drop | Step table | 480 ms | `130–240` | — | Light pick-up tap, 350 ms hold gap, and firmer drop-in-place thump. |
| <span class="cue-id">60</span> | Scroll Inertia | Step table | 880 ms | `160–200` | — | Six ticks with progressively widening gaps simulating decelerating scroll inertia. |
| <span class="cue-id">61</span> | Slider Step | Step table | 630 ms | `140–240` | — | Four soft ticks followed by a stronger major-mark tick on a slider. |

### Impacts (11 cues)

| ID | Cue Name | Engine | Duration | PWM Range | LED (D13) | Description |
| :-: | :--- | :--- | :---: | :---: | :---: | :--- |
| <span class="cue-id">14</span> | Light Impact | Step table | 55 ms | `155` | — | Brief low-intensity collision for light taps or minor contact. |
| <span class="cue-id">16</span> | Medium Impact | Step table | 80 ms | `205` | — | Balanced medium-intensity impact for standard collisions. |
| <span class="cue-id">15</span> | Heavy Impact | Step table | 130 ms | `255` | — | Strong, sustained impact pulse conveying heavy weight or hard collision. |
| <span class="cue-id">26</span> | Recoil / Shockwave | Step table | 270 ms | `60–255` | Yes | Instant peak punch followed by a short silence and decaying aftershock (+LED). |
| <span class="cue-id">27</span> | Damage / Hit | Step table | 295 ms | `130–255` | Yes | Harsh three-step asymmetrical hit for player damage (+LED). |
| <span class="cue-id">28</span> | Bounce / Ricochet | Step table | 480 ms | `95–240` | — | Four shrinking pulses with shortening gaps mimicking a bouncing object. |
| <span class="cue-id">29</span> | Shield Block | Step table | 260 ms | `90–255` | Yes | Sharp initial hit followed by sustained absorption for blocking with a shield (+LED). |
| <span class="cue-id">30</span> | Explosion Rumble | Step table | 715 ms | `60–255` | Yes | Long, heavy blast followed by a multi-step decaying rumble (+LED). |
| <span class="cue-id">31</span> | Heavy Footstep | Step table | 185 ms | `120–255` | — | Weighted three-stage thud mimicking a heavy footstep. |
| <span class="cue-id">67</span> | Landing / Jump Thud | Step table | 205 ms | `110–255` | Yes | Soft pre-contact, heavy landing thud, and brief settling rebound (+LED). |
| <span class="cue-id">70</span> | Attention Tap / Knock | Step table | 435 ms | `200` | Yes | Three polite, human-paced rhythmic knocks for presence or gentle attention (+LED). |

### Game Feedback (12 cues)

| ID | Cue Name | Engine | Duration | PWM Range | LED (D13) | Description |
| :-: | :--- | :--- | :---: | :---: | :---: | :--- |
| <span class="cue-id">4</span> | Success | Step table | 200 ms | `100–255` | — | Smooth 3-step rising pattern signaling positive completion or success. |
| <span class="cue-id">13</span> | Warning | Step table | 200 ms | `190` | Yes | Two medium cautionary pulses synced with the onboard LED (+LED). |
| <span class="cue-id">5</span> | Error | Step table | 270 ms | `255` | Yes | Three sharp, urgent error pulses synced with the onboard LED (+LED). |
| <span class="cue-id">32</span> | Coin / Pickup | Step table | 150 ms | `155–245` | Yes | Quick bright two-step ascending chime for picking up coins or collectibles (+LED). |
| <span class="cue-id">33</span> | Level Up / Fanfare | Step table | 435 ms | `120–255` | Yes | Four-step triumphant ascending fanfare ending in a held peak (+LED). |
| <span class="cue-id">34</span> | Unlock / Latch | Step table | 205 ms | `150–255` | Yes | Short pre-click, brief pause, and solid latching snap for unlocking (+LED). |
| <span class="cue-id">35</span> | Combo Streak | Step table | 375 ms | `140–255` | Yes | Four accelerating, rising pulses celebrating a combo streak (+LED). |
| <span class="cue-id">36</span> | Power Down / Fail | Step table | 400 ms | `95–230` | Yes | Three descending pulses conveying shutdown, failure, or power loss (+LED). |
| <span class="cue-id">18</span> | Power-Up / Spin | Step table | 665 ms | `110–255` | Yes | Six accelerating, rising pulses mimicking a power-up or spin-up (+LED). |
| <span class="cue-id">9</span> | SOS | Step table | 2.11 s | `255` | — | International Morse code SOS (... --- ...) for emergency or distress alerts. |
| <span class="cue-id">50</span> | Countdown / Low Health | Step table | 900 ms | `160–255` | Yes | Four rising pulses with shrinking pauses signaling countdown or low health (+LED). |
| <span class="cue-id">68</span> | Reload / Click-Clack | Step table | 370 ms | `150–255` | Yes | Three-stage ascending mechanical sequence with pauses for reloading or latching (+LED). |

### Waves & Forces (12 cues)

| ID | Cue Name | Engine | Duration | PWM Range | LED (D13) | Description |
| :-: | :--- | :--- | :---: | :---: | :---: | :--- |
| <span class="cue-id">6</span> | Breathing | Procedural | ~1.26 s | `60–255` | — | Single smooth sinusoidal breath cycle (calm biofeedback / idle wave). |
| <span class="cue-id">7</span> | Fade In / Out | Procedural | 1.95 s | `60–255` | — | Linear ramp up from MIN_PWM to full power and back down. |
| <span class="cue-id">3</span> | Heartbeat | Step table | 180 ms | `220–255` | — | Classic lub-dub double pulse mimicking a resting human heartbeat. |
| <span class="cue-id">66</span> | Tremor / Shiver | Procedural | ~1.26 s | `70–240` | — | Six rapid ~5 Hz sine cycles conveying shiver, cold, or nervous tremor. |
| <span class="cue-id">17</span> | Charge & Release | Step table | 590 ms | `70–255` | Yes | Five-step slow rise, brief silence for contrast, and crisp release thud (+LED). |
| <span class="cue-id">19</span> | Decay / Quick Fall | Step table | 450 ms | `60–255` | — | Six-step exponential decay from peak power down to motor threshold. |
| <span class="cue-id">20</span> | Double Swell | Step table | 830 ms | `60–255` | — | Dual smooth wave rising to a higher second crest before fading out. |
| <span class="cue-id">37</span> | Bow Tension / Draw | Step table | 740 ms | `85–255` | Yes | Stepped tension build with subtle high-end tremor like drawing a bowstring (+LED). |
| <span class="cue-id">38</span> | Spring Pull & Snap | Step table | 635 ms | `90–255` | Yes | Linear pull-back, short silence, sharp snap, and two damped rebounds (+LED). |
| <span class="cue-id">39</span> | Magnet Snap | Step table | 275 ms | `95–255` | Yes | Four accelerating rising steps mimicking magnetic attraction snapping shut (+LED). |
| <span class="cue-id">40</span> | Overheat / Overload | Step table | 475 ms | `150–255` | Yes | Oscillating, escalating pulses conveying overheating or system overload (+LED). |
| <span class="cue-id">69</span> | Drag | Step table | 525 ms | `110–195` | — | Uneven continuous resistance wave simulating pushing or dragging a heavy object. |

### Surfaces & Textures (13 cues)

| ID | Cue Name | Engine | Duration | PWM Range | LED (D13) | Description |
| :-: | :--- | :--- | :---: | :---: | :---: | :--- |
| <span class="cue-id">10</span> | Smooth Road | Procedural | 8.0 s | `120–140` | — | Steady, low-amplitude alternating buzz for smooth asphalt driving. |
| <span class="cue-id">11</span> | Gravel Road | Stochastic | ~4.5 s | `170–255` | — | Irregular randomized bursts and short gaps simulating loose gravel. |
| <span class="cue-id">12</span> | Cobblestone | Procedural | 3.8 s | `255 / 0` | — | Heavy periodic thumps with 120 ms gaps simulating cobblestone blocks. |
| <span class="cue-id">64</span> | Rumble Strip | Procedural | 3.0 s | `255 / 0` | — | Fast, strong regular bumps simulating a highway rumble strip. |
| <span class="cue-id">41</span> | Engine Idle | Procedural | 3.48 s | `65–85` | — | Very soft low-RPM vehicle throb right above MIN_PWM (pairs with #71 Engine Rev). |
| <span class="cue-id">71</span> | Engine Rev | Step table | 1.74 s | `85–255` | Yes | Smooth acceleration from #41 Engine Idle (85 PWM) to sustained high RPM and coast-down (+LED). |
| <span class="cue-id">42</span> | Raindrops | Stochastic | ~3.74 s | `120–175` | — | Sparse, light randomized taps separated by long pauses like raindrops. |
| <span class="cue-id">43</span> | Ice / Slippery | Procedural | 3.51 s | `90 / 155` | — | Ultra-light continuous glide with occasional micro-catch pulses for ice. |
| <span class="cue-id">44</span> | Water Ripple | Procedural | ~1.88 s | `75–155` | — | Two gentle, low-amplitude sine waves evoking water ripples. |
| <span class="cue-id">45</span> | Sand / Rough Grit | Stochastic | ~3.8 s | `125–195` | — | Continuous fine-grained random modulation without zero gaps for sand/grit. |
| <span class="cue-id">62</span> | Wind / Turbulence | Stochastic | 3.6 s | `70–200` | — | Smoothed random-walk gusts simulating wind or aerial turbulence. |
| <span class="cue-id">63</span> | Snow Crunch | Stochastic | ~2.85 s | `150–230` | — | Clusters of crisp micro-bursts separated by step pauses for crunching snow. |
| <span class="cue-id">65</span> | Wooden Bridge | Stochastic | ~3.84 s | `170–220` | — | Medium plank thumps with slightly uneven gaps like crossing a wooden bridge. |

### Guidance (11 cues)

| ID | Cue Name | Engine | Duration | PWM Range | LED (D13) | Description |
| :-: | :--- | :--- | :---: | :---: | :---: | :--- |
| <span class="cue-id">46</span> | Proximity: Far | Step table | 1.05 s | `140` | — | Three soft pulses with wide 420 ms pauses indicating a distant target. |
| <span class="cue-id">47</span> | Proximity: Near | Step table | 505 ms | `235` | Yes | Four strong rapid pulses with 95 ms pauses indicating close proximity (+LED). |
| <span class="cue-id">48</span> | Turn Left (Short-Long) | Step table | 375 ms | `210` | Yes | Time-coded direction cue: short pulse followed by long pulse (+LED) = turn left. |
| <span class="cue-id">49</span> | Turn Right (Long-Short) | Step table | 375 ms | `210` | Yes | Time-coded direction cue: long pulse (+LED) followed by short pulse = turn right. |
| <span class="cue-id">51</span> | Slight Turn (Short Gap) | Step table | 260 ms | `200` | — | NaviRadar-style angle cue: two pulses with a short 120 ms gap = slight turn. |
| <span class="cue-id">52</span> | Sharp Turn (Long Gap) | Step table | 590 ms | `200` | — | NaviRadar-style angle cue: two pulses with a long 450 ms gap = sharp turn. |
| <span class="cue-id">53</span> | On Course | Step table | 180 ms | `100` | — | Single gentle low-intensity pulse reassuring the user they are on course. |
| <span class="cue-id">54</span> | Wrong Way | Step table | 315 ms | `80–230` | Yes | Rapid high/low alternating buzz warning of wrong direction (+LED). |
| <span class="cue-id">55</span> | Arrived | Step table | 1.12 s | `60–220` | — | Three celebratory taps followed by a gentle fade-out signaling arrival. |
| <span class="cue-id">56</span> | Obstacle / Stop | Step table | 385 ms | `255` | Yes | Six ultra-fast maximum-intensity pulses demanding an immediate stop (+LED). |
| <span class="cue-id">57</span> | U-Turn | Step table | 990 ms | `220` | — | Three long, firm pulses instructing a full U-turn. |

*(All 71 cues support global intensity scaling `I50` / `I75` / `I100` above `MIN_PWM`, plus `V<1–71>` or `<1–71>` Serial commands at `115200 baud`.)*
