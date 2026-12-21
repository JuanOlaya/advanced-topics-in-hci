/*
 * Haptic Controller — Processing Host Starter
 * Press '1' for a crisp click, '2' for a strong pulse, '0' to stop.
 */

import processing.serial.*;

Serial port;
String lastSent = "None";

void setup() {
  size(480, 260);
  println("Available serial ports:");
  printArray(Serial.list());

  if (Serial.list().length > 0) {
    // Update index [0] to match your Arduino UNO R4 / ESP32 port
    port = new Serial(this, Serial.list()[0], 115200);
  }
}

void draw() {
  background(24);
  fill(240);
  textSize(18);
  text("Haptic Controller — Processing Host", 24, 48);
  textSize(14);
  text("Press [1]: Short click (P,180,40)", 24, 96);
  text("Press [2]: Strong pulse (P,255,150)", 24, 124);
  text("Press [3]: Servo center (S90)", 24, 152);
  text("Press [0]: Stop (X)", 24, 180);
  fill(120, 220, 160);
  text("Last command: " + lastSent, 24, 224);
}

void sendCmd(String cmd) {
  lastSent = cmd;
  if (port != null) {
    port.write(cmd + "\n");
  }
}

void keyPressed() {
  if (key == '1') sendCmd("P,180,40");
  else if (key == '2') sendCmd("P,255,150");
  else if (key == '3') sendCmd("S90");
  else if (key == '0') sendCmd("X");
}
