/*
 * Haptic Cues Player — p5.js + WebSerial
 * Mirrors firmware/arduino_uno_r4/vibrotactile_cues_manager/vibrotactile_cues_manager.ino (115200 baud)
 * Works in Visual Preview Mode without hardware, or drives an Arduino UNO R4 directly via WebSerial.
 */

const CUE_GROUPS = [
  {
    tag: "ui",
    title: "UI",
    color: "#2563eb",
    cues: [
      { id: 1, name: "Click" },
      { id: 2, name: "Double Click" },
      { id: 8, name: "Tick-Tick Nav" },
      { id: 21, name: "Press & Release" },
      { id: 22, name: "Soft Detent" },
      { id: 23, name: "Hard Stop / Limit" },
      { id: 24, name: "Toggle On / Off" },
      { id: 25, name: "Dial Ratchet" },
      { id: 58, name: "Long Press" },
      { id: 59, name: "Pick Up / Drop" },
      { id: 60, name: "Scroll Inertia" },
      { id: 61, name: "Slider Step" }
    ]
  },
  {
    tag: "impact",
    title: "Impacts",
    color: "#dc2626",
    cues: [
      { id: 14, name: "Light Impact" },
      { id: 16, name: "Medium Impact" },
      { id: 15, name: "Heavy Impact" },
      { id: 26, name: "Recoil / Shockwave" },
      { id: 27, name: "Damage / Hit" },
      { id: 28, name: "Bounce / Ricochet" },
      { id: 29, name: "Shield Block" },
      { id: 30, name: "Explosion Rumble" },
      { id: 31, name: "Heavy Footstep" },
      { id: 67, name: "Landing / Jump Thud" },
      { id: 70, name: "Attention Tap / Knock" }
    ]
  },
  {
    tag: "feedback",
    title: "Game Feedback",
    color: "#d97706",
    cues: [
      { id: 4, name: "Success" },
      { id: 13, name: "Warning" },
      { id: 5, name: "Error" },
      { id: 32, name: "Coin / Pickup" },
      { id: 33, name: "Level Up / Fanfare" },
      { id: 34, name: "Unlock / Latch" },
      { id: 35, name: "Combo Streak" },
      { id: 36, name: "Power Down / Fail" },
      { id: 18, name: "Power-Up / Spin" },
      { id: 9, name: "SOS" },
      { id: 50, name: "Countdown / Low Health" },
      { id: 68, name: "Reload / Click-Clack" }
    ]
  },
  {
    tag: "envelope",
    title: "Waves & Forces",
    color: "#059669",
    cues: [
      { id: 6, name: "Breathing" },
      { id: 7, name: "Fade In / Out" },
      { id: 3, name: "Heartbeat" },
      { id: 66, name: "Tremor / Shiver" },
      { id: 17, name: "Charge & Release" },
      { id: 19, name: "Decay / Quick Fall" },
      { id: 20, name: "Double Swell" },
      { id: 37, name: "Bow Tension / Draw" },
      { id: 38, name: "Spring Pull & Snap" },
      { id: 39, name: "Magnet Snap" },
      { id: 40, name: "Overheat / Overload" },
      { id: 69, name: "Drag" }
    ]
  },
  {
    tag: "surface",
    title: "Surfaces & Textures",
    color: "#7c3aed",
    cues: [
      { id: 10, name: "Smooth Road" },
      { id: 11, name: "Gravel Road" },
      { id: 12, name: "Cobblestone" },
      { id: 64, name: "Rumble Strip" },
      { id: 41, name: "Engine Idle" },
      { id: 71, name: "Engine Rev" },
      { id: 42, name: "Raindrops" },
      { id: 43, name: "Ice / Slippery" },
      { id: 44, name: "Water Ripple" },
      { id: 45, name: "Sand / Rough Grit" },
      { id: 62, name: "Wind / Turbulence" },
      { id: 63, name: "Snow Crunch" },
      { id: 65, name: "Wooden Bridge" }
    ]
  },
  {
    tag: "access",
    title: "Guidance",
    color: "#475569",
    cues: [
      { id: 46, name: "Proximity: Far" },
      { id: 47, name: "Proximity: Near" },
      { id: 48, name: "Turn Left (Short-Long)" },
      { id: 49, name: "Turn Right (Long-Short)" },
      { id: 51, name: "Slight Turn (Short Gap)" },
      { id: 52, name: "Sharp Turn (Long Gap)" },
      { id: 53, name: "On Course" },
      { id: 54, name: "Wrong Way" },
      { id: 55, name: "Arrived" },
      { id: 56, name: "Obstacle / Stop" },
      { id: 57, name: "U-Turn" }
    ]
  }
];

// Exact step tables generated from vibrotactile_cues_manager.ino (pattern cues)
const STEP_TABLES = {
  1: [[255, 65, false]],
  2: [[255, 65, false], [0, 80, false], [255, 65, false]],
  3: [[255, 50, false], [0, 70, false], [220, 60, false]],
  4: [[100, 60, false], [180, 60, false], [255, 80, false]],
  5: [[255, 40, true], [0, 50, false], [255, 40, true], [0, 50, false], [255, 40, true], [0, 50, false]],
  8: [[255, 50, false], [0, 150, false], [255, 50, false], [0, 150, false], [255, 50, false], [0, 150, false], [255, 50, false], [0, 150, false], [255, 50, false]],
  9: [[255, 80, false], [0, 80, false], [255, 80, false], [0, 80, false], [255, 80, false], [0, 200, false], [255, 250, false], [0, 80, false], [255, 250, false], [0, 80, false], [255, 250, false], [0, 200, false], [255, 80, false], [0, 80, false], [255, 80, false], [0, 80, false], [255, 80, false]],
  13: [[190, 55, true], [0, 90, false], [190, 55, true]],
  14: [[155, 55, false]],
  15: [[255, 130, false]],
  16: [[205, 80, false]],
  17: [[70, 90, false], [100, 90, false], [135, 90, false], [175, 90, false], [215, 90, false], [0, 55, false], [255, 85, true]],
  18: [[110, 55, false], [0, 120, false], [140, 50, false], [0, 95, false], [175, 45, false], [0, 70, false], [210, 40, false], [0, 50, false], [240, 40, false], [0, 35, false], [255, 65, true]],
  19: [[255, 65, false], [205, 65, false], [160, 65, false], [120, 65, false], [85, 65, false], [60, 125, false]],
  20: [[60, 70, false], [130, 70, false], [205, 85, false], [135, 70, false], [70, 75, false], [145, 70, false], [225, 80, false], [255, 90, false], [175, 75, false], [95, 75, false], [60, 70, false]],
  21: [[230, 55, false], [0, 160, false], [140, 45, false]],
  22: [[130, 50, false]],
  23: [[255, 95, true], [0, 35, false], [160, 45, false]],
  24: [[125, 50, false], [0, 55, false], [240, 70, true]],
  25: [[170, 40, false], [0, 70, false], [185, 40, false], [0, 70, false], [200, 40, false], [0, 70, false], [220, 45, false]],
  26: [[255, 70, true], [0, 40, false], [175, 55, false], [115, 55, false], [60, 50, false]],
  27: [[255, 95, true], [0, 45, false], [210, 60, true], [0, 45, false], [130, 50, false]],
  28: [[240, 55, false], [0, 130, false], [180, 50, false], [0, 95, false], [130, 45, false], [0, 65, false], [95, 40, false]],
  29: [[255, 60, true], [180, 140, false], [90, 60, false]],
  30: [[255, 120, true], [0, 30, false], [235, 90, true], [190, 90, false], [150, 95, false], [110, 100, false], [75, 100, false], [60, 90, false]],
  31: [[170, 45, false], [255, 85, false], [120, 55, false]],
  32: [[155, 45, false], [0, 35, false], [245, 70, true]],
  33: [[120, 55, false], [0, 40, false], [165, 55, false], [0, 40, false], [210, 60, false], [0, 55, false], [255, 130, true]],
  34: [[150, 45, false], [0, 90, false], [255, 70, true]],
  35: [[140, 45, false], [0, 65, false], [180, 45, false], [0, 55, false], [220, 45, false], [0, 45, false], [255, 75, true]],
  36: [[230, 85, true], [0, 55, false], [160, 85, true], [0, 55, false], [95, 120, false]],
  37: [[85, 95, false], [115, 95, false], [150, 95, false], [190, 95, false], [225, 80, false], [195, 55, false], [240, 80, false], [205, 55, false], [255, 90, true]],
  38: [[90, 80, false], [130, 80, false], [175, 80, false], [220, 80, false], [0, 45, false], [255, 60, true], [0, 70, false], [140, 45, false], [0, 55, false], [90, 40, false]],
  39: [[95, 70, false], [140, 65, false], [195, 55, false], [255, 85, true]],
  40: [[150, 60, false], [210, 60, false], [165, 55, false], [230, 55, true], [180, 50, false], [255, 55, true], [190, 50, false], [255, 90, true]],
  46: [[140, 70, false], [0, 420, false], [140, 70, false], [0, 420, false], [140, 70, false]],
  47: [[235, 55, true], [0, 95, false], [235, 55, true], [0, 95, false], [235, 55, true], [0, 95, false], [235, 55, true]],
  48: [[210, 65, false], [0, 90, false], [210, 220, true]],
  49: [[210, 220, true], [0, 90, false], [210, 65, false]],
  50: [[160, 60, true], [0, 280, false], [185, 60, true], [0, 200, false], [215, 60, true], [0, 130, false], [255, 110, true]],
  51: [[200, 70, false], [0, 120, false], [200, 70, false]],
  52: [[200, 70, false], [0, 450, false], [200, 70, false]],
  53: [[100, 180, false]],
  54: [[230, 45, true], [80, 45, false], [230, 45, true], [80, 45, false], [230, 45, true], [80, 45, false], [230, 45, true]],
  55: [[220, 80, false], [0, 80, false], [220, 80, false], [0, 80, false], [220, 80, false], [0, 150, false], [180, 150, false], [120, 150, false], [70, 150, false], [60, 120, false]],
  56: [[255, 35, true], [0, 35, false], [255, 35, true], [0, 35, false], [255, 35, true], [0, 35, false], [255, 35, true], [0, 35, false], [255, 35, true], [0, 35, false], [255, 35, true]],
  57: [[220, 250, false], [0, 120, false], [220, 250, false], [0, 120, false], [220, 250, false]],
  58: [[70, 110, false], [90, 110, false], [110, 110, false], [130, 110, false], [0, 40, false], [255, 60, false]],
  59: [[130, 50, false], [0, 350, false], [240, 80, false]],
  60: [[200, 30, false], [0, 60, false], [200, 30, false], [0, 90, false], [190, 30, false], [0, 130, false], [180, 30, false], [0, 180, false], [170, 30, false], [0, 240, false], [160, 30, false]],
  61: [[140, 35, false], [0, 110, false], [140, 35, false], [0, 110, false], [140, 35, false], [0, 110, false], [140, 35, false], [0, 110, false], [240, 50, false]],
  67: [[110, 45, false], [255, 110, true], [130, 50, false]],
  68: [[150, 45, false], [0, 110, false], [190, 55, false], [0, 90, false], [255, 70, true]],
  69: [[110, 85, false], [165, 95, false], [130, 75, false], [195, 100, false], [145, 80, false], [115, 90, false]],
  70: [[200, 55, false], [0, 135, false], [200, 55, false], [0, 135, false], [200, 55, true]],
  71: [[85, 70, false], [110, 65, false], [135, 65, false], [165, 65, false], [195, 65, false], [225, 65, false], [245, 70, false], [255, 220, true], [242, 60, true], [255, 240, true], [242, 60, true], [255, 220, true], [230, 75, false], [195, 75, false], [160, 75, false], [125, 80, false], [95, 80, false], [85, 90, false]]
};

// Loop mode: rest (ms) before a cue repeats. Rhythmic and notification cues need a pause
// so each repetition reads as a distinct event (e.g., Heartbeat ~66 bpm); continuous
// envelopes and surface textures restart immediately for a seamless sensation.
const LOOP_GAP_MS = {
  1: 400, 2: 400, 8: 300, 21: 400, 22: 300, 23: 500, 24: 500, 25: 300,          // UI
  58: 600, 59: 600, 60: 500, 61: 400,
  14: 400, 16: 400, 15: 500, 26: 600, 27: 600, 28: 500, 29: 500, 30: 700, 31: 450, 67: 550, 70: 700, // Impacts
  4: 600, 13: 600, 5: 600, 32: 500, 33: 800, 34: 600, 35: 700, 36: 800, 18: 500, 68: 650, // Game Feedback
  6: 0, 7: 0, 66: 0, 17: 400, 19: 0, 20: 0, 37: 500, 38: 500, 39: 500, 40: 500, 69: 0, // Waves & Forces
  10: 0, 11: 0, 12: 0, 41: 0, 71: 450, 42: 0, 43: 0, 44: 0, 45: 0,              // Surfaces & Textures
  62: 0, 63: 0, 64: 0, 65: 0,
  3: 720, 9: 700, 46: 420, 47: 95, 48: 700, 49: 700, 50: 600,                    // Guidance
  51: 700, 52: 700, 53: 900, 54: 300, 55: 1000, 56: 150, 57: 700
};
let loopEnabled = false;
let loopTimer = null;
let lastCue = null; // { id, name, color } of the cue selected by the user

// --- WebSerial state ---
let serialPort = null;
let serialWriter = null;
const textEncoder = new TextEncoder();

// --- Web Audio API vibromotor synthesizer (ERM hum) ---
let soundEnabled = true;
let volumePct = 80;
let lastNonZeroVolume = 80;
let audioCtx = null;
let mainOsc = null;
let subOsc = null;
let gainNode = null;

function ensureAudio() {
  if (!soundEnabled || volumePct <= 0) return;
  const AudioContextClass = window.AudioContext || window.webkitAudioContext;
  if (!AudioContextClass) return;
  if (!audioCtx) {
    audioCtx = new AudioContextClass();
    gainNode = audioCtx.createGain();
    gainNode.gain.value = 0;

    mainOsc = audioCtx.createOscillator();
    mainOsc.type = "triangle";
    mainOsc.frequency.value = 140;

    subOsc = audioCtx.createOscillator();
    subOsc.type = "sine";
    subOsc.frequency.value = 70;

    const filter = audioCtx.createBiquadFilter();
    filter.type = "lowpass";
    filter.frequency.value = 650;

    const limiter = audioCtx.createDynamicsCompressor();
    limiter.threshold.value = -6;
    limiter.knee.value = 6;
    limiter.ratio.value = 12;
    limiter.attack.value = 0.003;
    limiter.release.value = 0.05;

    mainOsc.connect(filter);
    subOsc.connect(filter);
    filter.connect(gainNode);
    gainNode.connect(limiter);
    limiter.connect(audioCtx.destination);

    mainOsc.start();
    subOsc.start();
  }
  if (audioCtx.state === "suspended") {
    audioCtx.resume();
  }
}

// --- Phone vibration (Chrome on Android) ---------------------------------
// Turns on by itself on Android phones whose browser can vibrate, and plays
// the cue on the phone's own vibration motor while no Arduino is connected.
// That motor is only on or off, so PWM levels are approximated with pulses:
// the lower the level, the shorter the "on" part of each 45 ms period.
let phoneVibration = false;
let vibLevel = 0;      // 0 = off, 1-3 = pulsed, 4 = full
let vibRenewAt = 0;
const VIB_CHUNK_MS = 1000; // longest pattern sent at a time, renewed while the level holds
const VIB_ON_MS = [0, 12, 22, 32, 45]; // "on" time per 45 ms period for each level

function vibLevelFor(pwm) {
  if (pwm <= 0) return 0;
  if (pwm >= 230) return 4;
  return 1 + Math.min(2, Math.floor(((pwm - MIN_PWM) * 3) / (230 - MIN_PWM)));
}

function updatePhoneVibration(pwm) {
  if (!phoneVibration || serialPort) return; // with an Arduino, its motor vibrates
  const level = vibLevelFor(pwm);
  const now = millis();
  if (level === vibLevel && (level === 0 || now < vibRenewAt)) return;
  vibLevel = level;
  if (level === 0) {
    navigator.vibrate(0);
    return;
  }
  // Vibrate only until the current step ends: some phones ignore a cancel
  // (vibrate(0)) sent a few ms after a vibration starts, so a longer pattern
  // could keep the phone buzzing after the cue has finished.
  const stepLeft = stepStartMs + stepDurationMs - performance.now();
  const chunk = Math.round(Math.max(20, Math.min(VIB_CHUNK_MS, stepLeft + 10)));
  const on = VIB_ON_MS[level];
  const pattern = level === 4 ? [chunk] : [];
  for (let t = 0; level < 4 && t < chunk; t += 45) pattern.push(Math.min(on, chunk - t), 45 - on);
  navigator.vibrate(pattern);
  vibRenewAt = now + chunk - 15;
}

function canVibratePhone() {
  return (
    "vibrate" in navigator &&
    /Android/i.test(navigator.userAgent) &&
    window.matchMedia("(pointer: coarse)").matches
  );
}

function updateAudio(pwm) {
  if (!audioCtx || !gainNode || !mainOsc || !subOsc) return;
  const now = audioCtx.currentTime;
  if (!soundEnabled || volumePct <= 0 || pwm <= 0) {
    gainNode.gain.setTargetAtTime(0, now, 0.012);
    return;
  }
  const norm = pwm / 255;
  const volScale = Math.pow(volumePct / 100, 1.5);
  const targetGain = (0.11 + norm * 0.54) * volScale;
  const baseFreq = 115 + norm * 85;
  mainOsc.frequency.setTargetAtTime(baseFreq, now, 0.015);
  subOsc.frequency.setTargetAtTime(baseFreq * 0.5, now, 0.015);
  gainNode.gain.setTargetAtTime(targetGain, now, 0.012);
}

function syncVolumeUI() {
  const isOn = soundEnabled && volumePct > 0;
  const shownPct = isOn ? volumePct : 0;
  const btn = document.getElementById("sound-btn");
  const iconOn = document.getElementById("sound-icon-on");
  const iconOff = document.getElementById("sound-icon-off");
  const slider = document.getElementById("volume-slider");
  const label = document.getElementById("volume-value");
  if (btn) {
    btn.classList.toggle("active", isOn);
    btn.title = isOn ? `Sound feedback: ON (${shownPct}%)` : "Sound feedback: OFF";
    btn.setAttribute("aria-pressed", String(isOn));
  }
  if (iconOn && iconOff) {
    // SVG elements have no .hidden property: set the attribute itself
    iconOn.toggleAttribute("hidden", !isOn);
    iconOff.toggleAttribute("hidden", isOn);
  }
  if (slider) slider.value = String(shownPct);
  if (label) label.textContent = `${shownPct}%`;
}

function setVolume(pct) {
  volumePct = Math.max(0, Math.min(100, Math.round(pct)));
  if (volumePct > 0) {
    lastNonZeroVolume = volumePct;
    soundEnabled = true;
    ensureAudio();
  } else {
    soundEnabled = false;
  }
  syncVolumeUI();
  updateAudio(currentPwm);
}

function toggleSound() {
  if (soundEnabled && volumePct > 0) {
    soundEnabled = false;
    syncVolumeUI();
    updateAudio(0);
  } else {
    volumePct = lastNonZeroVolume > 0 ? lastNonZeroVolume : 80;
    soundEnabled = true;
    syncVolumeUI();
    ensureAudio();
    updateAudio(currentPwm);
  }
}

// --- Phones: keep the plot in view while the cue cards scroll under it ---
// Standalone page: follows the window scroll. Embedded in Demo & Results (an
// iframe as tall as the player): the parent page sends where the iframe's top
// is in its viewport ("hcp-viewport"), and the plot is shifted down to match.
let parentViewTop = null;

function updateStickyPlot() {
  const panel = document.querySelector(".canvas-panel");
  const groups = document.getElementById("cue-groups");
  if (!panel || !groups) return;
  panel.style.transform = "";
  if (window.innerWidth > 480) {
    panel.classList.remove("is-stuck");
    return;
  }
  const visibleTop = parentViewTop !== null ? -parentViewTop : window.scrollY;
  const naturalTop = panel.getBoundingClientRect().top + window.scrollY;
  const lastTop = groups.getBoundingClientRect().bottom + window.scrollY - panel.offsetHeight;
  const offset = Math.max(0, Math.min(visibleTop, lastTop) - naturalTop);
  if (offset > 0) panel.style.transform = `translateY(${offset}px)`;
  panel.classList.toggle("is-stuck", offset > 0);
}

window.addEventListener("scroll", updateStickyPlot, { passive: true });
window.addEventListener("resize", updateStickyPlot);
window.addEventListener("message", (e) => {
  if (e.source === window.parent && e.data && e.data.type === "hcp-viewport" && typeof e.data.top === "number") {
    parentViewTop = e.data.top;
    updateStickyPlot();
  }
});

function notifyParentHeight() {
  if (window.parent && window.parent !== window) {
    const appEl = document.querySelector(".app");
    const h = appEl ? Math.ceil(appEl.getBoundingClientRect().height) + 24 : document.body.scrollHeight;
    window.parent.postMessage({ type: "hcp-height", height: h }, "*");
  }
}

// --- Active cue simulation state (mirrors Arduino millis() engine) ---
let activeCue = 0;
let activeCueName = "None";
let activeColor = "#2870B8";
let stepIndex = 0;
let stepStartMs = 0;
let stepDurationMs = 0;
let rampVal = 0;
let rampDir = 1;
let currentPwm = 0;
let currentLed = false;

// Waveform history buffer for p5.js oscilloscope
const HISTORY_LEN = 220;
const pwmHistory = new Array(HISTORY_LEN).fill(0);

// --- DOM setup ---
function buildCueButtons() {
  const container = document.getElementById("cue-groups");
  const allButtons = [];

  CUE_GROUPS.forEach((group) => {
    const card = document.createElement("div");
    card.className = "group-card";
    card.style.setProperty("--cat-color", group.color);

    const hdr = document.createElement("div");
    hdr.className = "group-hdr";
    hdr.innerHTML = `<span class="cue-tag">${group.title}</span>`;
    card.appendChild(hdr);

    const btnWrap = document.createElement("div");
    btnWrap.className = "cue-buttons";

    group.cues.forEach((cue) => {
      const btn = document.createElement("button");
      btn.type = "button";
      btn.className = "cue-btn";
      btn.dataset.cueId = String(cue.id);
      btn.innerHTML = `<span class="cue-num">${cue.id}</span><span>${cue.name}</span>`;
      btn.addEventListener("click", () => triggerCue(cue.id, cue.name, group.color));
      btnWrap.appendChild(btn);
      allButtons.push(btn);
    });

    card.appendChild(btnWrap);
    container.appendChild(card);
  });

  document.querySelectorAll(".seg-btn[data-pct]").forEach((b) => {
    b.addEventListener("click", () => setIntensity(Number(b.dataset.pct)));
  });

  // Embedded in a page: the parent page scrolls, not the player
  if (window.self !== window.top) document.body.classList.add("embedded");

  // Phone vibration: automatic on Android phones (Chrome)
  phoneVibration = canVibratePhone();

  if (!("serial" in navigator)) {
    document.getElementById("browser-note").hidden = false;
    const connectBtn = document.getElementById("connect-btn");
    connectBtn.disabled = true;
    connectBtn.style.opacity = "0.55";
    connectBtn.style.cursor = "not-allowed";
  }

  document.getElementById("sound-btn").addEventListener("click", toggleSound);
  document.getElementById("volume-slider").addEventListener("input", (e) => setVolume(Number(e.target.value)));
  syncVolumeUI();
  document.getElementById("connect-btn").addEventListener("click", toggleSerialConnection);
  document.getElementById("action-btn").addEventListener("click", onActionButton);

  const appEl = document.querySelector(".app");
  if (appEl && typeof ResizeObserver !== "undefined") {
    new ResizeObserver(() => notifyParentHeight()).observe(appEl);
  }
  setTimeout(notifyParentHeight, 50);
  setTimeout(notifyParentHeight, 300);
}

function highlightButton(cueId) {
  document.querySelectorAll(".cue-btn").forEach((btn) => {
    btn.classList.toggle("active", Number(btn.dataset.cueId) === cueId);
  });
}

// Approximate or exact durations (ms) for procedural cues; pattern cues are summed automatically.
const PROCEDURAL_DURATION_MS = {
  6: [1260, true],  7: [1950, false], 10: [8000, false], 11: [4500, true], 12: [3800, false],
  41: [3480, false], 42: [3740, true], 43: [3510, false], 44: [1880, true], 45: [3800, true],
  62: [3600, false], 63: [2850, true], 64: [3000, false], 65: [3840, true], 66: [1260, true]
};

function formatCueDuration(id) {
  if (!id) return "—";
  let ms = 0;
  let approx = false;
  if (STEP_TABLES[id]) {
    ms = STEP_TABLES[id].reduce((sum, s) => sum + s[1], 0);
  } else if (PROCEDURAL_DURATION_MS[id]) {
    [ms, approx] = PROCEDURAL_DURATION_MS[id];
  } else {
    return "—";
  }
  const prefix = approx ? "~" : "";
  return ms < 1000 ? `${prefix}${ms} ms` : `${prefix}${(ms / 1000).toFixed(2).replace(/0$/, "")} s`;
}

function updateTelemetry() {
  const pct = Math.round((currentPwm / 255) * 100);
  document.getElementById("active-cue-label").textContent = activeCue ? `[${activeCue}] ${activeCueName}` : "None";
  document.getElementById("pwm-label").textContent = `${String(currentPwm).padStart(3)} / 255 (${String(pct).padStart(3)}%)`; // fixed width
  const durEl = document.getElementById("duration-label");
  if (durEl) durEl.textContent = formatCueDuration(activeCue);
  document.getElementById("led-dot").classList.toggle("on", currentLed);
  updateActionButton();
}

// One button for Loop and Stop: shows "Loop" while nothing is playing,
// and "Stop" while a cue is playing or Loop is on.
let actionBusy = null;
function updateActionButton() {
  const busy = activeCue !== 0 || loopEnabled || loopTimer !== null;
  if (busy === actionBusy) return;
  actionBusy = busy;
  const btn = document.getElementById("action-btn");
  btn.classList.toggle("btn-stop", busy);
  btn.classList.toggle("btn-loop", !busy);
  btn.innerHTML = busy ? "&#9632; Stop" : "&#8635; Loop";
  btn.title = busy
    ? (loopEnabled ? "Stop: end the loop" : "Stop: end the current cue")
    : "Loop: repeat the next cue until Stop";
}

function onActionButton() {
  if (actionBusy) {
    loopEnabled = false;
    stopCue(true);
  } else {
    loopEnabled = true;
    if (lastCue) triggerCue(lastCue.id, lastCue.name, lastCue.color);
  }
  actionBusy = null; // refresh label/title
  updateActionButton();
}

// --- WebSerial connection ---
async function toggleSerialConnection() {
  const btn = document.getElementById("connect-btn");
  const badge = document.getElementById("status-badge");
  const statusText = document.getElementById("status-text");

  if (serialPort) {
    try {
      if (serialWriter) {
        await sendSerial("0\n");
        serialWriter.releaseLock();
      }
      await serialPort.close();
    } catch (err) {
      console.warn("Serial disconnect warning:", err);
    }
    serialPort = null;
    serialWriter = null;
    btn.textContent = "Connect Arduino";
    btn.classList.remove("connected");
    statusText.textContent = "Visual Preview Mode";
    badge.className = "status-pill status-preview";
    badge.hidden = true; // the badge only shows while an Arduino is connected
    return;
  }

  try {
    serialPort = await navigator.serial.requestPort();
    await serialPort.open({ baudRate: 115200 });
    serialWriter = serialPort.writable.getWriter();
    await sendSerial(`I${intensityPct}\n`);

    btn.textContent = "Disconnect";
    btn.classList.add("connected");
    statusText.textContent = "Arduino Connected (115200 baud)";
    badge.className = "status-pill status-connected";
    badge.hidden = false;
  } catch (err) {
    serialPort = null;
    serialWriter = null;
    if (err.name !== "NotFoundError") {
      console.error("WebSerial error:", err);
      alert("Could not connect to Arduino: " + err.message);
    }
  }
}

async function sendSerial(cmd) {
  if (!serialWriter) return;
  try {
    await serialWriter.write(textEncoder.encode(cmd));
  } catch (err) {
    console.error("Serial write error:", err);
  }
}

// --- Intensity (Microsoft XAG 110): mirrors I<pct> in vibrotactile_cues_manager.ino ---
let intensityPct = 100;
let rawPwm = 0;
// The ERM motor has one parameter, intensity (PWM 0-255): it sets the speed,
// and the vibration frequency follows the speed (it cannot be set on its own).
// Lowest PWM at which an ERM motor keeps spinning (MIN_PWM in the .ino):
// non-zero outputs never go below it, and intensity scales only the range
// above it, so cues never fade into silence and curves keep their shape.
const MIN_PWM = 60;
function scalePwm(raw) {
  if (raw === 0) return 0;
  if (raw <= MIN_PWM) return MIN_PWM;
  return MIN_PWM + Math.floor(((raw - MIN_PWM) * intensityPct) / 100);
}
function setPwm(raw) {
  rawPwm = raw;
  currentPwm = scalePwm(raw);
}
function setIntensity(pct) {
  intensityPct = pct;
  currentPwm = scalePwm(rawPwm);
  document.querySelectorAll(".seg-btn[data-pct]").forEach((b) => {
    b.setAttribute("aria-pressed", String(Number(b.dataset.pct) === pct));
  });
  sendSerial(`I${pct}\n`);
  updateTelemetry();
}
// Arduino random(min, max): max is exclusive
function rnd(min, max) {
  return Math.floor(min + Math.random() * (max - min));
}

// Procedural cues (same parameters as updateCue() in vibrotactile_cues_manager.ino).
// start() sets the first output; step(now) returns false when the cue ends.
let waveT = 0;
let windVal = 0;    // Wind / Turbulence: current level
let windTarget = 0; // Wind / Turbulence: level it drifts toward
function sineStep(now, ms, inc, end, base, amp) {
  waveT += inc * Math.max(1, Math.floor((now - stepStartMs) / ms));
  if (waveT >= end) return false;
  setPwm(base + Math.trunc(amp * Math.sin(waveT)));
  return true;
}
function countedStep(limit, even, odd) {
  stepIndex++;
  if (stepIndex >= limit) return false;
  const [pwm, dur] = stepIndex % 2 === 0 ? even() : odd();
  setPwm(pwm);
  stepDurationMs = dur;
  return true;
}
const PROCEDURAL = {
  6:  { start: () => { waveT = 0; stepDurationMs = 10; setPwm(160); },
        step: (now) => sineStep(now, 10, 0.05, 2 * Math.PI, 160, 95) },
  7:  { start: () => { rampVal = MIN_PWM; rampDir = 1; stepDurationMs = 5; setPwm(MIN_PWM); },
        step: (now) => {
          const n = Math.max(1, Math.floor((now - stepStartMs) / 5));
          for (let i = 0; i < n; i++) {
            rampVal += rampDir;
            if (rampVal >= 255) { rampVal = 255; rampDir = -1; }
            else if (rampVal <= MIN_PWM && rampDir === -1) return false;
          }
          setPwm(rampVal);
          return true;
        } },
  10: { start: () => { setPwm(140); stepDurationMs = 40; },
        step: () => countedStep(200, () => [140, 40], () => [120, 40]) },
  11: { start: () => { setPwm(rnd(170, 256)); stepDurationMs = rnd(20, 50); },
        step: () => countedStep(120, () => [rnd(170, 256), rnd(20, 50)], () => [0, rnd(20, 60)]) },
  12: { start: () => { setPwm(255); stepDurationMs = 70; },
        step: () => countedStep(40, () => [255, 70], () => [0, 120]) },
  41: { start: () => { setPwm(85); stepDurationMs = 80; },
        step: () => countedStep(48, () => [85, 80], () => [65, 65]) },
  42: { start: () => { setPwm(rnd(120, 176)); stepDurationMs = rnd(40, 56); },
        step: () => countedStep(36, () => [rnd(120, 176), rnd(40, 56)], () => [0, rnd(110, 211)]) },
  43: { start: () => { setPwm(90); stepDurationMs = 60; },
        step: () => {
          stepIndex++;
          if (stepIndex >= 60) return false;
          const grip = stepIndex % 10 === 0;
          setPwm(grip ? 155 : 90);
          stepDurationMs = grip ? 45 : 60;
          return true;
        } },
  44: { start: () => { waveT = 0; stepDurationMs = 12; setPwm(115); },
        step: (now) => sineStep(now, 12, 0.08, 4 * Math.PI, 115, 40) },
  45: { start: () => { setPwm(rnd(125, 196)); stepDurationMs = rnd(30, 46); },
        step: () => countedStep(100, () => [rnd(125, 196), rnd(30, 46)], () => [rnd(125, 196), rnd(30, 46)]) },
  62: { start: () => { windVal = 110; windTarget = rnd(70, 201); setPwm(windVal); stepDurationMs = 30; },
        step: () => {
          stepIndex++;
          if (stepIndex >= 120) return false;
          if (stepIndex % 5 === 0) windTarget = rnd(70, 201);
          windVal += Math.trunc((windTarget - windVal) / 4);
          setPwm(windVal);
          stepDurationMs = 30;
          return true;
        } },
  63: { start: () => { setPwm(rnd(150, 231)); stepDurationMs = rnd(15, 26); },
        step: () => {
          stepIndex++;
          if (stepIndex >= 66) return false;
          if (stepIndex % 11 === 10) { setPwm(0); stepDurationMs = rnd(250, 351); }
          else if (stepIndex % 2 === 0) { setPwm(rnd(150, 231)); stepDurationMs = rnd(15, 26); }
          else { setPwm(0); stepDurationMs = rnd(10, 21); }
          return true;
        } },
  64: { start: () => { setPwm(255); stepDurationMs = 40; },
        step: () => countedStep(60, () => [255, 40], () => [0, 60]) },
  65: { start: () => { setPwm(rnd(170, 221)); stepDurationMs = 60; },
        step: () => countedStep(24, () => [rnd(170, 221), 60], () => [0, rnd(220, 301)]) },
  66: { start: () => { waveT = 0; stepDurationMs = 10; setPwm(155); },
        step: (now) => sineStep(now, 10, 0.30, 12 * Math.PI, 155, 85) }
};

// --- Cue playback engine (mirrors Arduino non-blocking state machine) ---
function clearLoopTimer() {
  if (loopTimer !== null) {
    clearTimeout(loopTimer);
    loopTimer = null;
  }
}

function stopCue(sendToHardware = false) {
  if (sendToHardware) {
    // Stop button: cancel any pending repetition
    clearLoopTimer();
    lastCue = null;
  }
  activeCue = 0;
  activeCueName = "None";
  stepIndex = 0;
  rawPwm = 0;
  currentPwm = 0;
  currentLed = false;
  highlightButton(0);
  updateTelemetry();
  if (sendToHardware) {
    sendSerial("0\n");
  }
}

// Called when a cue reaches its natural end
function finishCue() {
  const cue = activeCue ? { id: activeCue, name: activeCueName, color: activeColor } : null;
  stopCue(false);
  if (!loopEnabled || !cue) return;
  const gap = LOOP_GAP_MS[cue.id] ?? 400;
  highlightButton(cue.id); // keep the looping cue highlighted during the rest
  if (gap <= 0) {
    triggerCue(cue.id, cue.name, cue.color);
  } else {
    loopTimer = setTimeout(() => {
      loopTimer = null;
      if (loopEnabled) triggerCue(cue.id, cue.name, cue.color);
    }, gap);
  }
}

function triggerCue(id, name, color) {
  ensureAudio();
  clearLoopTimer();
  lastCue = { id, name, color };
  sendSerial(`${id}\n`);

  activeCue = id;
  activeCueName = name;
  activeColor = color;
  stepIndex = 0;
  stepStartMs = performance.now();
  highlightButton(id);

  currentLed = false;
  if (STEP_TABLES[id]) {
    const [pwm, dur, led] = STEP_TABLES[id][0];
    setPwm(pwm);
    stepDurationMs = dur;
    currentLed = led;
  } else if (PROCEDURAL[id]) {
    PROCEDURAL[id].start();
  }

  updateTelemetry();
}

function stepCueSimulation() {
  if (activeCue === 0) return;

  const now = performance.now();
  if (now - stepStartMs < stepDurationMs) return;

  if (STEP_TABLES[activeCue]) {
    stepIndex++;
    const table = STEP_TABLES[activeCue];
    if (stepIndex >= table.length) {
      finishCue();
      return;
    }
    const [pwm, dur, led] = table[stepIndex];
    setPwm(pwm);
    stepDurationMs = dur;
    currentLed = led;
    stepStartMs = now;
  } else if (PROCEDURAL[activeCue]) {
    if (!PROCEDURAL[activeCue].step(now)) {
      finishCue();
      return;
    }
    stepStartMs = now;
  }

  updateTelemetry();
}

// --- p5.js sketch ---
function setup() {
  buildCueButtons();
  const container = document.getElementById("p5-container");
  const cnv = createCanvas(container.clientWidth || 720, 140);
  cnv.parent("p5-container");
  frameRate(60);
}

function windowResized() {
  const container = document.getElementById("p5-container");
  if (container && container.clientWidth > 0) {
    resizeCanvas(container.clientWidth, 140);
  }
  notifyParentHeight();
}

function draw() {
  stepCueSimulation();
  updateAudio(currentPwm);
  updatePhoneVibration(currentPwm);

  pwmHistory.shift();
  pwmHistory.push(currentPwm);

  background(255);

  const narrow = width < 420; // phones: less room around the plot
  const padLeft = narrow ? 36 : 42;
  const padRight = narrow ? 70 : 92;
  const padTop = 16;
  const padBottom = 18;
  const plotW = Math.max(100, width - padLeft - padRight);
  const plotH = height - padTop - padBottom;

  // Grid lines (0%, 50%, 100%)
  stroke(226, 232, 240);
  strokeWeight(1);
  [0, 0.5, 1].forEach((f) => {
    const y = padTop + plotH * (1 - f);
    line(padLeft, y, padLeft + plotW, y);
  });

  // Y-axis labels
  noStroke();
  fill(100, 116, 139);
  textSize(10);
  textAlign(RIGHT, CENTER);
  text("100%", padLeft - 6, padTop);
  text("50%", padLeft - 6, padTop + plotH * 0.5);
  text("0%", padLeft - 6, padTop + plotH);

  // Filled PWM waveform
  const c = color(activeColor);
  fill(red(c), green(c), blue(c), 34);
  noStroke();
  beginShape();
  vertex(padLeft, padTop + plotH);
  for (let i = 0; i < HISTORY_LEN; i++) {
    const x = padLeft + (i / (HISTORY_LEN - 1)) * plotW;
    const y = padTop + plotH * (1 - pwmHistory[i] / 255);
    vertex(x, y);
  }
  vertex(padLeft + plotW, padTop + plotH);
  endShape(CLOSE);

  // Waveform stroke
  noFill();
  stroke(activeColor);
  strokeWeight(2.2);
  beginShape();
  for (let i = 0; i < HISTORY_LEN; i++) {
    const x = padLeft + (i / (HISTORY_LEN - 1)) * plotW;
    const y = padTop + plotH * (1 - pwmHistory[i] / 255);
    vertex(x, y);
  }
  endShape();

  // Animated vibromotor icon on the right
  const cx = padLeft + plotW + padRight / 2;
  const cy = height / 2;
  const amp = (currentPwm / 255) * 4.5;
  const jx = amp > 0 ? random(-amp, amp) : 0;
  const jy = amp > 0 ? random(-amp, amp) : 0;

  // Outer ripple when vibrating
  if (currentPwm > 0) {
    noFill();
    stroke(red(c), green(c), blue(c), 90);
    strokeWeight(1.5);
    const r = 24 + (currentPwm / 255) * (narrow ? 8 : 14);
    circle(cx, cy, r * 2);
  }

  // Motor disc
  fill(currentPwm > 0 ? activeColor : "#e2e8f0");
  stroke(currentPwm > 0 ? activeColor : "#94a3b8");
  strokeWeight(1.5);
  circle(cx + jx, cy + jy, 34);

  noStroke();
  fill(currentPwm > 0 ? "#ffffff" : "#475569");
  textAlign(CENTER, CENTER);
  textSize(10);
  text(currentPwm > 0 ? "ON" : "IDLE", cx + jx, cy + jy);
}
