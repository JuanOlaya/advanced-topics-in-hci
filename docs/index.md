# Advanced Topics in Human Computer Interaction

Course guide and project documentation template for designing, prototyping, and documenting a custom haptic controller in Advanced Topics in Human Computer Interaction (ATiHCI) at the Berliner Hochschule für Technik (BHT).

## Course Guide *(Read-Only)*

Do not edit these reference pages during the semester (optional: remove them from `docs/buildconf.yaml` before publishing a standalone portfolio):

- **Requirements & Grading:** [Project Requirements](project-requirements.md)
- **Vibrotactile Design Guidelines:** [Vibrotactile Design Guidelines](vibrotactile-design-guidelines.md) (Apple, Google, Meta, Microsoft, Razer, and the 71 cues of `vibrotactile_cues_manager.ino`)
- **Haptics Taxonomy:** [Haptic Controller Categorization](haptic-categorization.md) and [Haptic Controller Cards](https://juanolaya.github.io/Haptic_Cards/index.html)
- **Tools & Workflows:** [Technical Stack](technical-stack.md) (core tools and Fusion/GLASBOX/Serial workflows)
- **Lab Hardware:** [Lab Components](lab-components.md) (and `electronics/inventory.md` for the Starter Kit checklist)
- **Git, CI/CD & Automatic BOM:** [Repository & Workflow](repository-workflow.md)
- **Optional Tools & AI:** [Optional Tools & AI](optional-ai-tools.md) (Wokwi, ROS 2, and BHT Berlin AI guidelines)

## Project Deliverables *(Editable)*

These pages are the result of working through the GitHub issues: the issues of each milestone include documenting that stage here, and earlier pages are updated as the concept and prototype change. Edit these pages and `docs/Parts.yaml` to document your controller. GitBuilding automatically aggregates every referenced part into the unified [Bill of Materials]{BOM}:

- [Concept & Haptic Interaction](concept-haptic-interaction.md){step} — Project name & overview, concept & goal, Related Work, Haptic Interaction Mapping table, and cardboard prototype.
- [Electronics & Haptic Cues](electronics-software.md){step} — Electronic components (`Parts.yaml`), wiring, optional KiCad schematic, Haptic Cue Library, Arduino code, and visual/interactive prototype.
- [3D Modelling & Printing](3d-modelling-assembly.md){step} — Autodesk Fusion 3D model (two hollow halves, M3 screws & threaded inserts), Bambu Studio slicing, 3D printing, and internal assembly.
- [Bill of Materials]{BOM} — Unified hardware table and downloadable CSV automatically generated from `docs/Parts.yaml` and the pages above.
- [Demo & Results](demo-results.md){step} — Final photos (hands-on interaction + internal hardware), demo video, peer-testing observations, GLASBOX credit, and `AI_USAGE.md`.
