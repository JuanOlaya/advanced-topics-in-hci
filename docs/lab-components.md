<!-- COURSE GUIDE (READ-ONLY): Do not modify this file during student project work. -->
# Lab Components

*(Course Guide — read-only catalog; students do not need to edit this page.)*

Reference catalog of the hardware components, actuators, sensors, and tools available in the HCI Lab. Click any component to open its detailed page with specifications and supplier links. Items marked with <span style="display:inline-block;padding:1px 7px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span> are included in each team's Starter Kit.

*(Note: this page is a reference catalog and is not added to your project's BOM — only parts referenced in the Project Deliverables pages are aggregated into your unified Bill of Materials.)*

## Haptic Feedback Actuators

<style>
.act-legend {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  justify-content: space-between;
  gap: 8px;
  margin: 8px 0 12px 0;
  font-size: 0.85rem;
  color: #475569;
}
.act-legend-pills {
  display: flex;
  gap: 8px;
}
.act-grid {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(168px, 1fr));
  gap: 12px;
  margin: 10px 0 22px 0;
}
@media screen and (min-width: 1100px) {
  .act-grid {
    grid-template-columns: repeat(4, minmax(0, 1fr));
  }
}
.act-card {
  display: flex;
  flex-direction: column;
  border: 1px solid #cbd5e1;
  border-radius: 10px;
  overflow: hidden;
  background: #ffffff;
}
.act-hdr {
  background: #f1f5f9;
  border-bottom: 1px solid #e2e8f0;
  padding: 7px 10px;
  min-height: 44px;
  display: flex;
  flex-direction: column;
  justify-content: center;
}
.act-title {
  font-weight: 700;
  font-size: 0.88rem;
  color: #0f172a;
  line-height: 1.2;
}
.act-sub {
  font-size: 0.74rem;
  font-style: italic;
  color: #475569;
  line-height: 1.2;
}
.act-img {
  height: 112px;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 8px;
  background: #ffffff;
}
.act-img img {
  max-width: 100%;
  max-height: 98px;
  object-fit: contain;
  margin: 0;
}
.act-pills {
  display: flex;
  flex-wrap: wrap;
  gap: 5px;
  padding: 8px 9px 10px 9px;
  border-top: 1px solid #f1f5f9;
  margin-top: auto;
}
.act-pill {
  display: inline-block;
  padding: 2px 8px;
  border-radius: 999px;
  background: #ffffff;
  font-size: 0.72rem;
  font-weight: 600;
  line-height: 1.35;
  color: #18202c;
  white-space: nowrap;
}
.act-pill-cut { border: 1.5px solid #2870B8; color: #2870B8; background: #eff6ff; }
.act-pill-kin { border: 1.5px solid #DF6528; color: #c2410c; background: #fff7ed; }
.act-pill-in  { border: 1.5px solid #94a3b8; color: #334155; background: #f1f5f9; }
.act-pill-io  { border: 1.5px solid #f97316; color: #c2410c; background: #ffedd5; }
</style>

<div class="act-legend">
  <span>Lab haptic actuators &amp; rendered haptic sensations:</span>
  <div class="act-legend-pills">
    <span class="act-pill act-pill-cut">cutaneous</span>
    <span class="act-pill act-pill-kin">kinesthetic</span>
  </div>
</div>

<div class="act-grid">
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">vibromotor</div>
      <div class="act-sub">eccentric mass</div>
    </div>
    <div class="act-img"><img src="images/course-guide/actuators/vibromotor-eccentric.png" alt="Vibromotor eccentric mass"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-cut">vibration</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">vibromotor</div>
      <div class="act-sub">coin</div>
    </div>
    <div class="act-img"><img src="images/course-guide/actuators/vibromotor-coin.png" alt="Vibromotor coin"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-cut">vibration</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">ventilator</div>
    </div>
    <div class="act-img"><img src="images/course-guide/actuators/ventilator.png" alt="Ventilator"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-cut">thermal</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">solenoid</div>
      <div class="act-sub">electromag. push-pull</div>
    </div>
    <div class="act-img"><img src="images/course-guide/actuators/solenoid.png" alt="Solenoid push-pull"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-cut">impact</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">servo motor</div>
      <div class="act-sub">180°</div>
    </div>
    <div class="act-img"><img src="images/course-guide/actuators/servo-motor.png" alt="Servo motor 180"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-cut">stiffness</span>
      <span class="act-pill act-pill-kin">motion</span>
      <span class="act-pill act-pill-kin">shape</span>
      <span class="act-pill act-pill-kin">resistance</span>
      <span class="act-pill act-pill-kin">weight distribution</span>
      <span class="act-pill act-pill-kin">weight magnitude</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">stepper motor</div>
    </div>
    <div class="act-img"><img src="images/course-guide/actuators/stepper-motor.jpg" alt="Stepper motor"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-cut">friction</span>
      <span class="act-pill act-pill-kin">motion</span>
      <span class="act-pill act-pill-kin">resistance</span>
      <span class="act-pill act-pill-kin">weight distribution</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">motorized slider</div>
    </div>
    <div class="act-img"><img src="images/course-guide/actuators/motorized-slider.jpg" alt="Motorized slider"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-cut">stiffness</span>
      <span class="act-pill act-pill-kin">motion</span>
      <span class="act-pill act-pill-kin">resistance</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">linear actuator</div>
    </div>
    <div class="act-img"><img src="images/course-guide/actuators/linear-actuator.jpg" alt="Linear actuator"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-cut">stiffness</span>
      <span class="act-pill act-pill-kin">motion</span>
      <span class="act-pill act-pill-kin">shape</span>
      <span class="act-pill act-pill-kin">resistance</span>
      <span class="act-pill act-pill-kin">weight magnitude</span>
    </div>
  </div>
</div>

---

## Inputs

<div class="act-legend">
  <span>Lab user inputs &amp; sensing modalities:</span>
  <div class="act-legend-pills">
    <span class="act-pill act-pill-in">input</span>
    <span class="act-pill act-pill-io">input / output</span>
  </div>
</div>

<div class="act-grid">
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">button</div>
      <div class="act-sub">momentary switch</div>
    </div>
    <div class="act-img"><img src="images/course-guide/inputs/button.png" alt="Button momentary switch"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-in">digital</span>
      <span class="act-pill act-pill-in">press</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">joystick</div>
      <div class="act-sub">2-axis + push</div>
    </div>
    <div class="act-img"><img src="images/course-guide/inputs/joystick.png" alt="Joystick 2-axis + push"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-in">analog</span>
      <span class="act-pill act-pill-in">2-axis</span>
      <span class="act-pill act-pill-in">push</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">IMU</div>
      <div class="act-sub">accelerometer &amp; gyroscope</div>
    </div>
    <div class="act-img"><img src="images/course-guide/inputs/imu.png" alt="IMU accelerometer & gyroscope"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-in">I2C</span>
      <span class="act-pill act-pill-in">orientation</span>
      <span class="act-pill act-pill-in">acceleration</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">rotary encoder</div>
      <div class="act-sub">unlimited rotation</div>
    </div>
    <div class="act-img"><img src="images/course-guide/inputs/rotary-encoder.png" alt="Rotary encoder unlimited rotation"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-in">digital</span>
      <span class="act-pill act-pill-in">direction &amp; steps</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">hall encoder</div>
      <div class="act-sub">magnetic sensor</div>
    </div>
    <div class="act-img"><img src="images/course-guide/inputs/hall-encoder.png" alt="Hall encoder magnetic sensor"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-in">magnetic</span>
      <span class="act-pill act-pill-in">rotational position</span>
    </div>
  </div>
  <div class="act-card">
    <div class="act-hdr">
      <div class="act-title">DC motor &amp; hall encoder</div>
      <div class="act-sub">actuated input / output</div>
    </div>
    <div class="act-img"><img src="images/course-guide/inputs/dc-motor-hall-encoder.jpg" alt="DC motor & hall encoder actuated input / output"></div>
    <div class="act-pills">
      <span class="act-pill act-pill-io">I/O</span>
      <span class="act-pill act-pill-in">rotational position</span>
    </div>
  </div>
</div>

---

## Microcontrollers & Boards

- [Arduino UNO R4](Parts.yaml#Arduino_UNO_R4){Qty: 5, Cat: Electronics} <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span>
- [ESP32](Parts.yaml#ESP32){Qty: 2, Cat: Electronics}
- [ESP32 Extension Board](Parts.yaml#ESP32_Extension_Board){Qty: 1, Cat: Electronics}
- [Arduino UNO R4 WiFi (RA4M1 + ESP32-S3)](Parts.yaml#Arduino_UNO_R4_WiFi){Qty: 8, Cat: Electronics}
- [Electronic Fun Kit (breadboard, LEDs, resistors, potentiometers)](Parts.yaml#Electronic_Fun_Kit){Qty: 1, Cat: Electronics}

## Haptic Actuators & Audio Outputs

- [Iduino Vibration Motor Module (TC-9520268)](Parts.yaml#Vibration_Motor_Iduino){Qty: 14, Cat: Electronics} <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span>
- [MG90S Micro Servo Motor](Parts.yaml#Micro_Servo_MG90S){Qty: 3, Cat: Electronics}
- [Waveshare N20 DC Gear Motor with Hall Encoder](Parts.yaml#N20_Gear_Motor_Encoder){Qty: 3, Cat: Electronics}
- [Mono Enclosed Speaker (3W, 4 Ohm)](Parts.yaml#Mono_Speaker_3W){Qty: 2, Cat: Electronics}
- [Mini Fan 25×25×7 mm (5V DC, Dupont)](Parts.yaml#Fan_25mm_5V){Qty: 7, Cat: Electronics}
- [Mini Fan 30×30×7 mm (5V DC, Dupont)](Parts.yaml#Fan_30mm_5V){Qty: 7, Cat: Electronics}
- [Vibration Motor 11 × 6 × 4.6 mm](Parts.yaml#Vibration_Motor_11x6mm){Qty: 5, Cat: Electronics}
- [Mini Vibration Motor (unbalanced mass, type C)](Parts.yaml#Vibration_Motor_Mini_C){Qty: 11, Cat: Electronics}
- [Mini Vibration Motor (unbalanced mass, type D)](Parts.yaml#Vibration_Motor_Mini_D){Qty: 3, Cat: Electronics}
- [Mini Vibration Motor (unbalanced mass, type F)](Parts.yaml#Vibration_Motor_Mini_F){Qty: 5, Cat: Electronics}
- [Vibration Motor 12 V, Ø 28 mm (unbalanced mass)](Parts.yaml#Vibration_Motor_12V_28mm){Qty: 2, Cat: Electronics}
- [Vibration Motor 3 V, 150 mA, 10,000 rpm](Parts.yaml#Vibration_Motor_3V_150mA){Qty: 1, Cat: Electronics}
- [DC Vibration Motor 2.4 V, 100 mA, 13,000 rpm](Parts.yaml#Vibration_Motor_2V4_100mA){Qty: 1, Cat: Electronics}
- [DC Vibration Motor 2.7 V, 65 mA, 14,000 rpm (SMD)](Parts.yaml#Vibration_Motor_2V7_65mA_SMD){Qty: 1, Cat: Electronics}
- [Fan 30 × 30 × 10 mm (developer boards)](Parts.yaml#Fan_30mm_10mm_Reichelt){Qty: 5, Cat: Electronics}
- [Fan 40 × 40 × 20 mm (PWM controllable)](Parts.yaml#Fan_40mm_PWM){Qty: 2, Cat: Electronics}
- [PWM Servo Motor up to 20 kg·cm](Parts.yaml#Servo_20kg){Qty: 8, Cat: Electronics}
- [Stepper Motor NEMA 17 (1.8°, 1.5 A, 3.3 V)](Parts.yaml#Stepper_NEMA17){Qty: 1, Cat: Electronics}
- [Modelcraft Gear Motor 12 V, 5:1](Parts.yaml#Gear_Motor_12V_Modelcraft){Qty: 1, Cat: Electronics}
- [DC Motor 41.3 mm, 6 V DC (RF-370)](Parts.yaml#DC_Motor_370_6V){Qty: 1, Cat: Electronics}
- [385 DC Motor (6–24 V)](Parts.yaml#DC_Motor_385){Qty: 1, Cat: Electronics}

## User Inputs & Sensors

- [Joy-it COM-KY040RE Rotary Encoder](Parts.yaml#Rotary_Encoder_KY040){Qty: 1, Cat: Electronics}
- [Adafruit BNO055 9-DOF IMU (STEMMA QT)](Parts.yaml#IMU_BNO055){Qty: 3, Cat: Electronics}
- [Seeed Grove Round Pressure Sensor (FSR402)](Parts.yaml#Force_Sensor_FSR402){Qty: 2, Cat: Electronics}
- [Slide Potentiometer Mono 10 kOhm Linear](Parts.yaml#Slide_Potentiometer_10k){Qty: 1, Cat: Electronics}
- [Fader Knob (Ribbed T-Lever, White)](Parts.yaml#Fader_Knob_White){Qty: 1, Cat: Electronics}
- [Slide Potentiometer Breakout Module (3.3–5V, 2x 5 kOhm)](Parts.yaml#Slide_Potentiometer_Module){Qty: 2, Cat: Electronics}
- [Panel-Mount Push Button 16mm](Parts.yaml#Panel_Push_Button_16mm){Qty: 1, Cat: Electronics}
- [Emergency Stop Switch (TRU Components)](Parts.yaml#Emergency_Stop_Switch){Qty: 1, Cat: Electronics}
- [Tactile Push Button 12x12mm (H=7.3mm)](Parts.yaml#Tactile_Push_Button_12mm){Qty: 45, Cat: Electronics}
- [Button Cap Ø13mm — Yellow](Parts.yaml#Button_Cap_Yellow){Qty: 15, Cat: Electronics}
- [Button Cap Ø13mm — Red](Parts.yaml#Button_Cap_Red){Qty: 15, Cat: Electronics}
- [Button Cap Ø13mm — Black](Parts.yaml#Button_Cap_Black){Qty: 15, Cat: Electronics}
- [Arcade Joystick 8-Way (78.2 mm, red)](Parts.yaml#Arcade_Joystick_8way){Qty: 1, Cat: Electronics}
- [Joystick Module (2-axis + push)](Parts.yaml#Joystick_Module){Qty: 8, Cat: Electronics}
- [Arcade Button with Microswitch — Red](Parts.yaml#Arcade_Button_Red){Qty: 5, Cat: Electronics}
- [Arcade Button with Microswitch — Blue](Parts.yaml#Arcade_Button_Blue){Qty: 5, Cat: Electronics}
- [Arcade Button with Microswitch — Yellow](Parts.yaml#Arcade_Button_Yellow){Qty: 5, Cat: Electronics}
- [Arcade Button with Microswitch — White](Parts.yaml#Arcade_Button_White){Qty: 5, Cat: Electronics}
- [Arcade Button with Microswitch — Black](Parts.yaml#Arcade_Button_Black){Qty: 5, Cat: Electronics}
- [Arcade Button with Microswitch — Green](Parts.yaml#Arcade_Button_Green){Qty: 5, Cat: Electronics}
- [Push Switch 1A-250V, 1× On (red)](Parts.yaml#Push_Switch_1A_Red){Qty: 5, Cat: Electronics}
- [Push Button 0.1A-24VAC, 1× On (red)](Parts.yaml#Push_Button_0_1A_Red){Qty: 5, Cat: Electronics}
- [Push Switch 0.2A-60VDC, 1× On (red)](Parts.yaml#Push_Switch_0_2A_Red){Qty: 5, Cat: Electronics}
- [Multimec Push Button (no LED, PCB mount)](Parts.yaml#Multimec_Button){Qty: 25, Cat: Electronics}
- [Cap for Multimec 3F Button — Round, Red](Parts.yaml#Multimec_Cap_Red){Qty: 5, Cat: Electronics}
- [Cap for Multimec 3F Button — Round, Yellow](Parts.yaml#Multimec_Cap_Yellow){Qty: 5, Cat: Electronics}
- [Cap for Multimec 3F Button — Round, Green](Parts.yaml#Multimec_Cap_Green){Qty: 5, Cat: Electronics}
- [Cap for Multimec 3F Button — Round, Blue](Parts.yaml#Multimec_Cap_Blue){Qty: 5, Cat: Electronics}
- [Cap for Multimec 3F Button — Round, Black](Parts.yaml#Multimec_Cap_Black){Qty: 5, Cat: Electronics}
- [Coded Rotary Switch Module](Parts.yaml#Coded_Rotary_Switch){Qty: 2, Cat: Electronics}
- [AS5048A Magnetic Rotary Encoder (PWM / SPI)](Parts.yaml#Magnetic_Encoder_AS5048A){Qty: 1, Cat: Electronics}
- [Adafruit 9-DOF LSM9DS1 IMU (STEMMA QT)](Parts.yaml#IMU_LSM9DS1){Qty: 1, Cat: Electronics}

## Motor Drivers, Power & Passive Components

- [TB6612FNG Dual Motor Driver](Parts.yaml#Motor_Driver_TB6612FNG){Qty: 2, Cat: Electronics}
- [Adafruit MOSFET Driver Breakout (AO3406 + 1N4007)](Parts.yaml#MOSFET_Driver_Adafruit){Qty: 1, Cat: Electronics}
- [I2C Logic Level Converter (3.3V / 5V)](Parts.yaml#I2C_Level_Converter){Qty: 1, Cat: Electronics}
- [2N2222A NPN Bipolar Transistor](Parts.yaml#Transistor_2N2222A){Qty: 23, Cat: Electronics}
- [1N4148 Switching Diode](Parts.yaml#Diode_1N4148){Qty: 3, Cat: Electronics}
- [Metal Film Resistor 680 Ohm](Parts.yaml#Resistor_680_Ohm){Qty: 3, Cat: Electronics}
- [Electrolytic Capacitor 1000 uF 16V](Parts.yaml#Capacitor_1000uF){Qty: 1, Cat: Electronics}
- [Electrolytic Capacitor 470 uF 25V](Parts.yaml#Capacitor_470uF){Qty: 3, Cat: Electronics}
- [External DC Power Supply](Parts.yaml#External_Power_Supply){Qty: 1, Cat: Electronics}
- [Half-Size Solderless Breadboard](Parts.yaml#Breadboard_400){Qty: 1, Cat: Electronics}
- [L298N Dual H-Bridge Motor Driver Module](Parts.yaml#Motor_Driver_L298N){Qty: 10, Cat: Electronics}
- [Makeblock MegaPi Stepper Motor Driver V1 (DRV8825)](Parts.yaml#Stepper_Driver_MegaPi_DRV8825){Qty: 2, Cat: Electronics}
- [DC Barrel Jack Coupler 5.5×2.1 mm (Screw Terminal)](Parts.yaml#DC_Barrel_Jack_Terminal){Qty: 10, Cat: Electronics}
- [Flat Receptacle 2.8 mm, Partially Insulated, Red (100 pcs)](Parts.yaml#Flat_Receptacle_2_8mm){Qty: 1, Cat: Electronics}
- [Heat-Shrink Tubing Assortment (2:1, 160 pcs)](Parts.yaml#Heat_Shrink_Assortment){Qty: 1, Cat: Material}
- [Pin Jumper Wire Set](Parts.yaml#Jumper_Wires_Kit){Qty: 5, Cat: Electronics} <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span>
- [USB-C Data Cable](Parts.yaml#USB_C_Data_Cable){Qty: 5, Cat: Electronics} <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span>
- [Arduino Motor Shield (L298)](Parts.yaml#Arduino_Motor_Shield_L298){Qty: 8, Cat: Electronics}
- [Stepper Motor Driver ST-A4988](Parts.yaml#Stepper_Driver_A4988){Qty: 1, Cat: Electronics}
- [DRV8825 StepStick Stepper Motor Driver](Parts.yaml#Stepper_Driver_DRV8825_StepStick){Qty: 1, Cat: Electronics}
- [Lab Power Supply 1–32 V, 0–15 A (programmable)](Parts.yaml#Lab_Power_Supply_32V_15A){Qty: 1, Cat: Electronics}
- [12 V / 6 A DC Power Supply (Peltier module)](Parts.yaml#Power_Supply_12V_6A){Qty: 2, Cat: Electronics}
- [Delock 65421 DC Jack 5.5 mm to 2-Wire Adapter](Parts.yaml#DC_Jack_Adapter_Delock){Qty: 2, Cat: Electronics}
- [Metal Film Resistor 220 Ohm (0207, 0.6 W)](Parts.yaml#Resistor_220_Ohm){Qty: 20, Cat: Electronics}
- [Solderless Breadboard (830 tie-points)](Parts.yaml#Breadboard_830){Qty: 12, Cat: Electronics}
- [Renkforce Jumper Wires M-M, 30 cm (40 pcs)](Parts.yaml#Jumper_Wires_MM_30cm){Qty: 5, Cat: Electronics}
- [Renkforce Jumper Wires M-F, 30 cm (40 pcs)](Parts.yaml#Jumper_Wires_MF_30cm){Qty: 6, Cat: Electronics}
- [Renkforce Jumper Wires F-F, 30 cm (40 pcs)](Parts.yaml#Jumper_Wires_FF_30cm){Qty: 2, Cat: Electronics}
- [Renkforce Jumper Wires M-M, 60 cm (40 pcs)](Parts.yaml#Jumper_Wires_MM_60cm){Qty: 3, Cat: Electronics}
- [Renkforce Jumper Wires M-F, 60 cm (40 pcs)](Parts.yaml#Jumper_Wires_MF_60cm){Qty: 3, Cat: Electronics}
- [Renkforce Jumper Wires F-F, 60 cm (40 pcs)](Parts.yaml#Jumper_Wires_FF_60cm){Qty: 2, Cat: Electronics}
- [Breadboard to JST GH Cable, 6-Pin (1.25 mm pitch)](Parts.yaml#Cable_JST_GH_6pin){Qty: 4, Cat: Electronics}
- [JR Servo Cable 3 × 0.25 mm², 10 m (twisted)](Parts.yaml#Cable_JR_Twisted_10m){Qty: 5, Cat: Material}
- [JR Servo Cable 3 × 0.25 mm², 10 m (flat)](Parts.yaml#Cable_JR_Flat_10m){Qty: 1, Cat: Material}
- [Mcdodo CA-4770 USB-C to USB-C Cable (65 W, 1.2 m)](Parts.yaml#USB_C_Cable_Mcdodo){Qty: 4, Cat: Electronics}
- [USB Cable USB-A / USB-C to USB-C (black)](Parts.yaml#USB_Charging_Cable_A_C){Qty: 8, Cat: Electronics}
- [Test Lead 1.0 mm², 1.0 m, Red (shrouded)](Parts.yaml#Test_Lead_Red){Qty: 1, Cat: Tool}
- [Test Lead 1.0 mm², 1.0 m, Black (shrouded)](Parts.yaml#Test_Lead_Black){Qty: 1, Cat: Tool}
- [Joy-it Alligator Clip Cables (COM-KROKO-50)](Parts.yaml#Alligator_Clips_Joyit){Qty: 1, Cat: Electronics}

## Fasteners & Mechanical Parts

- [M3 x 10 mm Machine Screw (Standard)](Parts.yaml#M3_Screw_10mm){Qty: 70, Cat: Fastener} <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span>
- [M3 Heat-Set Brass Threaded Insert (Standard)](Parts.yaml#M3_Threaded_Insert){Qty: 1, Cat: Fastener} <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span>
- [M2 Machine Screw & Heat-Set Threaded Insert (Optional)](Parts.yaml#M2_Screw_And_Insert){Qty: 1, Cat: Fastener}
- [M4 Machine Screw & Heat-Set Threaded Insert (Optional)](Parts.yaml#M4_Screw_And_Insert){Qty: 1, Cat: Fastener}
- [M3 × 6 mm Socket Head Cap Screw (DIN 912, blackened)](Parts.yaml#M3_Screw_6mm){Qty: 70, Cat: Fastener}
- [M3 × 8 mm Socket Head Cap Screw (DIN 912, blackened)](Parts.yaml#M3_Screw_8mm){Qty: 70, Cat: Fastener}
- [M3 × 16 mm Socket Head Cap Screw (DIN 912, blackened)](Parts.yaml#M3_Screw_16mm){Qty: 70, Cat: Fastener}
- [M3 × 5 mm Cheese Head Screw (Phillips PH1)](Parts.yaml#M3_Screw_5mm_Phillips){Qty: 30, Cat: Fastener}
- [M3 × 16 mm Countersunk Screw (hex socket, blackened)](Parts.yaml#M3_Screw_16mm_Countersunk){Qty: 30, Cat: Fastener}
- [M3 Hex Nut (DIN 934, stainless A2, 100 pcs)](Parts.yaml#M3_Hex_Nut){Qty: 1, Cat: Fastener}
- [M2.5 × 10 mm Cheese Head Screw (Phillips PH1)](Parts.yaml#M2_5_Screw_10mm){Qty: 30, Cat: Fastener}
- [M2.5 × 3 mm Countersunk Screw (Phillips PH1, blackened)](Parts.yaml#M2_5_Screw_3mm_Countersunk){Qty: 30, Cat: Fastener}
- [M2.5 Hex Nut (H 2 mm, 5 mm)](Parts.yaml#M2_5_Hex_Nut){Qty: 60, Cat: Fastener}
- [Shaft Coupling 6 mm (Aluminium)](Parts.yaml#Shaft_Coupling_6mm){Qty: 1, Cat: Fastener}
- [Makeblock Mounting Flange for Ø 4 mm Shaft (2 pcs)](Parts.yaml#Mounting_Flange_4mm_Makeblock){Qty: 1, Cat: Fastener}

## Tools & Measurement

- [Digital Multimeter](Parts.yaml#Digital_Multimeter){Qty: 2, Cat: Tool} <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span>
- [Digital Caliper](Parts.yaml#Digital_Caliper){Qty: 1, Cat: Tool} <span style="display:inline-block;padding:1px 7px;margin-left:6px;font-size:0.78em;font-weight:600;border-radius:10px;background:#e6f4ea;color:#137333;border:1px solid #a8dab5;vertical-align:middle;">starter kit</span>
- [Battery-Powered Soldering Iron](Parts.yaml#Soldering_Iron){Qty: 2, Cat: Tool}
- [Hot Glue Gun](Parts.yaml#Hot_Glue_Gun){Qty: 1, Cat: Tool}
- [Craft Knife & Cutting Mat](Parts.yaml#Craft_Knife){Qty: 1, Cat: Tool}
- [M3 Hex / Phillips Screwdriver](Parts.yaml#Screwdriver_Hex){Qty: 1, Cat: Tool}
- [PCE ESI-100 Cordless Soldering Iron (0–480 °C, 8 W)](Parts.yaml#Soldering_Iron_PCE_ESI100){Qty: 2, Cat: Tool}
- [PCE-DT 50 Tachometer](Parts.yaml#Tachometer_PCE_DT50){Qty: 1, Cat: Tool}
- [PCE-PFG 100 Durometer](Parts.yaml#Durometer_PCE_PFG100){Qty: 1, Cat: Tool}
- [KNIPEX 97 21 215 C Crimping Pliers](Parts.yaml#Crimping_Pliers_Knipex){Qty: 1, Cat: Tool}
- [Phillips Screwdriver PH0 (50 mm blade)](Parts.yaml#Screwdriver_Phillips_PH0){Qty: 2, Cat: Tool}
- [UNI-T UT131B Digital Multimeter](Parts.yaml#Multimeter_UNI_T_UT131B){Qty: 5, Cat: Tool}
- [Caliper 150 mm (analog / digital, plastic)](Parts.yaml#Caliper_Plastic_150mm){Qty: 2, Cat: Tool}

## Example Suppliers (Non-Exhaustive)

The supplier links in `Parts.yaml` are provided solely as technical references (dimensions, datasheets, and part numbers) for components stocked in the HCI Lab. Teams are not required to purchase components and may source equivalent parts from any vendor of their choice.

Examples of electronics and hardware distributors used for lab inventory (listed alphabetically, no affiliation or endorsement):

- [BerryBase](https://www.berrybase.de)
- [Conrad](https://www.conrad.de)
- [Reichelt](https://www.reichelt.de)
- [Roboter-Bausatz](https://www.roboter-bausatz.de)
