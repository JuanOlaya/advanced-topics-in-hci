# Advanced Topics in Human Computer Interaction

Template repository for semester projects in **Advanced Topics in Human Computer Interaction (ATiHCI)** at the **Berliner Hochschule für Technik (BHT)**: a customized, 3D-printed haptic controller for a video game or interactive experience.

Use it to manage your project with GitHub milestones and issues, and to generate your documentation: fill in the pages in `docs/`, add your images and files, and push — GitHub Actions builds and publishes a site like [this one](https://juanolaya.github.io/advanced-topics-in-hci/) in your own GitHub account.

> **Full documentation & BOM:** [juanolaya.github.io/advanced-topics-in-hci](https://juanolaya.github.io/advanced-topics-in-hci/)

## Documentation Site

The [documentation site](https://juanolaya.github.io/advanced-topics-in-hci/) has two sections:

- **Course Guide (read-only):** requirements, grading, vibrotactile design guidelines, technical stack, lab components, and workflow. Read it; do not edit it. Start with [Project Requirements](https://juanolaya.github.io/advanced-topics-in-hci/project-requirements.html) and [Repository & Workflow](https://juanolaya.github.io/advanced-topics-in-hci/repository-workflow.html).
- **Project Deliverables (editable):** your team's documentation. These pages are the result of working through the issues: the issues of each milestone include documenting that stage in its page (for example, #4 for M1, #11 for M2, #17 for M3, and #26 for M6).

| Project Deliverable | Milestones |
|---|---|
| [Concept & Haptic Interaction](https://juanolaya.github.io/advanced-topics-in-hci/concept-haptic-interaction.html) | M1 |
| [Electronics & Haptic Cues](https://juanolaya.github.io/advanced-topics-in-hci/electronics-software.html) | M2 |
| [3D Modelling & Printing](https://juanolaya.github.io/advanced-topics-in-hci/3d-modelling-assembly.html) | M3 |
| [Demo & Results](https://juanolaya.github.io/advanced-topics-in-hci/demo-results.html) | M4–M6 |
| [Bill of Materials](https://juanolaya.github.io/advanced-topics-in-hci/index_BOM.html) | Generated automatically from `docs/Parts.yaml` |

Because development is iterative, update earlier pages when your concept or prototype changes.

## Set Up Your Team Repository

Do this once per team, at the start of the semester *(using GitHub is optional: if you prefer not to create a GitHub account, download this repository as a ZIP, use [BHT GitLab](https://gitlab.bht-berlin.de) or work locally, and submit your documentation PDF and files via Moodle)*:

1. **Create the repository:** click **Use this template → Create a new repository** (public or private).
2. **Add your team:** add your teammates and the lecturer under **Settings → Collaborators**.
3. **Copy milestones, labels & issues:** open **Actions → Set up milestones & issues → Run workflow**. *Use this template* copies files only, so this step creates the course milestones (`M1`–`M6`), labels, and starter issues in your repository. Running it again does not create duplicates.
4. **Publish your documentation:** public repository — set **Settings → Pages → Source** to **GitHub Actions**; every push to `main` then publishes the site. Private repository — download the `gitbuilding-pdf` artifact from **Actions** instead.
5. **Name your project:** in `docs/buildconf.yaml`, set `Title` to your project name and replace `Student Team Name` with your team name (your own names are optional: on a public site they are published online); write the name and a short overview in `docs/concept-haptic-interaction.md`. Push, then check that the GitHub Actions run succeeds.

**What is automatic, and what is not**

- **Automatic:** on every push to `main`, GitHub Actions rebuilds your site and PDF from the Markdown pages in `docs/`, builds the Bill of Materials from the parts listed in your Project Deliverables pages, and lists the `TODO:` texts left.
- **Not automatic:** a file you only add to a folder does not appear on the site. Embed photos saved in `docs/images/` with `![description](images/photo.jpg)`, and link files from the other folders with `[description](../cad/exports/housing_top.stl)`; linked files are then copied into the site.

| What | Folder |
| :--- | :--- |
| Photos & screenshots | `docs/images/` |
| Components (Bill of Materials) | `docs/Parts.yaml` |
| KiCad schematic | `electronics/` |
| Arduino / ESP32 code | `firmware/` |
| Visual / interactive experience | `software/` |
| `.stl` and `.3mf` files | `cad/exports/` |
| AI disclosure | `AI_USAGE.md` |

## Work on Your Project

1. Work through the issues milestone by milestone (`M1`–`M6`); the concept and prototype are expected to change as you iterate. Feel free to adapt the template by adding your own issues or extra milestones as your project grows.
2. Document your project in `docs/` (`concept-haptic-interaction.md`, `electronics-software.md`, `3d-modelling-assembly.md`, `demo-results.md`) and list your components in `docs/Parts.yaml`.
3. Replace every `TODO:` template text in `docs/` (highlighted in yellow on your site); none should be left when you submit.
4. Keep [`AI_USAGE.md`](AI_USAGE.md) up to date if you use optional AI tools.

Optional local preview:

```bash
pip install gitbuilding
cd docs
gitbuilding serve
```

## Repository Structure

```text
docs/              GitBuilding documentation source & BOM (Parts.yaml)
firmware/          Arduino UNO R4 / ESP32 starter code
software/          p5.js, Processing, and Unity starter projects
cad/               3D models: exports/ (.stl, .3mf) + optional Fusion .f3d
electronics/       Optional KiCad schematic & lab inventory
.github/workflows/ GitHub Actions CI/CD (GitHub Pages + PDF, milestones/issues setup)
.gitlab-ci.yml     BHT GitLab CI/CD (must stay at repo root for GitLab Pages + PDF)
```

## AI Assistance

The course was originally defined in Moodle, with its slides and assignments. [`AI_ASSISTANCE.md`](https://github.com/JuanOlaya/advanced-topics-in-hci/blob/main/AI_ASSISTANCE.md) explains how AI was used as an aid to turn it into this template.

## License

- **Code** (`firmware/`, `software/`): MIT License.
- **Hardware & Documentation** (`cad/`, `electronics/`, `docs/`): CC BY-SA 4.0.
