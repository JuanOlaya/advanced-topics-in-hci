<!-- COURSE GUIDE (READ-ONLY): Do not modify this file during student project work. -->
# Project Requirements

*(Course Guide — read-only; students do not need to edit this page.)*

Every semester project in **Advanced Topics in Human Computer Interaction (ATiHCI)** must fulfill the following core requirements:

- **Goal:** Improve realism or usability / accessibility (including for people with disabilities) in a video game or interactive experience.
- **Haptic Output:** Implement a minimum of **two different kinds of haptic output** (cutaneous and/or kinesthetic — see [Haptic Controller Categorization](haptic-categorization.md)).
- **User Input:** Include at least one user input (e.g., button, joystick, rotary encoder, or IMU).
- **Interaction Mapping:** Map interactive / game mechanics to distinct haptic cues.
- **Microcontroller, Power & Software:** Arduino UNO, ESP32, or Raspberry Pi powered with an external power supply (keeping the microcontroller outside the device is recommended, especially for compact controllers, to avoid unnecessary integration complexity) + p5.js (recommended for 2D — runs online in the browser and connects to the haptic device via WebSerial) / Processing (2D), or Unity 3D / Three.js (3D).
- **Physical Housing & Mounting:** Customized, modular (two hollow halves), and 3D printed — handheld, wearable (compact), or grounded. The parts the user interacts with (inputs and haptic actuators) must be inside the housing. The microcontroller (Arduino, ESP32) and other components not needed for the interaction (e.g. motor drivers, power supply) may stay outside the housing, connected by a cable. All components mounted inside the housing (such as vibration motors, servos, and sensors) and the two housing halves must be fastened with screws and threaded inserts (M3 is the standard, M2 or M4 may also be used as needed).
- **Team Size:** Individual or up to 3 students per group.
- **Sound Feedback** <span style="display:inline-block;padding:1px 7px;margin-left:4px;font-size:0.78em;font-weight:600;border-radius:10px;background:#fef3c7;color:#92400e;border:1px solid #fcd34d;vertical-align:middle;">optional</span> — *(Recommended)* Add synchronized audio cues in your video game or interactive experience to complement the visual and haptic feedback for a stronger multisensory experience.

## Grading & Delivery Guidelines

Development is iterative: your concept and prototype are expected to change from milestone to milestone. Each milestone builds on what you learned from testing, peer feedback, and lecturer reviews, so changing the concept, haptic mapping, or housing after a review is normal. Document what changed and why (see the Concept Changes log in [Concept & Haptic Interaction](concept-haptic-interaction.md)).

Project development is tracked using **GitHub Milestones & Issues** (`M1`–`M6`), alongside the course exam:

<table class="bom-table">
  <thead>
    <tr>
      <th>Milestone / Assessment</th>
      <th>Focus</th>
      <th class="bom-qty">Grade Weight</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/1" target="_blank" rel="noopener">M1: Concept Prototype</a></td>
      <td>Concept, Related Work, haptic mapping, and cardboard prototype</td>
      <td class="bom-qty" rowspan="3" style="vertical-align:middle;border-left:1px solid #e2e8f0;background:#f8fafc;">20%</td>
    </tr>
    <tr>
      <td><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/2" target="_blank" rel="noopener">M2: Haptic &amp; Visual Experience</a></td>
      <td>Initial BOM (<code>Parts.yaml</code>), breadboard wiring, haptic cues, and visual connection</td>
    </tr>
    <tr>
      <td><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/3" target="_blank" rel="noopener">M3: First iteration</a></td>
      <td>First 3D-printed housing (two hollow halves, M3 inserts/screws) &amp; working features</td>
    </tr>
    <tr style="background:#fffbeb;">
      <td>Exam</td>
      <td>Course exam</td>
      <td class="bom-qty">20%</td>
    </tr>
    <tr>
      <td><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/4" target="_blank" rel="noopener">M4: Mid-Term Demo</a></td>
      <td>Integrated prototype (electronics inside 3D-printed housing + tuned cues) live demo</td>
      <td class="bom-qty">30%</td>
    </tr>
    <tr>
      <td><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/5" target="_blank" rel="noopener">M5: Final Project Demo</a></td>
      <td>Final 3D-printed controller, max. 10-minute live demo (slides optional) &amp; peer testing</td>
      <td class="bom-qty">20%</td>
    </tr>
    <tr>
      <td><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/6" target="_blank" rel="noopener">M6: Final Documentation</a></td>
      <td>Complete GitBuilding docs, unified BOM, required photos, demo video &amp; <code>AI_USAGE.md</code></td>
      <td class="bom-qty">10%</td>
    </tr>
    <tr style="background:#f1f5f9;font-weight:700;">
      <td colspan="2">Total</td>
      <td class="bom-qty">100%</td>
    </tr>
  </tbody>
</table>

- **Before you submit:** Replace every `TODO:` template text in the Project Deliverables pages; the latest Actions run should list none (see [Repository & Workflow](repository-workflow.md)).
- **Public delivery:** Publish this GitBuilding site on GitHub Pages (optional: itch.io showcase or PDF).
- **Private delivery (no online publication):** Download the auto-generated `gitbuilding-pdf` artifact from GitHub Actions (or run `gitbuilding build-pdf` locally) and submit the PDF via Moodle.
- **GitHub is optional (BHT internal alternative):** Creating a GitHub account is not mandatory. If you prefer not to use GitHub, download this template repository as a ZIP archive (no account required), use the university's internal [BHT GitLab](https://gitlab.bht-berlin.de) or work locally, and submit your documentation PDF and project files via Moodle.
