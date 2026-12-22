# Concept & Haptic Interaction

**Why:** A physical cardboard prototype lets you test the size, the grip, and where the electronics go before any 3D modelling.

*(TODO: Template — replace the italicized prompts and example rows below with your team's concept, related work, haptic interaction mapping, and cardboard prototype. See [Project Requirements](project-requirements.md), [Haptic Controller Categorization](haptic-categorization.md), and [Haptic Controller Cards](https://juanolaya.github.io/Haptic_Cards/index.html) for reference.)*

*(TODO: This page describes your current concept. Update it as the concept changes during the semester and record each relevant change in the Design Decision Log at the end.)*

## Project Name & Overview

- **Project Name:** *(TODO: Give your haptic controller a name. Use it as `Title` in `docs/buildconf.yaml`, and replace `Student Team Name` there with your team name; your own names are optional.)*
- **Overview:** *(TODO: In 3–4 sentences, describe your haptic controller concept, the target video game or interactive experience, your user input(s), and at least **two different kinds of haptic output**. You can also add a hero photo of your finished controller.)*

## Concept & Goal

- **Target Experience & Users:** *(TODO: Describe the video game or interactive experience and who it is designed for.)*
- **Goal (Realism or Accessibility / Usability):** *(TODO: Explain what immersion or accessibility/usability gap your haptic controller addresses.)*
- **Form Factor:** *(TODO: State whether your controller is handheld, wearable, or grounded, and describe the grip and ergonomics.)*

## Related Work

*(TODO: Write a concise Related Work section — 1 to 2 pages including images — using at least three references from Google Scholar, ACM Digital Library, IEEE Xplore, or [Haptic Controller Categorization](haptic-categorization.md). Identify what researchers or companies have done in your context, include reference images in `docs/images/`, and highlight the research gap or new use case your design addresses.)*

1. *(TODO: example)* Singhal & Schneider, 2021, [Juicy Haptic Design: Vibrotactile Embellishments Can Improve Player Experience in Games](https://doi.org/10.1145/3411764.3445463) (CHI 2021). Key takeaway: vibration that repeats what players already see improved enjoyment and immersion in games. Relevance: supports adding vibration cues that match the on-screen events of our game.
2. *(TODO: Reference 1 — Author(s), Year, Title, key takeaway and relevance to your controller.)*
3. *(TODO: Reference 2 — Author(s), Year, Title, key takeaway and relevance to your controller.)*
4. *(TODO: Reference 3 — Author(s), Year, Title, key takeaway and relevance to your controller.)*

## Haptic Interaction Mapping

*(TODO: Replace the example rows with your planned mapping between interactive/game events and at least **two different kinds of haptic output** (cutaneous and/or kinesthetic). For vibration, base each haptic cue on the 71 cues in the [Vibrotactile Design Guidelines](vibrotactile-design-guidelines.md#the-71-cues-by-category) and feel them in the [Haptic Cues Player](demo-results.md#interactive-experience-video-game).)*

| Interactive Event | Haptic Actuator | Haptic Sensation | Haptic Cue |
| :--- | :--- | :--- | :--- |
| *(TODO: example)* Wall collision | Vibration motor | Cutaneous <span class="output-tag">vibration</span> | <span class="cue-id">15</span> Heavy Impact: short, strong pulse when hitting an obstacle |
| *(TODO: example)* Picking up a heavy object | MG90S micro servo | Kinesthetic <span class="output-tag">shape</span> <span class="output-tag">motion</span> | Servo turns 45° so the lever presses against the palm while the object is held, and returns when it is released |

## Cardboard Prototype

*(TODO: Build your cardboard prototype as a physical object: it lets you measure the dimensions, feel how the controller sits in the hand, and plan how the electronics fit inside the case. Document the materials and tools you used — e.g., cardboard sheets, craft knife, hot glue gun, and digital caliper — and add 2–3 photos of your cardboard iterations in `docs/images/`, for example `docs/images/concept-prototype.jpg`.)*

| Feature | Measurement (mm) | Notes |
| :--- | :--- | :--- |
| Overall width × height × depth | *(TODO: e.g., 120 × 45 × 38)* | *(TODO: Grip comfort notes)* |
| Actuator / sensor bay | *(TODO: e.g., 30 × 20 × 15)* | *(TODO: Clearance for wires)* |
| Cable exit | *(TODO: e.g., Ø 8)* | *(TODO: Bottom / rear routing)* |

*(TODO: Refine these dimensions after testing ergonomics with your hand before modelling the 3D housing.)*

## Design Decision Log

*(TODO: Log how your concept, haptic mapping, or prototype changed after testing, peer feedback, or lecturer reviews. Add a row each time something relevant changes.)*

| Milestone | Decision / What changed | Rationale (test, peer, or lecturer feedback) |
|---|---|---|
| *(TODO: e.g., M2)* | *(TODO: e.g., replaced the second vibration motor with a servo for a kinesthetic cue)* | *(TODO: e.g., lecturer review #31: two vibration motors felt too similar)* |

*(TODO: Keep this log up to date across milestones as your prototype evolves.)*
