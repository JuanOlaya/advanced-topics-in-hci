# 3D Modelling & Printing

**Why:** A modular housing of two hollow halves lets you mount the electronics inside. Development is iterative, so when one part changes you reprint only that half, not the whole controller.

*(TODO: Template — document your 3D-modelled housing in Autodesk Fusion, Bambu Studio slicer preview, 3D printing iterations, and mechanical assembly with screws and heat-set threaded inserts. See [Technical Stack](technical-stack.md) for the Fusion, Bambu Studio, and GLASBOX Makerspace workflow.)*

## Mechanical & 3D-Printed Parts

*(TODO: List your 3D-printed housing halves and fasteners here — e.g., `Parts.yaml#Controller_Shell_3D`, `Parts.yaml#M3_Screw_10mm`, and `Parts.yaml#M3_Threaded_Insert` — using GitBuilding `{Qty: ..., Cat: ...}` links so they are automatically added to your unified [Bill of Materials](index_BOM.html).)*

## 3D Modelling (Autodesk Fusion)

- **Modular Housing (Two Pieces):** 3D modelling and printing is an iterative process — model the housing as two hollow halves joined with M3 screws and heat-set threaded inserts, never as one closed piece, so you can open it, mount and fix the electronics, and reprint individual parts or one half at a time to improve the design or fix imperfections.
- **Actuator & Servo Mounts:** Model dedicated, wall-connected mounting supports for every internal component — especially servos (such as MG90S micro servos), motors, and sensors — fastened with screws and heat-set threaded inserts (M3 standard; M2 or M2.5 where required by small servo mounting holes — avoid tape or hot glue).
- **Autodesk Fusion Screenshots:** *(TODO: Add screenshots showing the two hollow halves, internal component mounts, wall-connected screw/insert supports, and a cable exit hole/opening for the wires going to the external Arduino/ESP32.)*
- **Mechanism Simulation & Fit Check** <span style="display:inline-block;padding:1px 7px;margin-left:4px;font-size:0.78em;font-weight:600;border-radius:10px;background:#fef3c7;color:#92400e;border:1px solid #fcd34d;vertical-align:middle;">optional</span> — *(TODO: For moving mechanisms, add a screenshot or short video/GIF of an Autodesk Fusion Motion Study / Section Analysis — or optional ROS 2 simulation — verifying clearances and mechanical movement before 3D printing.)*
- **Exported `.stl` Files:** *(TODO: Link to your printable `.stl` files exported from Autodesk Fusion, committed in `cad/exports/` (link path, e.g. `../cad/exports/housing_top.stl`) and the optional `.f3d` source file in `cad/`.)*

## Slicing (Bambu Studio)

- **Bambu Studio Preview:** *(TODO: Import your `.stl` into Bambu Studio, select the target Bambu printer profile with a `0.4 mm` nozzle, `PLA`, and `0.20mm Standard`, tick **Enable support** under **Support**, click **Slice plate**, then open the menu next to **Print plate**, select **Export plate sliced file**, and click it. Replace the example screenshot below with your own **Preview** tab showing wall thickness, estimated print time, and auto-generated print supports.)*

![Example Bambu Studio Preview showing Support → Enable support (tree(auto)), Slice plate, and Export plate sliced file (.3mf)](images/examples/bambu-studio-preview.png)

- **`.3mf` Print File:** *(TODO: Save the `.3mf` file from **Export plate sliced file** in `cad/exports/` and link to it here; this is the file for the Bambu 3D printer.)*

## 3D Printing & Hardware Assembly

- **3D-Printed Parts Photo:** *(TODO: Add a photo of your 3D-printed housing halves and mechanical parts before assembly.)*
- **Internal Hardware & Inserts:** *(TODO: Add photos showing heat-set threaded inserts installed, internal electronic components fastened with screws, and cable routing / strain relief.)*
- **Iterations & Tolerance Notes:** *(TODO: Briefly note any adjustments made between your first print and final housing — e.g., ergonomics, wall thickness, screw alignment, or actuator clearance.)*
