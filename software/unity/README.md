# Unity 3D Host Project (Optional Alternative)

Use this folder if your team builds the visual/interactive experience in **Unity 3D** instead of **Processing** or **p5.js**.

## Connecting Unity to Arduino / ESP32

- Use `System.IO.Ports.SerialPort` (set **API Compatibility Level** to `.NET Framework` in *Project Settings → Player*) or a lightweight open-source Unity serial package such as **Ardity**.
- Match the baud rate (`115200`) and serial protocol defined in `firmware/arduino_uno_r4/starter_haptic_controller/starter_haptic_controller.ino` or `firmware/esp32/haptic_controller_esp32.ino`.
- Make sure `.gitignore` excludes `Library/`, `Temp/`, `Obj/`, and `Builds/` so only Unity project sources (`Assets/`, `Packages/`, `ProjectSettings/`) are committed.
