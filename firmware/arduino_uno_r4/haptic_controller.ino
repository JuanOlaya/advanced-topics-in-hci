/*
 * Haptic Controller — Starter Firmware (Arduino UNO R4 Minima / WiFi)
 * Advanced Topics in HCI — BHT Berlin
 *
 * Serial protocol (115200 baud, newline-terminated):
 *   P,<intensity 0-255>,<duration_ms>  -> Trigger non-blocking PWM haptic pulse
 *   S<angle 0-180>                     -> Move servo actuator to target angle (also accepts S,<angle>)
 *   X                                  -> Stop all actuators
 */

#include <Servo.h>

const int HAPTIC_PWM_PIN = 9;   // PWM output to transistor/driver driving ERM/vibration motor
const int SERVO_PIN      = 6;   // Servo signal pin (power servo from external 5V + shared GND)

Servo hapticServo;

unsigned long pulseEndMs = 0;
bool pulseActive = false;
String inputBuffer = "";

void setup() {
  Serial.begin(115200);
  pinMode(HAPTIC_PWM_PIN, OUTPUT);
  analogWrite(HAPTIC_PWM_PIN, 0);

  hapticServo.attach(SERVO_PIN);
  hapticServo.write(90);

  Serial.println("READY:HAPTIC_UNO_R4");
}

void loop() {
  // Non-blocking pulse shutdown
  if (pulseActive && millis() >= pulseEndMs) {
    analogWrite(HAPTIC_PWM_PIN, 0);
    pulseActive = false;
  }

  // Read incoming Serial commands
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (inputBuffer.length() > 0) {
        handleCommand(inputBuffer);
        inputBuffer = "";
      }
    } else {
      inputBuffer += c;
    }
  }
}

void handleCommand(const String& cmd) {
  if (cmd.startsWith("P,")) {
    int firstComma = cmd.indexOf(',');
    int secondComma = cmd.indexOf(',', firstComma + 1);
    if (secondComma > firstComma) {
      int intensity = constrain(cmd.substring(firstComma + 1, secondComma).toInt(), 0, 255);
      unsigned long duration = (unsigned long)constrain(cmd.substring(secondComma + 1).toInt(), 1, 2000);
      analogWrite(HAPTIC_PWM_PIN, intensity);
      pulseEndMs = millis() + duration;
      pulseActive = true;
      Serial.println("OK:P");
    }
  } else if (cmd.startsWith("S") || cmd.startsWith("s")) {
    String val = cmd.substring(1);
    val.trim();
    if (val.startsWith(",") || val.startsWith("=") || val.startsWith(":")) {
      val = val.substring(1);
    }
    int angle = constrain(val.toInt(), 0, 180);
    hapticServo.write(angle);
    Serial.println("OK:S");
  } else if (cmd == "X") {
    analogWrite(HAPTIC_PWM_PIN, 0);
    pulseActive = false;
    Serial.println("OK:X");
  }
}
