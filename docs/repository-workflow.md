<!-- COURSE GUIDE (READ-ONLY): Do not modify this file during student project work. -->
# Repository & Workflow

*(Course Guide — read-only; students do not need to edit this page.)*

This guide explains how to set up your team repository, manage project development with GitHub Issues & Milestones, and publish your documentation and unified Bill of Materials automatically via CI/CD (Continuous Integration / Continuous Deployment — an automated workflow that rebuilds and publishes your site on every push).

## Repository & Team Workflow (Git & GitHub)

- **Start from the Template & Enable Pages:** Click **Use this template → Create a new repository** (public or private), then run **Actions → Set up milestones & issues → Run workflow** once to copy the course milestones, labels, and issues (see below). For public repositories, enable **Settings → Pages → Source: GitHub Actions** once so your documentation publishes automatically on every push. (If you forked the repository instead of using the template, also open the **Actions** tab and enable workflows. For private repositories, download the `gitbuilding-pdf` artifact from GitHub Actions instead.)
- **Without a GitHub Account (BHT Internal Alternative):** Using GitHub is optional. If you prefer not to create an external GitHub account, download the repository as a ZIP (no account required), import it into the university's internal [BHT GitLab](https://gitlab.bht-berlin.de) (the included `.gitlab-ci.yml` automatically builds GitLab Pages and the PDF artifact on every push) or work locally, and submit your documentation PDF and project files via Moodle.
- **Project Development with Issues & Milestones:** Track development tasks across Milestones `M1`–`M6` using GitHub Issues and the templates in `.github/ISSUE_TEMPLATE/`. Assign tasks across your team (1–3 students), commit in small focused steps, and reference issues in commit messages (e.g., `Closes #12`).
- **Media & File Hygiene:** Never commit large video or audio files (`.mp4`, `.mov`, `.wav` are ignored in `.gitignore` — upload demo videos to YouTube unlisted, Vimeo, or BHT Cloud and link them in `docs/demo-results.md`). Keep photos in `docs/images/` reasonably compressed (`< 1 MB` `.jpg`/`.png`) and store exported `.stl` files, sliced `.3mf` print files, and optional `.f3d` Fusion source files neatly in `cad/`.
- **Data Protection & `AI_USAGE.md` (BHT AM 26/2026 § 4, § 7–8):** Never commit personal data (emails, matriculation numbers, or identifiable raw participant recordings/photos) to Git. If your team uses optional AI tools, update `AI_USAGE.md` continuously throughout the semester rather than reconstructing it at the end.

## Milestones & Issues

The course repository defines six Milestones (`M1`–`M6`), labels, and a starter set of GitHub Issues covering the full semester workflow. *Use this template* copies files only, not milestones, labels, or issues, so run the **Set up milestones & issues** workflow once (**Actions → Set up milestones & issues → Run workflow**, defined in `.github/workflows/setup-project.yml`) to copy them into your team repository. Running it again skips anything that already exists. Use the issues as a checklist: assign them and close them as you progress — GitHub automatically tracks each milestone's completion percentage (`closed / total` issues) in your team repository's **Milestones** tab. Browse all [Milestones](https://github.com/JuanOlaya/advanced-topics-in-hci/milestones) and [Issues](https://github.com/JuanOlaya/advanced-topics-in-hci/issues) on GitHub. Click a milestone row to expand its issues.

The milestones are iterations, not one-way steps: when testing, peer feedback, or a lecturer review (issues labelled `lecturer-review`) changes your concept or prototype, open an issue with the *Iteration / Tuning* template and update the affected documentation. You are also free to adapt this template repository to your team's workflow — add your own issues, sub-tasks, or extra milestones as your project evolves.

<table class="bom-table ms-table">
  <thead>
    <tr>
      <th>Milestone</th>
      <th class="bom-qty">Issue</th>
      <th>Task</th>
    </tr>
  </thead>
  <tbody class="ms-group">
    <tr class="ms-head"><td colspan="3"><div class="ms-headwrap"><label><input type="checkbox" aria-label="Show issues for M1: Concept Prototype"><strong>M1: Concept Prototype</strong><span class="ms-count">5 issues</span></label><a class="ms-gh" href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/1" target="_blank" rel="noopener" title="Open milestone on GitHub">GitHub ↗</a></div></td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/1" target="_blank" rel="noopener">#1</a></td><td>Define haptic controller concept &amp; goal (realism or accessibility/usability)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/2" target="_blank" rel="noopener">#2</a></td><td>Review related work &amp; define haptic mapping (two haptic outputs, one input)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/3" target="_blank" rel="noopener">#3</a></td><td>Build cardboard prototype (handheld / wearable / grounded form factor &amp; ergonomics)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/4" target="_blank" rel="noopener">#4</a></td><td>Document Milestone 1 (docs/concept-haptic-interaction.md)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/30" target="_blank" rel="noopener">#30</a></td><td>Discuss initial concept &amp; haptic mapping with the lecturer</td></tr>
  </tbody>
  <tbody class="ms-group">
    <tr class="ms-head"><td colspan="3"><div class="ms-headwrap"><label><input type="checkbox" aria-label="Show issues for M2: Haptic &amp; Visual Experience"><strong>M2: Haptic &amp; Visual Experience</strong><span class="ms-count">10 issues</span></label><a class="ms-gh" href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/2" target="_blank" rel="noopener" title="Open milestone on GitHub">GitHub ↗</a></div></td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/5" target="_blank" rel="noopener">#5</a></td><td>Create initial Bill of Materials (BOM) in docs/Parts.yaml</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/6" target="_blank" rel="noopener">#6</a></td><td>Wire input &amp; at least two haptic actuators on breadboard (Arduino UNO R4 / ESP32)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/7" target="_blank" rel="noopener">#7</a></td><td>Draw KiCad wiring schematic (.kicad_sch) &amp; verify in KiCanvas (Optional)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/8" target="_blank" rel="noopener">#8</a></td><td>Write Arduino / ESP32 sketch for inputs, actuators &amp; serial communication</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/9" target="_blank" rel="noopener">#9</a></td><td>Build initial visual/interactive prototype (Processing / p5.js / Unity / Three.js) with events &amp; collisions</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/10" target="_blank" rel="noopener">#10</a></td><td>Connect Processing / p5.js / Unity / Three.js &lt;-&gt; Arduino / ESP32 (bidirectional Serial / WebSerial)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/11" target="_blank" rel="noopener">#11</a></td><td>Document Milestone 2 (docs/electronics-software.md)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/19" target="_blank" rel="noopener">#19</a></td><td>Design &amp; tune distinct haptic cues mapped to interactive mechanics</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/29" target="_blank" rel="noopener">#29</a></td><td>Check &amp; pin the version of your visual stack before development (e.g., latest stable p5.js release)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/31" target="_blank" rel="noopener">#31</a></td><td>Review wiring, power supply &amp; BOM with the lecturer</td></tr>
  </tbody>
  <tbody class="ms-group">
    <tr class="ms-head"><td colspan="3"><div class="ms-headwrap"><label><input type="checkbox" aria-label="Show issues for M3: First iteration"><strong>M3: First iteration</strong><span class="ms-count">7 issues</span></label><a class="ms-gh" href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/3" target="_blank" rel="noopener" title="Open milestone on GitHub">GitHub ↗</a></div></td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/12" target="_blank" rel="noopener">#12</a></td><td>Model customized modular housing (two hollow halves) with mounts &amp; supports for M3 screws and threaded inserts</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/13" target="_blank" rel="noopener">#13</a></td><td>Mechanism simulation &amp; fit check in Autodesk Fusion (Optional)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/14" target="_blank" rel="noopener">#14</a></td><td>Preview in Bambu Studio &amp; print first 3D-printed housing iteration (install M3 inserts &amp; test fit)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/15" target="_blank" rel="noopener">#15</a></td><td>Demonstrate first working electronic features (initial input &amp; haptic actuator on Arduino / ESP32)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/16" target="_blank" rel="noopener">#16</a></td><td>Define remaining electronic &amp; haptic features needed for Mid-Term</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/17" target="_blank" rel="noopener">#17</a></td><td>Export .stl / .3mf &amp; document Milestone 3 (docs/3d-modelling-assembly.md)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/32" target="_blank" rel="noopener">#32</a></td><td>Review 3D housing design with the lecturer before printing</td></tr>
  </tbody>
  <tbody class="ms-group">
    <tr class="ms-head"><td colspan="3"><div class="ms-headwrap"><label><input type="checkbox" aria-label="Show issues for M4: Mid-Term Demo"><strong>M4: Mid-Term Demo</strong><span class="ms-count">4 issues</span></label><a class="ms-gh" href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/4" target="_blank" rel="noopener" title="Open milestone on GitHub">GitHub ↗</a></div></td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/18" target="_blank" rel="noopener">#18</a></td><td>Implement remaining electronic features (all haptic outputs &amp; inputs)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/20" target="_blank" rel="noopener">#20</a></td><td>Assemble electronics inside 3D-printed prototype (M3 screws/inserts) &amp; test full interactive loop</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/21" target="_blank" rel="noopener">#21</a></td><td>Prepare working mid-term demo (controller + visual/interactive experience)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/22" target="_blank" rel="noopener">#22</a></td><td>Capture mid-term feedback &amp; open final-iteration issues</td></tr>
  </tbody>
  <tbody class="ms-group">
    <tr class="ms-head"><td colspan="3"><div class="ms-headwrap"><label><input type="checkbox" aria-label="Show issues for M5: Final Project Demo"><strong>M5: Final Project Demo</strong><span class="ms-count">3 issues</span></label><a class="ms-gh" href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/5" target="_blank" rel="noopener" title="Open milestone on GitHub">GitHub ↗</a></div></td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/23" target="_blank" rel="noopener">#23</a></td><td>Print final 3D housing &amp; complete hardware assembly</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/24" target="_blank" rel="noopener">#24</a></td><td>Polish game/interactive mechanics &amp; fine-tune haptic cues</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/28" target="_blank" rel="noopener">#28</a></td><td>Prepare 10-minute final live demo for peer testing</td></tr>
  </tbody>
  <tbody class="ms-group">
    <tr class="ms-head"><td colspan="3"><div class="ms-headwrap"><label><input type="checkbox" aria-label="Show issues for M6: Final Documentation"><strong>M6: Final Documentation</strong><span class="ms-count">3 issues</span></label><a class="ms-gh" href="https://github.com/JuanOlaya/advanced-topics-in-hci/milestone/6" target="_blank" rel="noopener" title="Open milestone on GitHub">GitHub ↗</a></div></td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/25" target="_blank" rel="noopener">#25</a></td><td>Take final photos &amp; record demo video (YouTube / Vimeo / BHT Cloud)</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/26" target="_blank" rel="noopener">#26</a></td><td>Finalize GitBuilding docs, unified BOM, GLASBOX credit &amp; AI_USAGE.md</td></tr>
    <tr class="ms-row"><td></td><td class="bom-qty"><a href="https://github.com/JuanOlaya/advanced-topics-in-hci/issues/27" target="_blank" rel="noopener">#27</a></td><td>Publish final documentation (GitHub Pages + optional itch.io, OR export GitBuilding PDF)</td></tr>
  </tbody>
</table>

## Template Texts (`TODO:`)

Every text you must replace in the Project Deliverables pages starts with `TODO:`, e.g. `(TODO: Paste URL here)`. Before you submit, none should be left.

- **On your site:** each `TODO:` text is highlighted in yellow.
- **In GitHub Actions:** each run lists the `TODO:` texts left, as warnings and as a table per page in the run's summary, and reminds you to set your project name (`Title`) and team (`Authors`) in `docs/buildconf.yaml`. It never stops your site from publishing.
- **In your editor:** search `docs/` for `TODO:` (VS Code: `Ctrl+Shift+F`).

## Documentation, Automatic BOM & CI/CD (GitBuilding + GitHub Actions)

- **No Local Install Required:** You do not need to install Python, GitBuilding, or WeasyPrint locally. Simply edit your Markdown files in `docs/` (`concept-haptic-interaction.md`, `electronics-software.md`, `3d-modelling-assembly.md`, `demo-results.md`) and your component definitions in `docs/Parts.yaml`, then push to `main`.
- **Automatic CI/CD Pipeline (`.github/workflows/docs.yml`):** CI/CD (*Continuous Integration / Continuous Deployment*) means GitHub automatically builds and publishes your documentation whenever you push to `main`. On every push, GitHub Actions runs `gitbuilding build-html`, renders the unified [Bill of Materials](index_BOM.html) as an HTML table + downloadable CSV (`index_BOM.csv`) from the parts referenced in your Project Deliverables pages, generates an offline PDF (`gitbuilding-pdf` artifact for private submissions), and deploys the updated site to GitHub Pages.
- **Keep Course Guide Read-Only:** Do not edit the Course Guide pages (`project-requirements.md`, `vibrotactile-design-guidelines.md`, `vibrotactile-cues-reference.md`, `haptic-categorization.md`, `technical-stack.md`, `lab-components.md`, `repository-workflow.md`, `optional-ai-tools.md`) during the semester. Before publishing a standalone public portfolio at the end of the course, you may optionally remove them from `docs/buildconf.yaml`.

## Bill of Materials: How It Is Built

You never edit the [Bill of Materials](index_BOM.html) page. GitBuilding builds it on every push from two sources:

- **`docs/Parts.yaml` (the catalog):** what each part is: name, description, specifications, and supplier. Most lab parts are already there.
- **Your Project Deliverables pages (what you use):** each page lists the parts of its stage, with a quantity.

The Bill of Materials collects the parts of **all** these pages in one table: the electronics from [Electronics & Haptic Cues](electronics-software.md), the printed housing halves, screws, and heat-set inserts from [3D Modelling & Printing](3d-modelling-assembly.md), and any other page. When the same part is listed on more than one page with the same name, its quantities are added up. List each part on the page of the stage where you use it. [Lab Components](lab-components.md) is a catalog, not part of your Bill of Materials.

### Example: two vibration motors, a joystick, and the housing screws

**1. Find each part's ID in `docs/Parts.yaml`.** The ID is the word before the colon:

<pre><code>Vibration_Motor_Iduino:
  Name: Iduino Vibration Motor Module (TC-9520268)
  ...
Joystick_Module:
  Name: Joystick Module (2-axis + push)
  ...</code></pre>

If a part is missing (for example something your team bought), add an entry at the end with a new ID, a name, a description, and a supplier, in the same format as the other entries.

**2. List the parts on the page of their stage**, with the ID after `Parts.yaml#`, the quantity, and the category (`Electronics`, `PrintedPart`, `Fastener`, `Material`, or `Tool`). In `docs/electronics-software.md`:

<pre><code>- &#91;Iduino Vibration Motor Module&#93;(Parts.yaml#Vibration_Motor_Iduino){Qty: 2, Cat: Electronics}
- &#91;Joystick Module&#93;(Parts.yaml#Joystick_Module){Qty: 1, Cat: Electronics}</code></pre>

And in `docs/3d-modelling-assembly.md`:

<pre><code>- &#91;M3 Screw 10 mm&#93;(Parts.yaml#M3_Screw_10mm){Qty: 4, Cat: Fastener}
- &#91;M3 Threaded Insert&#93;(Parts.yaml#M3_Threaded_Insert){Qty: 4, Cat: Fastener}</code></pre>

**3. Push.** The Bill of Materials now lists all four parts, grouped by category, with their quantities and supplier links, plus a CSV file to download.

### Format of a part line

Write each part on its own line, as a link followed by braces:

<pre><code>- &#91;Iduino Vibration Motor Module&#93;(Parts.yaml#Vibration_Motor_Iduino){Qty: 2, Cat: Electronics}</code></pre>

| Part of the line | What it means | Rule |
| :--- | :--- | :--- |
| `[Iduino Vibration Motor Module]` | The name shown on the page and in the *Component* column of the Bill of Materials | Any text. Use the same name for the same part on every page, so its quantities are added up in one row. |
| `(Parts.yaml#Vibration_Motor_Iduino)` | Which part it is | After `#`, the exact ID from `docs/Parts.yaml` (same capital letters and underscores). |
| `{Qty: 2, Cat: Electronics}` | How many you use, and the group in the Bill of Materials | Directly after `)`, with no space. `Qty` is a number; `Cat` is `Electronics`, `PrintedPart`, `Fastener`, `Material`, or `Tool`. |

Common mistakes:

- **Wrong ID** (e.g. `joystick_module` instead of `Joystick_Module`): the build shows a warning, and the part appears in the Bill of Materials without its details or supplier.
- **A space between `)` and `{`:** the braces show up as plain text, and the part is missing from the Bill of Materials.
- **No `{Qty: …}`:** the part is only a link; it is missing from the Bill of Materials.
- **Different names for the same part** (e.g. `Jumper Wires` on one page and `Jumpers` on another): the part appears in two rows instead of one.
- **Listing parts on a Course Guide page** (e.g. Lab Components): only the Project Deliverables pages count.

