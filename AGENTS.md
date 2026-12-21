# Repository Guidelines — Advanced Topics in Human Computer Interaction (ATiHCI)

Project context and technical guidelines for **Advanced Topics in Human Computer Interaction (ATiHCI)** at the **Berliner Hochschule für Technik (BHT)**.

## Technical Stack
- **Microcontrollers:** Arduino UNO, ESP32, or Raspberry Pi in `firmware/`, powered with an external DC power supply (keeping the microcontroller outside compact housings is recommended).
- **Visual / Interactive Experience:** p5.js (`software/p5js/`, recommended for 2D), Processing (`software/processing/`), Unity 3D (`software/unity/`), or Three.js.
- **3D Modelling:** Autodesk Fusion (free BHT educational license) (exported `.stl` and `.3mf` files in `cad/exports/` + optional `.f3d` source files in `cad/`), split into two hollow halves with wall-connected screw and threaded insert supports (M3 standard; M2 or M4 as needed).
- **3D Printing (Slicing):** Bambu Studio for previewing `.stl` files, checking wall thickness and wall-connected screw/insert supports, generating printer supports automatically, and exporting the `.3mf` file sent to the Bambu 3D printer.
- **Electronics Schematic:** KiCad schematic (`.kicad_sch`, `.kicad_pro`) inside `electronics/`, reviewed in browser via KiCanvas. A custom PCB is not required (breadboard and modular wiring are sufficient), but is welcome if needed.
- **Documentation & BOM:** GitBuilding (`docs/buildconf.yaml`, `docs/Parts.yaml`, `docs/*.md`), deployed to GitHub Pages via `.github/workflows/docs.yml` (with automatic PDF export via `gitbuilding build-pdf` for private submissions).

## Optional Tools (Strictly Voluntary)
- **Wokwi (Freemium — Community Plan €0/mo):** Optional browser simulator for basic Arduino/ESP32 logic only; never mandatory.
- **ROS 2 (Open Source — Optional):** Optional robotics framework (Ubuntu Linux or Windows WSL 2) for simulating robotic arms / multi-DoF mechanisms.
- **Autodesk Fusion MCP Server (Optional):** Voluntary AI CAD integration; students must still master the Fusion Timeline, 2D sketches, and core CAD tools taught in class independently.

## Canonical Milestone Titles
1. `M1: Concept Prototype`
2. `M2: Haptic & Visual Experience`
3. `M3: First iteration`
4. `M4: Mid-Term Demo`
5. `M5: Final Project Demo`
6. `M6: Final Documentation`

## Terminology
- Say **cardboard prototype**, never "low-fidelity prototype": the M1 prototype must be a physical cardboard object, so students can measure the dimensions, feel how it sits in the hand, and plan how the electronics fit inside the case.
- Say **housing** (or casing, controller, device), never "enclosure", "body" or "shell", for the physical controller case (except Autodesk Fusion commands such as `Shell` or `Split Body`).

## Editable vs. Read-Only Documentation Files
- **Project Deliverables (student-editable — modify these to document the team's controller):**
  - `docs/buildconf.yaml`: only `Title` (the project name) and `Authors` (the team name; members' names are optional)
  - `docs/concept-haptic-interaction.md` (`Concept & Haptic Interaction`)
  - `docs/electronics-software.md` (`Electronics & Haptic Cues`)
  - `docs/3d-modelling-assembly.md` (`3D Modelling & Printing`)
  - `docs/demo-results.md` (`Demo & Results`)
  - `docs/Parts.yaml` (parts catalog; the Bill of Materials `index_BOM.html` & `index_BOM.csv` is generated from the parts listed with `{Qty, Cat}` in the Project Deliverables pages)
  - `AI_USAGE.md` (mandatory AI disclosure log)
- **Course Guide files (READ-ONLY — do NOT edit during student project work):**
  - `docs/project-requirements.md`
  - `docs/haptic-categorization.md`
  - `docs/vibrotactile-design-guidelines.md`
  - `docs/vibrotactile-cues-reference.md`
  - `docs/technical-stack.md`
  - `docs/lab-components.md`
  - `docs/repository-workflow.md`
  - `docs/optional-ai-tools.md`
  - *(Optional: before publishing a final public portfolio, a team may remove these Course Guide entries from `docs/buildconf.yaml`.)*

## Institutional AI Guidelines (BHT Berlin AM 26/2026)
All work in this repository complies with [*Leitlinie für den Einsatz von Künstlicher Intelligenz in der Hochschullehre an der Berliner Hochschule für Technik (BHT)* (Amtliche Mitteilung Nr. 26/2026, PDF)](https://www.bht-berlin.de/fileadmin/oe/pressestelle/amtliche_mitteilung/2026/amtliche_mitteilung_26-2026.pdf):
1. **External AI is always voluntary (§ 9):** The full project workflow works 100% without external AI tools.
2. **Transparency & Labeling (§ 5, § 7, § 8):** Keep `AI_USAGE.md` up to date; AI outputs are not independent work (*keine Eigenleistung*) and must be verified, revised, and logged.
3. **Data Protection (§ 4):** Never commit emails or matriculation numbers to Git; team members' names are optional (`Authors` may be just the team name). Never send personal data, names included, to external AI systems.
4. **Language:** Repository and documentation are in **English** (retaining the official German title and section references to BHT AM 26/2026).
