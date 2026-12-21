// ============================================================
// Vibrotactile Cues Manager — 71-Cue Library (Non-Blocking millis())
// Aligned with Apple HIG, Google Android, Meta, Microsoft
// (XAG 110 Accessibility), and Razer / Interhaptics guidelines.
//
// Open Serial Monitor at 115200 baud (any line ending works!), or play
// the cues from the Haptic Cues Player (Chrome or Edge, USB):
//   https://juanolaya.github.io/advanced-topics-in-hci/demo-results.html
//
// Commands:
//   1-71 or V1-V71 -> Trigger cue immediately (IDs 1-20 backward-compatible)
//   0        -> Stop motor & reprint menu
//   I<pct>   -> Set global intensity scale 25-100% (e.g. I75)
//   P<pwm>   -> Calibration: hold a raw PWM 0-255 (no MIN_PWM, no intensity)
//               until 0 or a cue. Try P40 / P50 / P60 / P70 / P80 and set
//               MIN_PWM to the lowest value you can still feel.
//
// Categories (cue IDs):
//   UI                  1, 2, 8, 21-25, 58-61
//   Impacts             14-16, 26-31, 67, 70
//   Game Feedback       4, 5, 9, 13, 18, 32-36, 50, 68
//   Waves & Forces      3, 6, 7, 17, 19, 20, 37-40, 66, 69
//   Surfaces & Textures 10-12, 41-45, 62-65, 71
//   Guidance            46-49, 51-57
//
// The actuator: Iduino Vibration Motor Module (TC-9520268), an ERM coin motor.
// It has ONE parameter: intensity, set with PWM 0-255 on motorPin.
//   PWM -> average voltage -> rotation speed -> vibration strength.
//   The vibration frequency (about 90-180 Hz) follows the speed, so it
//   cannot be chosen on its own. Lower intensity also feels lower.
//
//   Actuator type   Parameters                           Examples
//   ERM             intensity only (frequency follows)   Iduino Vibration Motor Module
//                                                        (TC-9520268), classic rumble
//   LRA             intensity at a near-fixed frequency  many Android phones
//   Wideband        intensity and frequency separately   iPhone, Nintendo Switch
//   (voice coil,                                         (HD Rumble), PS5 DualSense,
//    wideband LRA)                                       modern VR controllers
//
// So each cue builds its meaning from:
//   intensity (pwm), duration (durationMs), rhythm (pulses and gaps),
//   and envelope (ramps, e.g. Breathing, Fade In / Out).
// ============================================================

const int MAX_CUE = 71;
// ERM vibration motors usually stop spinning below about PWM 60 of 255 (~24 % duty
// cycle). Tune MIN_PWM for your motor: find the lowest value you can still feel.
// Non-zero outputs never go below it, so cues never fade into silence, and the
// intensity setting scales only the range above it, so curves keep their shape.
const int MIN_PWM = 60;
const int motorPin = 9;
const int ledPin   = 13;

// --- Non-blocking Serial buffer ---
String serialBuf = "";
unsigned long lastCharMs = 0;
const unsigned long SERIAL_IDLE_MS = 30;  // Works even with "No line ending"

// --- Global intensity scale (Microsoft XAG 110 accessibility) ---
int intensityPct = 100;

// --- Active cue state ---
int activeCue = 0;
int stepIndex = 0;
unsigned long stepStartMs = 0;
unsigned long stepDurationMs = 0;
float waveT = 0.0;
int rampVal = 0;
int rampDir = 1;
int windVal = 0;     // Wind / Turbulence: current level
int windTarget = 0;  // Wind / Turbulence: level it drifts toward

// One step of a cue: hold an intensity for a time. A cue is a list of steps.
struct Step {
  uint8_t pwm;          // intensity 0-255 (0 = off); scalePwm() maps it to the motor
  uint16_t durationMs;  // how long the step lasts
  bool led;             // onboard LED (D13) on during the step
};

struct CueDef {
  uint8_t id;
  const char *name;
  const Step *steps;
  uint8_t count;
};

#define STEP_COUNT(arr) (sizeof(arr) / sizeof(Step))

// ============================================================
// 1. UI (ui)
// ============================================================
const Step S_CLICK[]        = {{255, 65, false}};
const Step S_DBL_CLICK[]    = {{255, 65, false}, {0, 80, false}, {255, 65, false}};
const Step S_TICK_NAV[]     = {
  {255, 50, false}, {0, 150, false}, {255, 50, false}, {0, 150, false},
  {255, 50, false}, {0, 150, false}, {255, 50, false}, {0, 150, false},
  {255, 50, false}
};
const Step S_PRESS_REL[]    = {{230, 55, false}, {0, 160, false}, {140, 45, false}};
const Step S_SOFT_DETENT[]  = {{130, 50, false}};
const Step S_HARD_STOP[]    = {{255, 95, true}, {0, 35, false}, {160, 45, false}};
const Step S_TOGGLE[]       = {{125, 50, false}, {0, 55, false}, {240, 70, true}};
const Step S_RATCHET[]      = {
  {170, 40, false}, {0, 70, false}, {185, 40, false}, {0, 70, false},
  {200, 40, false}, {0, 70, false}, {220, 45, false}
};
// Long Press: gentle rising hum, then a firm click when the hold threshold is reached
const Step S_LONG_PRESS[]   = {
  {70, 110, false}, {90, 110, false}, {110, 110, false}, {130, 110, false},
  {0, 40, false},   {255, 60, false}
};
// Pick Up / Drop: soft pulse when picking up, firm thud when dropping
const Step S_PICK_DROP[]    = {{130, 50, false}, {0, 350, false}, {240, 80, false}};
// Scroll Inertia: ticks that spread out until the list stops
const Step S_SCROLL_INERTIA[] = {
  {200, 30, false}, {0, 60, false},  {200, 30, false}, {0, 90, false},
  {190, 30, false}, {0, 130, false}, {180, 30, false}, {0, 180, false},
  {170, 30, false}, {0, 240, false}, {160, 30, false}
};
// Slider Step: four soft ticks and a stronger tick on every major mark
const Step S_SLIDER_STEP[]  = {
  {140, 35, false}, {0, 110, false}, {140, 35, false}, {0, 110, false},
  {140, 35, false}, {0, 110, false}, {140, 35, false}, {0, 110, false},
  {240, 50, false}
};

// ============================================================
// 2. Impacts (impact)
// ============================================================
const Step S_LIGHT_IMP[]    = {{155, 55, false}};
const Step S_MED_IMP[]      = {{205, 80, false}};
const Step S_HEAVY_IMP[]    = {{255, 130, false}};
const Step S_RECOIL[]       = {
  {255, 70, true}, {0, 40, false}, {175, 55, false}, {115, 55, false}, {60, 50, false}
};
const Step S_DAMAGE[]       = {
  {255, 95, true}, {0, 45, false}, {210, 60, true}, {0, 45, false}, {130, 50, false}
};
const Step S_BOUNCE[]       = {
  {240, 55, false}, {0, 130, false}, {180, 50, false}, {0, 95, false},
  {130, 45, false}, {0, 65, false},  {95, 40, false}
};
const Step S_SHIELD[]       = {{255, 60, true}, {180, 140, false}, {90, 60, false}};
const Step S_EXPLOSION[]    = {
  {255, 120, true}, {0, 30, false},  {235, 90, true}, {190, 90, false},
  {150, 95, false}, {110, 100, false}, {75, 100, false}, {60, 90, false}
};
const Step S_FOOTSTEP[]     = {{170, 45, false}, {255, 85, false}, {120, 55, false}};
const Step S_LANDING[]      = {{110, 45, false}, {255, 110, true}, {130, 50, false}};
const Step S_DOOR_KNOCK[]   = {
  {200, 55, false}, {0, 135, false}, {200, 55, false}, {0, 135, false}, {200, 55, true}
};

// ============================================================
// 3. Game Feedback (feedback)
// ============================================================
const Step S_SUCCESS[]      = {{100, 60, false}, {180, 60, false}, {255, 80, false}};
const Step S_WARNING[]      = {{190, 55, true}, {0, 90, false}, {190, 55, true}};
const Step S_ERROR[]        = {
  {255, 40, true}, {0, 50, false}, {255, 40, true}, {0, 50, false},
  {255, 40, true}, {0, 50, false}
};
const Step S_COIN[]         = {{155, 45, false}, {0, 35, false}, {245, 70, true}};
const Step S_LEVEL_UP[]     = {
  {120, 55, false}, {0, 40, false}, {165, 55, false}, {0, 40, false},
  {210, 60, false}, {0, 55, false}, {255, 130, true}
};
const Step S_UNLOCK[]       = {{150, 45, false}, {0, 90, false}, {255, 70, true}};
const Step S_COMBO[]        = {
  {140, 45, false}, {0, 65, false}, {180, 45, false}, {0, 55, false},
  {220, 45, false}, {0, 45, false}, {255, 75, true}
};
const Step S_SPIN[]         = {
  {110, 55, false}, {0, 120, false}, {140, 50, false}, {0, 95, false},
  {175, 45, false}, {0, 70, false},  {210, 40, false}, {0, 50, false},
  {240, 40, false}, {0, 35, false},  {255, 65, true}
};
const Step S_POWER_DOWN[]   = {
  {230, 85, true}, {0, 55, false}, {160, 85, true}, {0, 55, false}, {95, 120, false}
};

const Step S_SOS[]          = {
  {255, 80, false},  {0, 80, false}, {255, 80, false},  {0, 80, false}, {255, 80, false},  {0, 200, false},
  {255, 250, false}, {0, 80, false}, {255, 250, false}, {0, 80, false}, {255, 250, false}, {0, 200, false},
  {255, 80, false},  {0, 80, false}, {255, 80, false},  {0, 80, false}, {255, 80, false}
};
const Step S_COUNTDOWN[]    = {
  {160, 60, true}, {0, 280, false}, {185, 60, true}, {0, 200, false},
  {215, 60, true}, {0, 130, false}, {255, 110, true}
};
const Step S_RELOAD[]       = {
  {150, 45, false}, {0, 110, false}, {190, 55, false}, {0, 90, false}, {255, 70, true}
};
// ============================================================
// 4. Waves & Forces (envelope)
// ============================================================
const Step S_CHARGE_REL[]   = {
  {70, 90, false}, {100, 90, false}, {135, 90, false}, {175, 90, false},
  {215, 90, false}, {0, 55, false},  {255, 85, true}
};
const Step S_DECAY[]        = {
  {255, 65, false}, {205, 65, false}, {160, 65, false}, {120, 65, false},
  {85, 65, false},  {60, 125, false}
};
const Step S_DBL_SWELL[]    = {
  {60, 70, false},  {130, 70, false}, {205, 85, false}, {135, 70, false},
  {70, 75, false},  {145, 70, false}, {225, 80, false}, {255, 90, false},
  {175, 75, false}, {95, 75, false},  {60, 70, false}
};
const Step S_BOW_DRAW[]     = {
  {85, 95, false},  {115, 95, false}, {150, 95, false}, {190, 95, false},
  {225, 80, false}, {195, 55, false}, {240, 80, false}, {205, 55, false},
  {255, 90, true}
};
const Step S_SPRING_SNAP[]  = {
  {90, 80, false},  {130, 80, false}, {175, 80, false}, {220, 80, false},
  {0, 45, false},   {255, 60, true},  {0, 70, false},   {140, 45, false},
  {0, 55, false},   {90, 40, false}
};
const Step S_MAGNET_SNAP[]  = {
  {95, 70, false}, {140, 65, false}, {195, 55, false}, {255, 85, true}
};
const Step S_OVERHEAT[]     = {
  {150, 60, false}, {210, 60, false}, {165, 55, false}, {230, 55, true},
  {180, 50, false}, {255, 55, true},  {190, 50, false}, {255, 90, true}
};
const Step S_HEARTBEAT[]    = {{255, 50, false}, {0, 70, false}, {220, 60, false}};
const Step S_HEAVY_PUSH[]   = {
  {110, 85, false}, {165, 95, false}, {130, 75, false},
  {195, 100, false}, {145, 80, false}, {115, 90, false}
};

// 5. Surfaces & Textures (surface): mostly procedural (see updateCue()); #71 Engine Rev pairs with #41 Engine Idle
const Step S_ENGINE_REV[]   = {
  // Start from #41 Engine Idle (85 PWM) -> rev up -> hold high RPM -> coast back to 85 PWM
  {85, 70, false},  {120, 65, false}, {105, 55, false}, {155, 60, false},
  {140, 50, false}, {195, 55, false}, {180, 45, false}, {235, 55, false},
  {220, 45, false}, {255, 120, true}, {230, 55, false}, {255, 140, true},
  {140, 55, false}, {235, 90, true},  {255, 160, true}, {240, 80, false},
  {205, 75, false}, {165, 75, false}, {130, 75, false}, {105, 75, false},
  {85, 90, false}
};

// ============================================================
// 6. Guidance (access)
// ============================================================
const Step S_PROX_FAR[]     = {
  {140, 70, false}, {0, 420, false}, {140, 70, false}, {0, 420, false}, {140, 70, false}
};
const Step S_PROX_NEAR[]    = {
  {235, 55, true}, {0, 95, false}, {235, 55, true}, {0, 95, false},
  {235, 55, true}, {0, 95, false}, {235, 55, true}
};
const Step S_TURN_LEFT[]    = {{210, 65, false}, {0, 90, false}, {210, 220, true}};
const Step S_TURN_RIGHT[]   = {{210, 220, true}, {0, 90, false}, {210, 65, false}};
// Turn angle by gap between two pulses (NaviRadar-style): short gap = slight, long gap = sharp
const Step S_SLIGHT_TURN[]  = {{200, 70, false}, {0, 120, false}, {200, 70, false}};
const Step S_SHARP_TURN[]   = {{200, 70, false}, {0, 450, false}, {200, 70, false}};
const Step S_ON_COURSE[]    = {{100, 180, false}};
const Step S_WRONG_WAY[]    = {
  {230, 45, true}, {80, 45, false}, {230, 45, true}, {80, 45, false},
  {230, 45, true}, {80, 45, false}, {230, 45, true}
};
const Step S_ARRIVED[]      = {
  {220, 80, false}, {0, 80, false},   {220, 80, false}, {0, 80, false},
  {220, 80, false}, {0, 150, false},  {180, 150, false}, {120, 150, false},
  {70, 150, false}, {60, 120, false}
};
const Step S_OBSTACLE[]     = {
  {255, 35, true}, {0, 35, false}, {255, 35, true}, {0, 35, false},
  {255, 35, true}, {0, 35, false}, {255, 35, true}, {0, 35, false},
  {255, 35, true}, {0, 35, false}, {255, 35, true}
};
const Step S_U_TURN[]       = {
  {220, 250, false}, {0, 120, false}, {220, 250, false}, {0, 120, false}, {220, 250, false}
};

// ============================================================
// Pattern lookup table (56 pattern cues; 15 procedural cues are in updateCue())
// ============================================================
const CueDef PATTERN_CUES[] = {
  {1,  "Click",                     S_CLICK,       STEP_COUNT(S_CLICK)},
  {2,  "Double Click",              S_DBL_CLICK,   STEP_COUNT(S_DBL_CLICK)},
  {3,  "Heartbeat",                 S_HEARTBEAT,   STEP_COUNT(S_HEARTBEAT)},
  {4,  "Success",                   S_SUCCESS,     STEP_COUNT(S_SUCCESS)},
  {5,  "Error (+LED)",              S_ERROR,       STEP_COUNT(S_ERROR)},
  {8,  "Tick-Tick Nav",             S_TICK_NAV,    STEP_COUNT(S_TICK_NAV)},
  {9,  "SOS",                       S_SOS,         STEP_COUNT(S_SOS)},
  {13, "Warning (+LED)",            S_WARNING,     STEP_COUNT(S_WARNING)},
  {14, "Light Impact",              S_LIGHT_IMP,   STEP_COUNT(S_LIGHT_IMP)},
  {15, "Heavy Impact",              S_HEAVY_IMP,   STEP_COUNT(S_HEAVY_IMP)},
  {16, "Medium Impact",             S_MED_IMP,     STEP_COUNT(S_MED_IMP)},
  {17, "Charge & Release (+LED)",   S_CHARGE_REL,  STEP_COUNT(S_CHARGE_REL)},
  {18, "Power-Up / Spin (+LED)",    S_SPIN,        STEP_COUNT(S_SPIN)},
  {19, "Decay / Quick Fall",        S_DECAY,       STEP_COUNT(S_DECAY)},
  {20, "Double Swell",              S_DBL_SWELL,   STEP_COUNT(S_DBL_SWELL)},
  {21, "Press & Release",           S_PRESS_REL,   STEP_COUNT(S_PRESS_REL)},
  {22, "Soft Detent",               S_SOFT_DETENT, STEP_COUNT(S_SOFT_DETENT)},
  {23, "Hard Stop / Limit (+LED)",  S_HARD_STOP,   STEP_COUNT(S_HARD_STOP)},
  {24, "Toggle On / Off (+LED)",    S_TOGGLE,      STEP_COUNT(S_TOGGLE)},
  {25, "Dial Ratchet",              S_RATCHET,     STEP_COUNT(S_RATCHET)},
  {26, "Recoil / Shockwave (+LED)", S_RECOIL,      STEP_COUNT(S_RECOIL)},
  {27, "Damage / Hit (+LED)",       S_DAMAGE,      STEP_COUNT(S_DAMAGE)},
  {28, "Bounce / Ricochet",         S_BOUNCE,      STEP_COUNT(S_BOUNCE)},
  {29, "Shield Block (+LED)",       S_SHIELD,      STEP_COUNT(S_SHIELD)},
  {30, "Explosion Rumble (+LED)",   S_EXPLOSION,   STEP_COUNT(S_EXPLOSION)},
  {31, "Heavy Footstep",            S_FOOTSTEP,    STEP_COUNT(S_FOOTSTEP)},
  {32, "Coin / Pickup (+LED)",      S_COIN,        STEP_COUNT(S_COIN)},
  {33, "Level Up / Fanfare (+LED)", S_LEVEL_UP,    STEP_COUNT(S_LEVEL_UP)},
  {34, "Unlock / Latch (+LED)",     S_UNLOCK,      STEP_COUNT(S_UNLOCK)},
  {35, "Combo Streak (+LED)",       S_COMBO,       STEP_COUNT(S_COMBO)},
  {36, "Power Down / Fail (+LED)",  S_POWER_DOWN,  STEP_COUNT(S_POWER_DOWN)},
  {37, "Bow Tension / Draw (+LED)", S_BOW_DRAW,    STEP_COUNT(S_BOW_DRAW)},
  {38, "Spring Pull & Snap (+LED)", S_SPRING_SNAP, STEP_COUNT(S_SPRING_SNAP)},
  {39, "Magnet Snap (+LED)",        S_MAGNET_SNAP, STEP_COUNT(S_MAGNET_SNAP)},
  {40, "Overheat / Overload (+LED)",S_OVERHEAT,    STEP_COUNT(S_OVERHEAT)},
  {46, "Proximity: Far (Slow)",     S_PROX_FAR,    STEP_COUNT(S_PROX_FAR)},
  {47, "Proximity: Near (+LED)",    S_PROX_NEAR,   STEP_COUNT(S_PROX_NEAR)},
  {48, "Turn Left (Short-Long)",    S_TURN_LEFT,   STEP_COUNT(S_TURN_LEFT)},
  {49, "Turn Right (Long-Short)",   S_TURN_RIGHT,  STEP_COUNT(S_TURN_RIGHT)},
  {50, "Countdown / Low Health",    S_COUNTDOWN,   STEP_COUNT(S_COUNTDOWN)},
  {51, "Slight Turn (Short Gap)",   S_SLIGHT_TURN, STEP_COUNT(S_SLIGHT_TURN)},
  {52, "Sharp Turn (Long Gap)",     S_SHARP_TURN,  STEP_COUNT(S_SHARP_TURN)},
  {53, "On Course",                 S_ON_COURSE,   STEP_COUNT(S_ON_COURSE)},
  {54, "Wrong Way (+LED)",          S_WRONG_WAY,   STEP_COUNT(S_WRONG_WAY)},
  {55, "Arrived",                   S_ARRIVED,     STEP_COUNT(S_ARRIVED)},
  {56, "Obstacle / Stop (+LED)",    S_OBSTACLE,    STEP_COUNT(S_OBSTACLE)},
  {57, "U-Turn",                    S_U_TURN,      STEP_COUNT(S_U_TURN)},
  {58, "Long Press",                S_LONG_PRESS,  STEP_COUNT(S_LONG_PRESS)},
  {59, "Pick Up / Drop",            S_PICK_DROP,   STEP_COUNT(S_PICK_DROP)},
  {60, "Scroll Inertia",            S_SCROLL_INERTIA, STEP_COUNT(S_SCROLL_INERTIA)},
  {61, "Slider Step",               S_SLIDER_STEP, STEP_COUNT(S_SLIDER_STEP)},
  {67, "Landing / Jump Thud (+LED)",S_LANDING,     STEP_COUNT(S_LANDING)},
  {68, "Reload / Click-Clack (+LED)",S_RELOAD,     STEP_COUNT(S_RELOAD)},
  {69, "Drag",                      S_HEAVY_PUSH,  STEP_COUNT(S_HEAVY_PUSH)},
  {70, "Attention Tap / Knock (+LED)",S_DOOR_KNOCK,STEP_COUNT(S_DOOR_KNOCK)},
  {71, "Engine Rev (+LED)",         S_ENGINE_REV,  STEP_COUNT(S_ENGINE_REV)}
};

const uint8_t PATTERN_CUE_COUNT = sizeof(PATTERN_CUES) / sizeof(CueDef);
const CueDef *activePattern = nullptr;

// Step intensity (0-255) -> PWM sent to the motor:
// 0 stays off, low values are lifted to MIN_PWM so the motor keeps spinning,
// and the intensity setting (I<pct>) scales only the range above MIN_PWM.
uint8_t scalePwm(uint8_t raw) {
  if (raw == 0) return 0;
  if (raw <= MIN_PWM) return MIN_PWM;
  return (uint8_t)(MIN_PWM + ((int)(raw - MIN_PWM) * intensityPct) / 100);
}

const CueDef *findPatternCue(int id) {
  for (uint8_t i = 0; i < PATTERN_CUE_COUNT; i++) {
    if (PATTERN_CUES[i].id == id) return &PATTERN_CUES[i];
  }
  return nullptr;
}

void setup() {
  pinMode(motorPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  stopCue();

  randomSeed(analogRead(A0));

  Serial.begin(115200);
  printMenu();
}

void loop() {
  readSerialNonBlocking();
  updateCue();
}

// ============================================================
// Non-Blocking Serial Reader (0 ms with Newline, 30 ms without)
// ============================================================
void readSerialNonBlocking() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (serialBuf.length() > 0) {
        handleCommand(serialBuf);
        serialBuf = "";
      }
    } else {
      serialBuf += c;
      lastCharMs = millis();
    }
  }

  if (serialBuf.length() > 0 && (millis() - lastCharMs >= SERIAL_IDLE_MS)) {
    handleCommand(serialBuf);
    serialBuf = "";
  }
}

void handleCommand(String input) {
  input.trim();
  if (input.length() == 0) return;

  // Intensity scale command: I50 / I75 / I100 (also accepts I,75 / I=75 / I 75)
  char c0 = input.charAt(0);
  if (c0 == 'I' || c0 == 'i') {
    String val = input.substring(1);
    val.trim();
    if (val.startsWith(",") || val.startsWith("=") || val.startsWith(":")) {
      val = val.substring(1);
    }
    int pct = val.toInt();
    intensityPct = constrain(pct, 25, 100);
    Serial.print(">> Intensity scale set to ");
    Serial.print(intensityPct);
    Serial.println("%");
    return;
  }

  // Calibration command: P<0-255> holds a raw PWM to find MIN_PWM (also accepts P,60 / P=60 / P 60)
  if (c0 == 'P' || c0 == 'p') {
    String val = input.substring(1);
    val.trim();
    if (val.startsWith(",") || val.startsWith("=") || val.startsWith(":")) {
      val = val.substring(1);
    }
    int pwm = constrain(val.toInt(), 0, 255);
    stopCue();
    analogWrite(motorPin, pwm);  // raw value: no MIN_PWM, no intensity scale
    Serial.print(">> Calibration: PWM ");
    Serial.print(pwm);
    Serial.print(" / 255 (");
    Serial.print((pwm * 100) / 255);
    Serial.println("% duty). Send 0 to stop.");
    return;
  }

  // Optional 'V' prefix for vibration cues: V15 / v15 (also accepts V,15)
  if (c0 == 'V' || c0 == 'v') {
    input = input.substring(1);
    input.trim();
    if (input.startsWith(",") || input.startsWith("=") || input.startsWith(":")) {
      input = input.substring(1);
    }
  }

  int choice = input.toInt();

  if (choice == 0) {
    stopCue();
    printMenu();
    return;
  }

  if (choice >= 1 && choice <= MAX_CUE) {
    startCue(choice);
  } else {
    Serial.print("Unknown command: ");
    Serial.println(input);
    Serial.println("Send 1-66, I<25-100>, P<0-255>, or 0 to stop/menu.");
  }
}

// ============================================================
// Start / Stop Cue (Interrupts any running cue immediately)
// ============================================================
void stopCue() {
  activeCue = 0;
  activePattern = nullptr;
  stepIndex = 0;
  analogWrite(motorPin, 0);
  digitalWrite(ledPin, LOW);
}

void applyStep(const Step &s) {
  analogWrite(motorPin, scalePwm(s.pwm));
  digitalWrite(ledPin, s.led ? HIGH : LOW);
  stepStartMs = millis();
  stepDurationMs = s.durationMs;
}

void startCue(int cue) {
  stopCue();
  activeCue = cue;
  stepIndex = 0;
  stepStartMs = millis();
  stepDurationMs = 0;

  const CueDef *def = findPatternCue(cue);
  if (def != nullptr) {
    activePattern = def;
    Serial.print(">> [");
    Serial.print(def->id);
    Serial.print("] ");
    Serial.println(def->name);
    applyStep(def->steps[0]);
    return;
  }

  // Procedural & stochastic continuous cues (15 cues)
  switch (cue) {
    case 6:
      Serial.println(">> [6] Breathing");
      waveT = 0.0;
      stepDurationMs = 10;
      analogWrite(motorPin, scalePwm(160));
      break;
    case 7:
      Serial.println(">> [7] Fade In / Out");
      rampVal = MIN_PWM;
      rampDir = 1;
      stepDurationMs = 5;
      analogWrite(motorPin, scalePwm(MIN_PWM));
      break;
    case 10:
      Serial.println(">> [10] Smooth Road");
      analogWrite(motorPin, scalePwm(140));
      stepDurationMs = 40;
      break;
    case 11:
      Serial.println(">> [11] Gravel Road");
      analogWrite(motorPin, scalePwm(random(170, 256)));
      stepDurationMs = random(20, 50);
      break;
    case 12:
      Serial.println(">> [12] Cobblestone");
      analogWrite(motorPin, scalePwm(255));
      stepDurationMs = 70;
      break;
    case 41:
      Serial.println(">> [41] Engine Idle");
      analogWrite(motorPin, scalePwm(85));
      stepDurationMs = 80;
      break;
    case 42:
      Serial.println(">> [42] Raindrops");
      analogWrite(motorPin, scalePwm(random(120, 176)));
      stepDurationMs = random(40, 56);
      break;
    case 43:
      Serial.println(">> [43] Ice / Slippery");
      analogWrite(motorPin, scalePwm(90));
      stepDurationMs = 60;
      break;
    case 44:
      Serial.println(">> [44] Water Ripple");
      waveT = 0.0;
      stepDurationMs = 12;
      analogWrite(motorPin, scalePwm(115));
      break;
    case 45:
      Serial.println(">> [45] Sand / Rough Grit");
      analogWrite(motorPin, scalePwm(random(125, 196)));
      stepDurationMs = random(30, 46);
      break;
    case 62:
      Serial.println(">> [62] Wind / Turbulence");
      windVal = 110;
      windTarget = random(70, 201);
      analogWrite(motorPin, scalePwm(windVal));
      stepDurationMs = 30;
      break;
    case 63:
      Serial.println(">> [63] Snow Crunch");
      analogWrite(motorPin, scalePwm(random(150, 231)));
      stepDurationMs = random(15, 26);
      break;
    case 64:
      Serial.println(">> [64] Rumble Strip");
      analogWrite(motorPin, scalePwm(255));
      stepDurationMs = 40;
      break;
    case 65:
      Serial.println(">> [65] Wooden Bridge");
      analogWrite(motorPin, scalePwm(random(170, 221)));
      stepDurationMs = 60;
      break;
    case 66:
      Serial.println(">> [66] Tremor / Shiver");
      waveT = 0.0;
      stepDurationMs = 10;
      analogWrite(motorPin, scalePwm(155));
      break;
  }
}

// ============================================================
// Non-Blocking Cue Updater (Runs every loop())
// ============================================================
void updateCue() {
  if (activeCue == 0) return;

  unsigned long now = millis();
  if (now - stepStartMs < stepDurationMs) return;

  if (activePattern != nullptr) {
    stepIndex++;
    if (stepIndex >= activePattern->count) {
      stopCue();
    } else {
      applyStep(activePattern->steps[stepIndex]);
    }
    return;
  }

  switch (activeCue) {
    case 6:  // Breathing (1 full sine cycle between 65 and 255, never silent)
      waveT += 0.05;
      if (waveT >= 2.0 * PI) {
        stopCue();
      } else {
        analogWrite(motorPin, scalePwm(160 + (int)(95.0 * sin(waveT))));
        stepStartMs = now;
      }
      break;

    case 7:  // Fade In / Fade Out (linear ramp between MIN_PWM and 255)
      rampVal += rampDir;
      if (rampVal >= 255) {
        rampVal = 255;
        rampDir = -1;
      } else if (rampVal <= MIN_PWM && rampDir == -1) {
        stopCue();
        return;
      }
      analogWrite(motorPin, scalePwm(rampVal));
      stepStartMs = now;
      break;

    case 10:  // Smooth Road
      stepIndex++;
      if (stepIndex >= 200) {
        stopCue();
      } else {
        analogWrite(motorPin, scalePwm((stepIndex % 2 == 0) ? 140 : 120));
        stepStartMs = now;
        stepDurationMs = 40;
      }
      break;

    case 11:  // Gravel Road
      stepIndex++;
      if (stepIndex >= 120) {
        stopCue();
      } else if (stepIndex % 2 == 0) {
        analogWrite(motorPin, scalePwm(random(170, 256)));
        stepStartMs = now;
        stepDurationMs = random(20, 50);
      } else {
        analogWrite(motorPin, 0);
        stepStartMs = now;
        stepDurationMs = random(20, 60);
      }
      break;

    case 12:  // Cobblestone
      stepIndex++;
      if (stepIndex >= 40) {
        stopCue();
      } else if (stepIndex % 2 == 0) {
        analogWrite(motorPin, scalePwm(255));
        stepStartMs = now;
        stepDurationMs = 70;
      } else {
        analogWrite(motorPin, 0);
        stepStartMs = now;
        stepDurationMs = 120;
      }
      break;

    case 41:  // Engine Idle (very soft low vehicle throb right above MIN_PWM, pairs with #71 Engine Rev)
      stepIndex++;
      if (stepIndex >= 48) {
        stopCue();
      } else if (stepIndex % 2 == 0) {
        analogWrite(motorPin, scalePwm(85));
        stepStartMs = now;
        stepDurationMs = 80;
      } else {
        analogWrite(motorPin, scalePwm(65));
        stepStartMs = now;
        stepDurationMs = 65;
      }
      break;

    case 42:  // Raindrops (sparse light droplets)
      stepIndex++;
      if (stepIndex >= 36) {
        stopCue();
      } else if (stepIndex % 2 == 0) {
        analogWrite(motorPin, scalePwm(random(120, 176)));
        stepStartMs = now;
        stepDurationMs = random(40, 56);
      } else {
        analogWrite(motorPin, 0);
        stepStartMs = now;
        stepDurationMs = random(110, 211);
      }
      break;

    case 43:  // Ice / Slippery (ultra-light glide with occasional micro-catch)
      stepIndex++;
      if (stepIndex >= 60) {
        stopCue();
      } else {
        uint8_t pwm = (stepIndex % 10 == 0) ? 155 : 90;
        analogWrite(motorPin, scalePwm(pwm));
        stepStartMs = now;
        stepDurationMs = (stepIndex % 10 == 0) ? 45 : 60;
      }
      break;

    case 44:  // Water Ripple (gentle low-amplitude dual wave)
      waveT += 0.08;
      if (waveT >= 4.0 * PI) {
        stopCue();
      } else {
        analogWrite(motorPin, scalePwm(115 + (int)(40.0 * sin(waveT))));
        stepStartMs = now;
      }
      break;

    case 45:  // Sand / Rough Grit (continuous fine grain)
      stepIndex++;
      if (stepIndex >= 100) {
        stopCue();
      } else {
        analogWrite(motorPin, scalePwm(random(125, 196)));
        stepStartMs = now;
        stepDurationMs = random(30, 46);
      }
      break;

    case 62:  // Wind / Turbulence (level drifts slowly toward a new random target)
      stepIndex++;
      if (stepIndex >= 120) {
        stopCue();
      } else {
        if (stepIndex % 5 == 0) windTarget = random(70, 201);
        windVal += (windTarget - windVal) / 4;
        analogWrite(motorPin, scalePwm(windVal));
        stepStartMs = now;
        stepDurationMs = 30;
      }
      break;

    case 63:  // Snow Crunch (6 footsteps: 5 rough grains, then a pause)
      stepIndex++;
      if (stepIndex >= 66) {
        stopCue();
      } else if (stepIndex % 11 == 10) {
        analogWrite(motorPin, 0);
        stepStartMs = now;
        stepDurationMs = random(250, 351);
      } else if (stepIndex % 2 == 0) {
        analogWrite(motorPin, scalePwm(random(150, 231)));
        stepStartMs = now;
        stepDurationMs = random(15, 26);
      } else {
        analogWrite(motorPin, 0);
        stepStartMs = now;
        stepDurationMs = random(10, 21);
      }
      break;

    case 64:  // Rumble Strip (strong, regular, fast bumps)
      stepIndex++;
      if (stepIndex >= 60) {
        stopCue();
      } else {
        analogWrite(motorPin, (stepIndex % 2 == 0) ? scalePwm(255) : 0);
        stepStartMs = now;
        stepDurationMs = (stepIndex % 2 == 0) ? 40 : 60;
      }
      break;

    case 65:  // Wooden Bridge (planks with slightly uneven spacing)
      stepIndex++;
      if (stepIndex >= 24) {
        stopCue();
      } else if (stepIndex % 2 == 0) {
        analogWrite(motorPin, scalePwm(random(170, 221)));
        stepStartMs = now;
        stepDurationMs = 60;
      } else {
        analogWrite(motorPin, 0);
        stepStartMs = now;
        stepDurationMs = random(220, 301);
      }
      break;

    case 66:  // Tremor / Shiver (6 rapid sine cycles ~5 Hz between 70 and 240)
      waveT += 0.30;
      if (waveT >= 12.0 * PI) {
        stopCue();
      } else {
        analogWrite(motorPin, scalePwm(155 + (int)(85.0 * sin(waveT))));
        stepStartMs = now;
      }
      break;
  }
}

void printMenu() {
  Serial.println();
  Serial.println("============================================================");
  Serial.println("  VIBROTACTILE CUES MANAGER — 71 Cues (ATiHCI BHT Berlin)   ");
  Serial.println("============================================================");
  Serial.println(" [ui] UI:");
  Serial.println("  1 Click | 2 Double Click | 8 Tick-Tick Nav | 21 Press & Rel");
  Serial.println("  22 Soft Detent | 23 Hard Stop | 24 Toggle | 25 Dial Ratchet");
  Serial.println("  58 Long Press | 59 Pick Up/Drop | 60 Scroll Inertia | 61 Slider");
  Serial.println(" [impact] Impacts:");
  Serial.println("  14 Light | 16 Medium | 15 Heavy | 26 Recoil | 27 Damage");
  Serial.println("  28 Bounce | 29 Shield Block | 30 Explosion | 31 Footstep");
  Serial.println("  67 Landing / Jump Thud | 70 Attention Tap / Door Knock");
  Serial.println(" [feedback] Game Feedback:");
  Serial.println("  4 Success | 13 Warning | 5 Error | 32 Coin | 33 Level Up");
  Serial.println("  34 Unlock | 35 Combo | 36 Power Down | 18 Power-Up/Spin");
  Serial.println("  9 SOS | 50 Countdown / Low Health | 68 Reload / Click-Clack");
  Serial.println(" Waves & Forces:");
  Serial.println("  6 Breathing | 7 Fade In/Out | 3 Heartbeat | 66 Tremor/Shiver");
  Serial.println("  17 Charge & Rel | 19 Decay | 20 Double Swell | 37 Bow Draw");
  Serial.println("  38 Spring | 39 Magnet | 40 Overheat | 69 Drag");
  Serial.println(" [surface] Surfaces & Textures:");
  Serial.println("  10 Smooth | 11 Gravel | 12 Cobblestone | 64 Rumble Strip");
  Serial.println("  41 Engine Idle | 71 Engine Rev | 42 Raindrops | 43 Ice | 44 Water");
  Serial.println("  45 Sand Grit | 62 Wind | 63 Snow Crunch | 65 Wooden Bridge");
  Serial.println(" [access] Guidance:");
  Serial.println("  46 Prox Far | 47 Prox Near | 48 Turn Left | 49 Turn Right");
  Serial.println("  51 Slight Turn | 52 Sharp Turn | 53 On Course | 54 Wrong Way");
  Serial.println("  55 Arrived | 56 Obstacle | 57 U-Turn");
  Serial.println("------------------------------------------------------------");
  Serial.println("  0 -> Stop & Menu | I50 / I75 / I100 -> Intensity Scale    ");
  Serial.println("  P<0-255> -> Calibration: hold a raw PWM to find MIN_PWM   ");
  Serial.println("============================================================");
  Serial.println("Type a number (1-71) and press Enter:");
}
