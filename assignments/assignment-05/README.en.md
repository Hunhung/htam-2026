[Source inventory](source-inventory.csv) · [Project source files](source/261214学习1/)

[中文](README.md) | [English](README.en.md)

[Bilingual review page](https://hunhung.github.io/htam-2026/assignments/assignment-05/eda-20261215-bilingual-review.html)

How Things Are Made 05 · Self-initiated practice

# How Things Are Made 05｜From Schematic to PCB for the First Time

> **Note: this is a self-initiated practice attempt, not an assigned course brief.** What the teacher demonstrated in the 12-08 class was a four-component lamp circuit. This record builds on it by adding a capacitor and a charging current-limiting resistor to make a “hold to light, release to fade” exercise, and then works independently through schematic → PCB → board outline → 3D → DRC late on 12-14 into the early hours of 12-15. It is filed under 05 to follow the course sequence, but it is not submitted as a formal assignment.

> EasyEDA (嘉立创 EDA) from zero: hands-on work, concepts, questions, and a review of how the teaching went
>
> Study period: late on December 14, 2026 to the early hours of December 15, 2026 (Beijing time)  
> Course: How Things Are Made / 制造万物  
> Project name: `261214学习1` (visible in the creation window and in the project tree)  
> Software: EasyEDA Professional edition, semi-offline client, V4.1.126 → V4.1.128  
> Current result: a six-component delayed-fade LED practice board, with schematic, PCB routing, board outline and 3D preview complete; PCB DRC shows 126 checks and 0 problems.

## 0. About this document, and where the learning stopped

This is a personal learning record, not a course submission that has passed review. It was compiled from the complete chat from this session, the 23 images the user actually uploaded, and a transcript of the December 8 class recording. The images are arranged in the order of operations and include attempts, mistakes and intermediate states, rather than only the finished result. Some of the user's own words are kept as quotations; everything else is explanatory text written afterwards. Added cross-checks, guesses and unverified items are all marked as such.

One privacy edit was made before publishing to this repository; all other pixels and text are unchanged: in Figure 02 the local username in the “Project path” field is painted over with `***`. The unmasked original remains in the local asset folder and was not uploaded.

The most important outcome this time was not memorising shortcuts, but going through the whole chain myself — from thinking about the function, choosing parts, drawing the schematic and assigning footprints, to actual copper, the board outline and the 3D model — and understanding during the work why each of those steps exists. I originally wanted to get up to speed in 20 minutes; in practice it took several rounds of discussion and operation and was not finished within 20 minutes. No precise count of effective study time was kept.

**When the project is next opened, continue from here:** first save and back up the current PCB version; check the schematic, footprints, nets and the H1 warning; then, if needed, optimise the layout, simulate, or actually build it. Do not start again from Ohm's law, and do not jump straight into a complex Shield while skipping what the modules and interfaces mean.

Archived at: this repository, `assignments/assignment-05`; the original asset folder is the local “Desktop\制造万物05”. The EDA project source files for `261214学习1` are included in this repository under `source/261214学习1`, but the actual save path of the local project has not been verified. Gerber, BOM and any video of the board powered on were not obtained.

## 1. Background: why start learning electronics design?

### 1.1 My actual starting point

- I have junior-high and high-school circuit knowledge: I know about sources, resistors, voltage, diodes and U=IR, and I can draw a simple closed loop. I also actually soldered a circuit board in high school.
- I was not familiar with what electronic components do in real products, and in particular I had never really understood capacitors, their unit F, or the relationship between charging/discharging and time.
- I had no experience with EasyEDA and did not know how to create a project, configure the storage format, find parts, connect nets or design a PCB.
- Time was tight. At first I only had a phone, then I got back to a computer to work hands-on. The goal was to be able to follow the next class and design a circuit myself, not to complete a full high-school physics review.

> “I found that I couldn't understand anything. I don't know why every tutorial assumes everyone knows how to create a project — I don't even know how to start.”

> “Come on, I do know u=ir... why does nobody ever tell me how these things need to be set up?”

Key misjudgement: the assistant first mistook “no software experience” for “no physics background”, spent too long explaining things I already knew, and skipped the engineering setup that was genuinely missing. This was corrected to **teach the software from zero, without deliberately lowering the conceptual difficulty**.

### 1.2 What did the teacher actually cover last class?

Source: `原始记录_Cardboard Project Review and Electronic Design Launch_20261208.docx`, 2026-12-08 08:05–11:45, FABLABO 数制工坊. The following is a summary of the relevant parts of the recording, not a verbatim translation.

| Time in recording | Content | Relevance to this session |
|---|---|---|
| 01:58:37–02:05:01 | Teaching electronics design to design students; the focus is the Shield (expansion board), not building a microcontroller from scratch | Clarifies the course goal |
| 02:07:53–02:12:13 | Avoid treating electronics as an unexplainable black box; understand the flow from breadboard to PCB | In service of interaction design |
| 02:13:09–02:24:31 | Voltage, current, resistance, current division and series current | Already known; reviewed as needed |
| 02:24:51–02:36:17 | Symbols, resistors, diodes, LEDs, capacitors, transistors, crystals, microcontrollers | Building the mapping from component to function |
| 02:37:46–02:41:29 | Schematic versus PCB, same-name net connections | One of the most important insights this time |
| 02:45:39–02:50:21 | Use the Professional edition; shows a project with an Arduino Mini, buttons, a servo, and sound/display interfaces | Seeing how expansion boards are actually used |
| 02:51:40–03:25:35 | Creating a project, the parts library, two-pin headers, LEDs, resistors, switches; SMD versus through-hole and footprint sizes | The class demo was a four-component LED circuit |
| 03:25:55–03:32:20 | Connecting wires, converting to PCB, viewing in 3D | All done hands-on this time |
| 03:33:01–03:34:02 | Get familiar with the software this week; the actual assignment will be sent separately | No formal brief seen, so this practice board cannot be assumed to be the final assignment |

The clock project the teacher showed gathers the microcontroller and external function modules onto one custom board, reducing the instability of breadboards and loose wires. A Shield can be understood as an expansion board / circuit board aimed at a particular function. This practice board has no microcontroller, so it is not a complete Shield assignment.

The practice finally chosen: on top of the teacher's four-component lamp circuit, add a capacitor and a charging current-limiting resistor, aiming for “hold the button to light up, release and it fades”. This is a learning case proposed by the AI, not a brief set by the teacher.

## 2. Teaching and collaboration rules established this time (to be kept from now on)

### 2.1 The user's own words and explicit requirements

> “I didn't understand the reasoning here — what does it actually have to do with time?”

> “What does this constant represent? ... I thought tau was a fixed value.”

> “I finally understand tau. Explain it to me this way from now on, and don't hide information for no reason.”

> “Don't underestimate my ability to learn!”

> “Can you stop only telling me the shortcut keys every time? I forget them after a few days of not using them, and I never know where to find the function either. Can you always tell me that too?”

> “I really like the way you're teaching now.”

**Core requirement: knowledge may be simplified, but the prerequisites and reasoning that understanding depends on may not be omitted.** Do not assume the user cannot reason just because they have no software experience, and do not avoid worthwhile content by lowering the difficulty.

### 2.2 The order for explaining a new concept

1. First say what it is, why it exists and what problem it solves.
2. Separate the term's definition, the mathematical result, fixed conditions, adjustable parameters, software defaults and human design choices. For example, τ is the time scale of a particular RC circuit; 63.2% is a mathematical result; R and C are parameters that can be changed.
3. Explain the conditions under which it holds, and the relationships among units, symbols and variables. Do not give a formula without saying what each quantity means.
4. Show the intermediate reasoning from the known to the conclusion, using contrasting cases, controlled variables, equivalent circuits or diagrams where needed. Any analogy must point out how it differs from the real mechanism.
5. Connect it to actual design use: what changes if this parameter changes? Why choose this value in the software?
6. Explain until the user can continue working; complex mathematical proofs may be deferred, but it must be clear which parts are deferred and which are prerequisites already explained.

### 2.3 The standard template for explaining a software operation

Every new function should come with all of the following (not just a shortcut key):

| Item | Requirement |
|---|---|
| Function name | Chinese name, with English where needed |
| Current workspace | Schematic / PCB / 3D / project management, etc. |
| Menu path | Prefer explaining how to find it from the top menu or a panel |
| Toolbar entry | If visible, describe the icon and where it is; prefer tying it to the current screenshot |
| Shortcut | Give it if it exists; note version or configuration differences, and do not force memorisation |
| Settings | What each one is, whether it must be filled in, and the reason for keeping the default or changing it |
| Operation steps | The specific order of selecting, clicking, rotating, exiting, etc. |
| Success sign | What change you should see to know it worked, and how to check it yourself |
| Downstream effect | What it means for the real component, the connections and board manufacture |

Example: drawing a wire in the schematic → menu “Place → Wire” → the polyline icon at the top → Alt+W in the Professional edition → click the two pin endpoints → Esc to exit → check the green wire and the connection. An ordinary drawing polyline cannot replace an electrical wire.

### 2.4 Guiding style and pace

- Tie the knowledge together with a complete, slightly challenging real mini-project; do not repeat unnecessary junior-high physics, and do not limit it to a pointless single-resistor exercise.
- Add relevant knowledge when the user hits a real question; do not turn software practice into a continuous physics quiz. Whether to do exercises should serve the current learning goal — when time is tight, just push forward.
- The user may explore alone; there is no need to send a screenshot for every button press. If a screenshot shows several steps already done, check the result directly and move on.
- Correctly distinguish what the user did independently, what was done with hints, and what the software did automatically. Do not describe automatic routing as the user having planned the traces, and do not conclude that a concept is fully mastered just because the user has seen it.
- Prefer real objects, 3D preview and before/after comparisons. This time the user clearly showed real understanding at the equivalent-connection and 3D-preview moments, so this kind of feedback is worth reusing.
- Course project changes follow the user's existing habits: back up before changing, record the version and the actual change, archive when a stage is done. Any unverified manufacturing or functional state must be clearly marked.

## 3. The full process and screenshots

### 3.1 From the sample project to creating my own

What opened first was the schematic sample that ships with the software, not a blank project. The common library on the left holds preset frequently used parts; the middle holds the sample sheet; the right shows the properties of the currently selected object. There is no need to understand the sample's square-wave generation and sine-wave conversion circuits before starting.

![Figure 01](<images/01_image(7).webp>)

**Figure 01｜Initial screen:** the sample project's schematic and the teaching notes, software V4.1.126. No design of my own has started yet.

Menu: File → New → Project.

![Figure 02](<images/02_image(8).webp>)

**Figure 02｜New project window:** the first real obstacle was all the unexplained settings.

| Setting | What was done / explanation |
|---|---|
| Project | The user actually typed `261214学习1` and kept that name; the assistant had suggested another name, which was not used |
| File format | The screenshot selects eprj3 (Git-friendly); eprj2 is a database-based single-file format, while eprj3 stores the project as a directory of several files and suits version control |
| Template | Suggested leaving it empty and starting from a blank project |
| Description | Optional explanatory text; writing the learning goal is suggested, but the actual content is unconfirmed |
| Project path | The screenshot shows the default LCEDA-Pro/projects under OneDrive; changing it to the 制造万物05 folder was suggested, but whether it was actually changed is unconfirmed |

![Figure 03](<images/03_image(9).webp>)

**Figure 03｜Project created:** Board1, Schematic1, P1, PCB1 and Panel1 appear on the left; the software is downloading the 4.1.128 update.

The actual project tree:

```text
261214学习1
├── Board1
│   ├── Schematic1
│   │   └── 1. P1
│   └── PCB1
└── Panel1
```

- Project: the container that holds the design files.
- Board1: the design-management unit for one board.
- Schematic1 / P1: the schematic and the actual drawing sheet.
- PCB1: the editing page for the real footprints, copper and board outline.
- Panel1: the panelisation page, not used this time. In the screenshot it sits at the same level as Board1, not under it.

Double-click `1. P1` to open the blank schematic.

![Figure 04](<images/04_image(10).webp>)

**Figure 04｜Blank schematic:** the white grid is the workspace; the red border and the title block in the bottom-right corner are only the schematic sheet template, not the PCB cut outline. On the right are the sheet properties (currently A4), left unchanged for now.

### 3.2 From known circuit symbols to EDA

The user hand-drew a series loop of battery, resistor and diode, showing that circuit knowledge was not entirely absent. The long line is the battery's positive terminal; judging from the drawing, the diode's cathode bar is on the left, so conventional forward current flows through the diode from right to left.

![Figure 05](<images/05_image(20261214-162609).webp>)

**Figure 05｜A circuit drawn by the user by hand:** this is the starting point for the schematic; there is no need to learn again how to draw a simple loop.

A line in a schematic is a logical connection; a line in a real PCB is copper. In EDA a component usually carries a symbol, pins, a footprint, parameters, purchasing information and possibly a 3D model at the same time. The software uses this information to tie the symbol to the real part.

| Concept | Meaning |
|---|---|
| Symbol | The abstract electrical-function drawing, not drawn to physical size |
| Reference | The designator inside the project, e.g. R1, LED1, C2 |
| Pin | An electrical connection point of the component, e.g. resistor 1/2, diode A/K |
| Footprint | The actual pads, drills, relative positions and associated outline |
| Device | The library object that ties symbol, footprint and part information together |
| Part number / supplier code | Which physical part is actually bought; different from the designator |

### 3.3 The parts library cannot be found: a real misstep

![Figure 06](<images/06_image(20261214-163357).webp>)

**Figure 06｜Wrong entry point:** the “Components” tab under the engineering design was clicked, showing Schematic1 (0). This is the list of components already placed in this project, not the entry for searching the store's parts. The assistant pointed to the wrong place at first.

The correct entry: “Place → Device” at the top (it may also read Device / Reusable module); the chip icon in the toolbar; the shortcut Shift+F. The common library is also an entry for quickly grabbing preset parts.

![Figure 07](<images/07_image(20261214-163703).webp>)

**Figure 07｜The parts library opened successfully:** you can filter by category, brand, footprint, capacitance/resistance and tolerance, or search directly by part number and product code. Prices, stock and datasheets appear because the EDA is linked to the parts store; placing a part is not buying it.

Screenshot example `FCC0805B104K500DT`: 0805 size code, 100nF capacitance, ±10% tolerance, 50V rated voltage, product code C5137467. 100nF is only the example that happened to appear here and is not suitable for the visible-delay goal this time.

### 3.4 Understanding capacitors and the time constant

This was a theoretical question the user raised during software work. See section 4 for details.

![Figure 08](<images/08_image(20261214-164528).webp>)

**Figure 08｜The confusion the user marked:** the assistant wrote τ=RC and 63.2% first, without defining the time constant or separating a fixed ratio from a variable time, so the user thought τ was a fixed value common to all circuits. Real understanding only came later, through the definition, controlled variables and the shape of the curve.

### 3.5 Choosing and placing a 330Ω resistor

In the parts library, select the resistor category, filter the footprint to 0805 and the resistance to 330Ω, then apply the filter. Note that 330mΩ, 330Ω and 330kΩ are different — do not look at the number alone.

![Figure 09](<images/09_image(20261214-164936).webp>)

**Figure 09｜Filter results:** 381 matching parts; the same value and footprint can still differ in manufacturer, tolerance, power rating and purchasing category. The third entry in the screenshot, `0805W8F3300T5E` (C17630), was chosen: basic library, 0805, 330Ω.

0805 is a common imperial SMD size code, nominally about 2.0 × 1.25 mm. Choosing this footprint is a design decision for learning and layout, not a requirement that a 330Ω resistor be this size. The actual pad dimensions follow the footprint and the datasheet.

Click “Place” on the right of the part row → move the mouse → left-click once on the canvas → Esc to stop placing continuously. Space rotates while placing; when moving or deleting, check that the whole component is selected rather than just its text.

![Figure 10](<images/10_image(20261214-165252).webp>)

**Figure 10｜R1 placed successfully:** Schematic1 (1) on the left means one component is in the project. The R2 on screen is probably a pending component still following the mouse, not a confirmed second resistor. Esc cancels further placement.

Properties on the right, for example: reference R1; footprint R0805; value 330Ω; supplier LCSC; supplier code C17630; add to BOM (bill of materials) yes; transfer to PCB yes. Generally keep the defaults; there is no need to change part number, supplier code or footprint at random for learning.

### 3.6 Placing the LED; getting to know pins and guide lines

Via “Place → Device” / the chip icon / Shift+F, search `C84256` and place the NCD0805R1 red 0805 LED.

![Figure 11](<images/11_image(20261214-165435).webp>)

**Figure 11｜LED and resistor:** two components are now present. The two outward arrows on the LED mean light emission; the bar in the diode symbol is the cathode K, which faces left here; the other side is the anode A. Grey dots mark pin endpoints that are not yet connected.

The user asked: “What is this blue short line?”

At the time the assistant explained it as an editing indicator shown when a component is selected, used to help relate the text properties to the component. It is not an electrical wire, forms no net and does not reach the PCB. You can watch it change by deselecting. The exact name of the blue line in this version has not been confirmed separately from an interface tooltip, so the guess is not written up as a definite conclusion.

### 3.7 Schematic wires: not ordinary drawing lines

Menu “Place → Wire”; the polyline icon with endpoints in the top toolbar; the Professional edition defaults to Alt+W (the Standard style is W, and both are customisable). Click the grey dot on the right of the LED first, then the grey dot on the left of the resistor, and press Esc to exit. A green line between pins means an electrical connection.

![Figure 12](<images/12_image(20261214-165914).webp>)

**Figure 12｜The user found the toolbar and Alt+W independently:** the assistant had given W before; the user corrected this and asked for the menu entry, the toolbar and the shortcut together. The extra wire on the right is the user's own practice and is explicitly not counted as a mistake.

Net: made up of the nodes, pins and wires that are electrically connected directly. A schematic can have automatically generated net names; the same net must eventually be realised in the PCB. Copper of different nets must not touch by accident.

### 3.8 Trying net ports and a series capacitor

![Figure 13](<images/13_image(20261214-170142).webp>)

**Figure 13｜Exploring net ports:** the user placed NET1 and NET2 at the two ends, initially thinking they were the actual input and output interfaces. They are actually net ports, used to express logical connections and signal direction; they are not physical parts into which a power cable can be plugged.

![Figure 14](<images/14_image(20261214-170240).webp>)

**Figure 14｜Series capacitor attempt:** the user added a 100nF capacitor C1 and connected the LED, resistor and capacitor, asking “What are the input and output? Do I need to ground it? Where does the capacitor go?”

If this series branch were connected to a DC supply of the correct polarity, the capacitor's initial charging might give a brief current; in the ideal steady state the current tends to zero, so it cannot achieve “light while the button is held, delayed fade after release”. 100nF is also far too small to see an obvious light delay.

The change made: delete the NET ports at both ends and the original C1, use a 1000μF polarised electrolytic capacitor, put the capacitor in parallel with the whole LED+R1 branch, and put R2 and the button in series before their common positive node.

### 3.9 GND, +5V, the parallel structure and the button

![Figure 15](<images/15_image(20261214-171021).webp>)

**Figure 15｜The user completed the main schematic:** LED1, R1, C2, R2, SW1, +5V and GND are now organised correctly. What is actually used is a push button, not the slide switch originally planned. The positive end of C2 faces right and connects between R1 and R2; the negative end goes to GND.

The user asked: “So gnd represents the 0V point (in practice the point connected to the supply's negative terminal), right?”

For this single-5V circuit: yes. We choose the negative terminal as the 0V reference and label it GND; +5V means 5V above that reference. GND is not necessarily real earth, and it is not always the negative terminal of every circuit's supply.

Menu: Place → Net label; the first row of the floating toolbar lets you pick +5V and GND directly (the three-bar icon). The label itself does not supply power and does not create a physical footprint. Within the same sheet, identical net names can express a connection; cross-sheet or hierarchical nets need attention to the software's scope.

The choice of button, resistor and capacitor parts and their functions are covered in section 5. At first you only need to understand how opening and closing the switch changes the charging and discharging path of the capacitor; there is no need to master all the component theory first.

### 3.10 Adding the physical power connector H1; understanding the equivalent drawing

In the common library, choose a two-pin 2.54 mm pitch pin header, or look it up via “Place → Device”. 2.54 mm is the centre-to-centre distance between adjacent pins, i.e. 0.1 inch. Pin 1 is defined as the external +5V and pin 2 as GND; the header itself has no inherent polarity.

![Figure 16](<images/16_image(20261214-171408).webp>)

**Figure 16｜The complete schematic:** the user wired H1 straight back to the existing circuit with long wires, not initially understanding why the assistant suggested drawing a separate power-connector section. That direct wiring is electrically valid.

Two equivalent representations (schematic, real symbols omitted):

```text
A. Fully drawn
      ┌─ SW1 ─ R2 ───●── R1 ─ LED ──┐
      │              │              │
      │              └── (+C2−) ────┤
      │                             │
   H1.1                           H1.2
    +5V                            GND

B. Same-name nets (no long wires across the whole sheet)
 +5V ─ SW1 ─ R2 ─●─ R1 ─ LED ─ GND
                   └─ (+C2−) ─── GND

 +5V ─ H1.1       H1.2 ─ GND
```

> “I understand the equivalent drawing now, ahhh it's amazing — this saves so many long wires.”

This was the first clear breakthrough of the session. The two schematics express the same connections; long wires can be saved on the schematic, but the electrical connections on the real PCB cannot. The screenshot the user actually submitted is still the directly wired version A; it is not assumed that it was later changed to B.

### 3.11 Converting the schematic to a PCB: confirming the import information

After saving the schematic, top menu “Design → Update/Convert Schematic to PCB”. The software generates the initial PCB layout from the components, footprints and net information in the schematic.

![Figure 17](<images/17_image(20261214-171715).webp>)

**Figure 17｜Confirming the import information:** all six physical components show as “add component”: C2, H1, LED1, R1, R2, SW1; +5V and GND are not imported as physical components, which confirms the difference between net labels and parts.

| Setting | What was suggested and why |
|---|---|
| Group by | Keep “object” so each component can be inspected individually |
| Include design rules | Left unchecked for now; this practice uses the PCB's default rules |
| Filter | Left empty |
| Changes | All checked (first import of six components) |
| Also update the nets of wires | Left checked; there is no existing routing to migrate this time |
| Preferred library paths | Keep “project” and “system” |

Click “Apply changes”. A yellow warning appears at the bottom: **H1 component attributes do not match the supplier code; device standardisation is recommended.** It did not block the conversion, but it was not resolved and cannot be ignored in the final record.

### 3.12 Entering the PCB for the first time: footprints and ratlines

![Figure 18](<images/18_image(20261214-171842).webp>)

**Figure 18｜Initial PCB state:** black canvas, red pads, yellow silkscreen, grey through-hole pads and blue-violet ratlines. The capacitor is visibly much larger than the 0805 resistors; the size difference that was invisible in the schematic is now apparent.

| Interface element | Real-world meaning |
|---|---|
| Red rectangles | Top-layer SMD pads: the actual copper surface and soldering position |
| Grey circles/squares with holes | The holes and copper rings needed by through-hole pins (display colour depends on the layer) |
| Yellow outlines and references | The current top silkscreen; the assembly and identification marks |
| Thin blue-violet lines | Ratlines: hints of unfinished physical connections, non-conductive, not manufactured |
| Black background | The current editing canvas, not the board shape |

PCB layers: the top and bottom are conductive copper layers; silkscreen is text/graphics; solder mask defines the exposed-copper openings and the insulating cover; the board outline determines the shape; ratlines are an auxiliary layer. When two different nets need to cross, the two copper layers and vias can be used, but layer changes and vias were not actually practised this time.

At this point the user added that they had soldered a circuit board by hand in high school and asked whether they would have to solder this one themselves. PCB fabrication supplies the bare board only; SMT/assembly services can solder the parts they support; the rest may need to be soldered by hand with an iron. Whether the formal course requires soldering is still unknown. According to the lab rules on page 1 of the course Class 01 Program, using a soldering iron requires the teacher to be present.

### 3.13 Interactive PCB routing

Menu “Route → Single route”; the routing icons in the PCB toolbar; Alt+W by default in the Professional edition. Select the red top layer as the active copper layer on the right. Click the start pad, move the mouse, then click the target pad of the same net. First exercise: LED1's right pad → R1's left pad. A red copper line with width appearing, and the corresponding ratline disappearing, is the first sign that the connection is complete.

![Figure 19](<images/19_image(20261214-172408).webp>)

**Figure 19｜The user completed routing:** the components were connected with interactive routing. The software automatically finds part of the path, avoids obstacles and follows constraints according to the current mode. The user said: “It went around the pads by itself, I actually hadn't figured out how to route it yet.” So this step is the joint result of the user choosing the connection and operating the tool, plus the software's assisted avoidance — not independent mastery of all routing planning.

The copper this time is fairly long, and parts of it run close to other pads or across component outlines; this could be improved by re-laying out, but no further optimisation was done. Formal trace-width design, vias and copper pours have not been learned yet.

### 3.14 Defining the physical board outline

Switch the top unit dropdown to mm (or press Q). Menu “Place → Border/Board outline”, choose a rectangular outline, and draw a closed outline outside all components and copper. The board-outline layer is currently selected, not an ordinary silkscreen rectangle. The earlier suggestion of about 2 mm clearance on all sides is a practice value, not a general manufacturing rule.

![Figure 20](<images/20_image(20261214-172704).webp>)

**Figure 20｜Board outline and properties:** width 35.687 mm, height 25.908 mm, corner radius 0 mm; the rectangular outline is shown on the board-outline layer. The size and corner radius can be edited on the right. An * appears on the PCB file tab, meaning there were still unsaved changes at that point; save and confirm again before finishing.

A PCB's shape and its circuit logic can be relatively independent. Later, shapes such as a cat, an aeroplane or a mahjong tile can be explored within the limits of the manufacturing rules, and combined with 3D-printed enclosures or laser-cut structures. None of these variants were made this time.

### 3.15 3D preview: from abstract symbols to a real object

The “3D” button at the top of the PCB interface (the 3D preview can also be reached from the View menu).

![Figure 21](<images/21_image(20261214-172735).webp>)

**Figure 21｜3D preview, angle one:** the blue board, the through-hole capacitor, the header, the button and the SMD parts become a visible whole for the first time. The right of the screenshot shows a board thickness of 1.6 mm, top and bottom copper of 0.035 mm each, 1.510 mm dielectric and 0.010 mm solder mask on each side. These are the current preview stack-up parameters, not physical measurements.

![Figure 22](<images/22_image(20261214-172742).webp>)

**Figure 22｜3D preview, angle two:** the volume of the capacitor, the real footprint of the components, the copper and the physical shape of the board can be felt directly. The blue and gold are the current preview appearance settings; they do not mean that the same process has been chosen for an actual order.

> “I feel like I'm about to get it, looking at this 3D. Ahhhhhhhh.”

This was the second clear breakthrough of the session. Schematic symbol size differs from physical size; the footprint determines the mounting position; the board outline determines the final shape; the silkscreen corresponds to the white text; the copper is the physical connection on the board. The user had learned soldering before, so the 3D feedback helped connect that existing experience with the software logic just learned.

### 3.16 DRC check and the result at this stage

Back in the PCB editor: “Design → Check DRC” at the top, or the DRC button in the toolbar. DRC (Design Rule Check) checks against the design rules currently set, such as connectivity, trace width and clearance; the exact coverage depends on the rule configuration.

![Figure 23](<images/23_image(20261214-172816).webp>)

**Figure 23｜PCB DRC result:** the screenshot shows “DRC check complete, no problems found”, 126 checks, all (0). The interface also shows a 2-layer board, 35.687 × 25.908 mm, and a reference quote of 20 yuan for 5 pieces. This is the reference price shown by the software at the time, not a purchase record, and it is not guaranteed to include components, assembly or shipping.

**Passing DRC does not mean the circuit is correct, and does not mean it can go straight into production.** There has been no actual power-up, simulation, Gerber review or purchasing match; the H1 schematic warning is still there. The final save action is not confirmed by any further screenshot either.

## 4. The circuit knowledge involved (keeping the reasoning, not just the conclusions)

### 4.1 Voltage, current, resistance, loops and current division

This is a quick index of existing knowledge, not something that must be re-learned next time.

| Quantity | Symbol | Unit | Definition or understanding |
|---|---|---|---|
| Voltage | U or V | V (volt) | The potential difference between two points; a node can only be called 5V relative to a reference point |
| Current | I | A (ampere) | The charge passing a cross-section per unit time; 1 A = 1 C/s |
| Resistance | R | Ω (ohm) | The opposition to current; an ideal ohmic resistor satisfies U=IR |
| Capacitance | C | F (farad) | The change in charge on a capacitor per 1V change across it |
| Time constant | τ | s (second) | The characteristic time of voltage change in a first-order RC circuit |

For a linear resistor, U=IR, I=U/R and R=U/I. Example: if all 5V is across a 1000Ω resistor, I=5mA. If an LED is in series, the LED's forward voltage drop must be considered first; the whole 5V cannot be treated as the voltage across the resistor.

In a simple DC loop the supply maintains the potential difference and the closed path keeps the current flowing; the series current before and after a resistor is the same, and charge is not lost by passing through the resistor. At a branch point, the current flowing in equals the sum of the currents flowing out (a node where charge does not accumulate). Dynamic processes such as capacitor charging and discharging also involve charge accumulation; it is not correct to say simply that the current in every branch of a complex circuit must be less than the supply current.

Conventional current flows from the positive terminal to the negative terminal in the external circuit, while electrons in a metal drift the opposite way. Understanding a circuit through water pressure, flow rate and pipe resistance is an analogy; the local velocity of the water should not be equated directly with the current.

### 4.2 Common components, symbols and uses

| Component | Common designator | Symbol recognition and actual use |
|---|---|---|
| Resistor | R | Rectangle or zigzag; current limiting, voltage division |
| Capacitor | C | Two separated plates; stores electric-field energy, buffers voltage, filters, times; electrolytic capacitors usually have polarity |
| Diode | D | Has a cathode bar; mainly conducts forward and blocks reverse within its rating |
| Light-emitting diode (LED) | D or LED | A diode plus two small outward arrows; emits light when forward-biased, usually needs current limiting |
| Switch | SW | Makes or breaks a connection; push buttons, slide switches and others behave differently |
| Power supply / battery | BAT, etc. | Supplies energy and potential difference; the long line is usually positive |
| Pin header / connector | J, H, etc. | Provides a real connection point for external power, signals or modules |
| Transistor | Q | Uses an electrical signal to control the current in another path; can act as a switch or amplifier |
| Integrated circuit / microcontroller | U, IC, etc. | A chip integrating many functions; a microcontroller can run a program to control external devices |
| Fuse | F | Overcurrent protection; different from the capacitance unit F |
| Inductor | L | Stores magnetic-field energy; common in filters and power circuits |
| Crystal | Y, X, etc. | Provides a stable oscillation frequency reference; needs a suitable circuit around it |

Designators are only common convention and are not forced to be identical in every library; here the header is H1 and the LED is LED1. Transistors, crystals, microcontrollers, fuses and inductors were only introduced in class or in conversation, not practised, and are not part of mastered part selection.

### 4.3 What is a capacitor, and why can it keep the light on after the power is cut?

The simplest capacitor is two conductors separated by an insulating dielectric. When connected to a supply, equal and opposite charges accumulate on the two sides, forming an electric field and storing energy. The two plates are not a single wire; current can flow in the circuit while charging, but in the ideal DC steady state the charging current tends to zero.

Disconnect the supply: with no discharge path, an ideal capacitor can hold its voltage. Once a discharge loop made of a resistor and an LED is connected, the field energy becomes light and heat, the voltage falls gradually and the LED eventually goes out. Real capacitors leak, and they have rated-voltage and other limits.

A battery supplies energy through a chemical reaction, while an ordinary capacitor stores energy in an electric field; it usually stores less and can respond quickly. A capacitor can briefly buffer supply fluctuations in a circuit, for example when a load suddenly needs more current; this does not mean any capacitor is enough to power a motor for a long time.

Basic capacitor relationships (the knowledge needed to complete the definitions):

- Q = C × U: Q is charge in coulombs; C is capacitance in farads; U is the voltage across the capacitor. At the same voltage, a larger capacitance holds more charge.
- E = ½CU²: the energy stored in an ideal capacitor, in joules. At the same voltage, a larger capacitance stores more energy.
- 1 F = 1000 mF = 1,000,000 μF; 1 μF = 1000 nF = 1,000,000 pF.

The 100nF that appeared in this parts library is 0.1μF; the 1000μF that replaced it is 10,000 times larger. Taking a 16V-rated capacitor as an example, 16V is a voltage-withstand specification, not a requirement to connect a 16V supply. This design runs at 5V. An electrolytic capacitor must not be connected with reversed polarity, and must not be operated outside its permitted conditions.

### 4.4 The time constant τ: the most important theoretical question this time

**Original confusion:** I knew a large capacitor can store more charge, but not how capacitance relates to charging speed; I did not know what τ was, why R times C gives a time, and I wrongly thought τ was a fixed number shared by all circuits.

#### Step one: why is time involved?

Charge does not enter a capacitor instantaneously and without limit. Current means how much charge moves per second. Needing more charge, or moving less charge per second, can both make reaching the same voltage slower.

For a simple series resistor–capacitor charging circuit (ideal constant-voltage source, fixed R and C, capacitor starting at 0V, no other parallel load), with supply voltage Vs:

- The total charge the capacitor eventually needs: Qfinal = C × Vs.
- Initially the capacitor voltage is zero, so the resistor takes the whole Vs and the initial current is I0 = Vs/R.
- Dividing the total charge by the initial charging rate: Qfinal / I0 = (C × Vs)/(Vs/R) = RC.

The unit of this result really is seconds: Ω × F = (V/A) × (Coulomb/V) = Coulomb/A = s. It represents a characteristic time, not the actual time to full charge, because the initial current does not stay constant.

#### Step two: why does charging get slower and slower?

The capacitor gradually builds its own voltage Uc. The voltage across the series resistor is Vs − Uc, so the current is I = (Vs − Uc)/R; the closer Uc gets to Vs, the smaller the current.

Assume Vs=5V and a fixed resistor:

| Capacitor voltage now | Voltage across the resistor | Change in charging current |
|---|---|---|
| 0V | 5V | maximum |
| 1V | 4V | decreasing |
| 3V | 2V | smaller still |
| 4.9V | 0.1V | very small |
| approaching 5V | approaching 0V | approaching 0 |

Precisely because charging slows down progressively, the ideal model cannot define a finite “absolute full-charge time”, so a uniform time scale is used to describe how fast the change is.

#### Step three: how exactly does the definition of τ relate to the fixed 63.2%?

The time constant of a first-order RC circuit is defined as:

**τ = R × C (unit: seconds)**

Ideal charging formula: Uc(t) = Vs × (1 − exp(−t/τ)). After one τ, i.e. setting t=τ, we get Uc/Vs = 1 − exp(−1) ≈ 0.632. Here exp is the exponential function; differential equations are not needed yet.

| What it is | Is it fixed? |
|---|---|
| 63.2% | A fixed mathematical result, the same for circuits meeting the conditions above; not an arbitrary number |
| τ | A constant for a given ideal circuit with a given R and C; different circuits can differ |
| R, C | Determined by the parts and the design; adjustable |
| 3.16V | 63.2% of the 5V final voltage in this example; it changes if the supply changes |

So τ is the time needed to charge from 0V to about 63.2% of the final voltage. When a pure resistor discharges, after one τ about 36.8% of the initial voltage remains; after 5τ, ideal charging reaches about 99.3%. The last two points were added as comparisons while compiling this record and were not measured.

#### Step four: the B and C comparison question the user raised

| Circuit | R | C | τ | Time to 5V × 63.2% | Ideal energy stored at 5V steady state |
|---|---:|---:|---:|---:|---:|
| A | 1000Ω | 100μF | 0.1 s | 0.1 s | 1.25 mJ |
| B | 1000Ω | 1000μF | 1 s | 1 s | 12.5 mJ |
| C | 10000Ω | 100μF | 1 s | 1 s | 1.25 mJ |

B and C have the same time constant, meaning that with the same supply and the same initial state their voltage-versus-time curves are identical. But B's capacitance is 10 times C's, its charging current is also 10 times, and the charge needed and the energy stored are both 10 times. This is the difference between “the same speed of voltage change” and “the same amount of charge moved per second”.

Water-tank analogy: B is a large tank filling quickly; C is a small tank filling slowly. Both can take the same time to reach the same fraction of their capacity. In a real RC circuit the inflow current varies with the capacitor voltage, so it cannot be treated as a constant inflow rate.

This time the user worked out independently that B's capacitor would more likely keep the LED lit longer; later, after the difference between 63.2% and τ was explained, the user said clearly that they understood. No separate derivation test was set, so it is not claimed that all RC circuits can now be calculated fluently.

#### Step five: why is this concept useful for design?

Adjusting R and C changes how voltage varies with time, which feeds into designs such as light fades, button debouncing, filtering and timing. Real applications often need transistors, comparators or dedicated driver circuits for more precise results.

The LED branch here is not a purely linear resistor, and there is a parallel load while charging, so **τ=R1×C2 or R2×C2 must not be taken directly as the actual number of seconds for the LED to go out**. This is something to understand further next time through simulation, an oscilloscope or a physical experiment; it is not a verified conclusion.

## 5. Complete technical record of the practice circuit

### 5.1 Functional intent and circuit topology

Expected: with an external 5V supply, holding the normally-open button lights the LED and charges the capacitor at the same time; after release the capacitor discharges through the current-limiting resistor and the LED, and the light fades gradually. How long the visible delay actually is has not been measured.

```text
 H1.1 (+5V)
      │
     SW1 (normally-open button, part number to be confirmed)
      │
     R2 220Ω
      │
      ●───────────────┐  node A
      │               │
     R1 330Ω         C2 (+)
      │             1000μF
     LED1            C2 (−)
   A → K              │
      │               │
      └───────●───────┘
             GND
              │
         H1.2 (0V)
```

| Net (functional name, not the software's forced automatic net name) | Connected endpoints |
|---|---|
| +5V | H1.1, SW1.2 |
| Node after the button | SW1.1, one end of R2 |
| Capacitor positive node A | The other end of R2, one end of R1, C2 positive |
| LED anode node | The other end of R1, LED anode (footprint pin 2, per the screenshot) |
| GND | H1.2, C2 negative, LED cathode (footprint pin 1, per the screenshot) |

The LED orientation in the drawing is to be understood by its actual electrical polarity, not by its position on the page. Before actual manufacture, the symbol pin to footprint pin mapping must be checked against the part data.

### 5.2 Components and parameters (confirmed by the current screenshots vs. unconfirmed, kept separate)

| Reference | Component and parameters | Confirmed part number / code and notes |
|---|---|---|
| R1 | 330Ω, 0805 SMD resistor | UNI-ROYAL 0805W8F3300T5E, C17630, confirmed by screenshot |
| R2 | 220Ω, 0805 SMD resistor | UNI-ROYAL 0805W8F2200T…, C17557, code confirmed by screenshot; the full part number can be checked from the code |
| LED1 | Red 0805 LED | NCD0805R1, C84256, confirmed by screenshot |
| C2 | 1000μF, polarised through-hole electrolytic capacitor | Capacitance, polarity and through-hole footprint confirmed by screenshot; 16V and product code C89788 were suggested earlier, but the full part number / code / rated voltage actually selected has not been confirmed |
| SW1 | Two-pin SMD push button | Visible in the screenshot and in 3D; the exact part number, whether it is normally open, and the current rating still need checking |
| H1 | Two-pin header, planned 2.54mm pitch | Chosen from the generic library; footprint and physical preview visible; the purchasing part number/code mismatch warning is unresolved |

C1 (100nF) is a trial component that was replaced and is not counted among the final six physical components. SW1's actual use differs from the slide-switch plan at the start. H1's pin 1/2 assignment is a human design decision; a +/− silkscreen could be added later to reduce the risk of reversed connection.

### 5.3 Why these parameter values? (engineering cross-check added while compiling)

The original classroom-style example used 5V, an estimated 2V forward drop for a red LED and a target of about 10mA, giving (5−2)/0.01=300Ω, so the common 330Ω was chosen. That calculation originally had only one current-limiting resistor. With R2 added here, the LED's steady-state current will be smaller.

If the LED forward drop is approximated as 2V for now, then with the button held and the capacitor at steady state: I ≈ (5−2)/(220+330) ≈ 5.45mA; the capacitor's steady-state voltage is about 5−0.00545×220 ≈ 3.8V. A real LED's drop varies with current and temperature; this estimate is not a measurement.

R2 limits the initial capacitor charging current. Assuming the capacitor starts at 0V with an ideal 5V supply and the switch closed, R2's initial current limit is about 5/220 = 22.7mA and the initial power about 5²/220 = 0.114W, falling afterwards. Part data looked up while compiling shows C17557 is usually rated 125mW (1/8W), whereas earlier guidance suggested at least 0.25W. The two disagree, so the datasheet, pulse conditions and derating requirements need checking; before formal production the margin should be re-evaluated, and a higher power rating with a footprint check chosen if necessary. **This is an electrical selection check that DRC cannot replace.** The practice's component parameters are not written up as verified safe and reliable.

### 5.4 PCB and manufacturing data

| Item | Current record |
|---|---|
| Physical components | 6 |
| Rectangular board outline | 35.687 × 25.908 mm, corner radius 0mm |
| Copper layers | 2-layer board; the visible routing uses the red top layer |
| Preview board thickness | 1.6mm |
| Preview appearance | Blue board surface, gold pad setting |
| PCB DRC | 126 checks, 0 problems (screenshot) |
| Schematic check | An H1 device-standardisation warning appeared; the re-check result is not yet confirmed |
| 3D | Preview successful |
| Fabrication/assembly | Not ordered, not manufactured |
| Power-up and delay | Not simulated, not measured |

## 6. Quick reference for common functions: menus first, shortcuts second

The following applies to the Professional client used this time. Unconfirmed shortcuts are not forced in; look them up under “Settings → Shortcuts” and rely on the local configuration.

| Operation | Menu / panel / icon | Shortcut or action |
|---|---|---|
| New project | File → New → Project | Menu is enough |
| Open the schematic | Engineering design → Sheet → Board1 → Schematic1 → P1 | Double-click |
| Get a part | Place → Device; the chip icon at the top; or the common library on the left | Shift+F (device window) |
| Place a component | Click Place in the library, then click the canvas | Space to rotate, Esc to finish |
| Schematic electrical wire | Place → Wire; the polyline icon with endpoints | Alt+W |
| Net label | Place → Net label | Alt+N |
| +5V/GND label | Place → Net label; floating toolbar | Click the symbol directly |
| Net port | Place → Net port; floating toolbar | Not needed this time |
| Delete | Select the object to delete → Edit menu or right-click delete | Delete |
| Save | File menu or the floppy-disk icon at the top | Ctrl+S |
| Convert to PCB | Design → Update/Convert Schematic to PCB | Menu |
| Select copper layer | PCB layer list on the right, click the colour area to make it active | Top layer Alt+T, bottom layer Alt+B (default configuration; layer changes not practised) |
| PCB routing | Route → Single route; the routing toolbar | Alt+W |
| Switch units | View → Unit switch, or the mil/mm dropdown at the top | Q |
| Define the board outline | Place → Border/Board outline, choose rectangle | Menu entry |
| 3D preview | 3D at the top; or View → 3D preview | Click to enter |
| PCB rule check | Design → Check DRC; the DRC icon at the top | Click to check |
| See placed components | Engineering design → Components on the left | Expand the component tree |
| Check connected nets | Engineering design → Nets on the left | View the related pins by net |

Supplementary units: 1 inch=25.4mm, 1 mil=0.001 inch=0.0254mm. After the PCB screenshots switch from mil to mm, the actual board-outline size is easier to understand. A schematic's paper units do not represent a component's physical size.

## 7. Questions, how they were actually resolved, and the review

| The user's question / feedback | How it was resolved | Current state |
|---|---|---|
| Don't know how to start; the tutorial assumes you can create a project | Explained the project window, the save format and the project tree item by item | A real project has been created |
| I know junior-high circuits, so why does EDA look completely different | The user drew their own loop, then built up the symbol–pin–footprint–copper relationships | Understood in the actual workflow |
| What exactly is the teacher asking for | Went back to the class recording and clarified the difference between the Shield and the practice task | The general course direction is clear; the formal brief is still to be checked |
| Cannot find components | Distinguished the list of used components from the real parts library | Several parts placed independently |
| Why does a capacitor store charge, and why is a capacitor needed | From the two-conductor structure and charging/discharging to temporary buffering, then the actual delay lamp | Basic understanding formed, not measured |
| Is a larger capacitor slower, and is τ a fixed value | Defined it first, then controlled variables, compared the voltage curves and the B/C case, and clarified that 63.2% is a mathematical result | The user said clearly that they understood; this is not the same as fluent derivation |
| How to choose among 381 similar resistors | Footprint, resistance, tolerance, power, stock, supplier code | Learned to filter and to look up by code; full part-selection ability still to be practised |
| What is the blue short line | Explained that the editing guide marker differs from an electrical wire | Explained; the exact UI name still to be checked |
| Why only shortcut keys, and what is Alt+W | Introduced the menu, the icon and the Professional-edition shortcut together | A teaching convention for the future has been established |
| Are NET1/NET2 the actual input and output | Distinguished net ports from physical connectors | Understood |
| Is GND the 0V of the supply's negative terminal | Clarified that the 0V reference is chosen, and connects to the negative terminal here | The user restated it correctly on their own |
| Where does the capacitor go | Compared the function of the wrong series connection with the parallel branch | The correct topology has been drawn |
| Why doesn't H1 need to be wired back with long wires | The equivalent representations of direct wiring and same-name nets | The user understood clearly and was delighted |
| Why is the PCB confusing again, and do I have to solder it myself | Compared the real footprints, pads, ratlines, copper layers and assembly; the user already had soldering experience | The basic view is understood; the course's assembly requirements are unknown |
| Why does the routing avoid pads automatically | Interactive routing: the user chooses the connection, the software assists with avoidance | Operated successfully; complex routing not yet planned independently |
| Felt like it was clicking after seeing the 3D | From abstract circuit to physical components and board | 3D preview and stage-wise understanding complete |

### 7.1 Mistakes in the AI's teaching and how they were fixed

- Initially estimated the circuit background far too low and over-explained U=IR; what was actually missing was the link between EDA software operations and physical concepts.
- Had the user click “Components” on the left to find parts, when that is actually the project's component list; corrected afterwards to the Place Device entry.
- When explaining the capacitor, gave the formula and 63.2% first without explaining the time scale and the fixed ratio, causing a conceptual misunderstanding; the reasoning chain was completed afterwards.
- Several times inserted quizzes and repeatedly asked for screenshots during time-pressured hands-on work, interrupting progress; afterwards, following user feedback, switched to direct practice with explanation on demand.
- The W given at first did not match the user's Professional-edition configuration; changed to Alt+W for the Professional edition, with a requirement to give menu, icon and shortcut together from then on.
- Described the software's assisted avoidance as the user having planned the route; the user corrected this promptly and the record was fixed to reflect the actual division of work.
- R2's actual selection conflicts with the earlier power-rating advice; kept in the record as a follow-up check. The earlier recommendation of a C2 code also cannot be treated as the confirmed actual part number.

### 7.2 Current ability: separating what I can do, what I understand and what is unverified

| Category | Evidence so far |
|---|---|
| Independent operation or self-directed exploration | Hand-drew a simple circuit; filtered resistors; placed several parts; found Alt+W independently; tried net ports and a capacitor; drew the main circuit myself; tried routing, the board outline and 3D |
| Completed with explanation or guidance | Project configuration; choosing part codes; the delay-circuit topology; converting to PCB; board-outline and DRC operations |
| The user explicitly stated understanding | The meaning of τ; the GND reference; the difference between net ports and physical connectors; equivalent connection by same-name nets; how 3D connects abstract symbols to physical objects |
| Done automatically by the software | The initial footprint layout when converting schematic to PCB, net ratlines, interactive routing avoidance, the 3D model, DRC rule checking |
| Not yet mastered or verified | Independent complex circuit design, real parameter selection, complex layout planning, layer changes/vias/copper pours, BOM, Gerber, simulation, manufacturing, soldering this board and power-up verification |

## 8. Where to continue next time (no need to re-read this whole record)

Start with one minimal action: open `261214学习1`, confirm the project path and save state, and back up the current version. This version is the learning result completed for the first time; keep it and do not overwrite it. If changes are needed, create the next version and note what changed and why.

Then choose the next step according to the teacher's task and the time available, rather than starting everything at once:

1. Check the part number, rated parameters, footprint and pin mapping of each physical component in the schematic; deal with the H1 warning.
2. Check the five nets in section 5.1 through the net panel on the left against the PCB pads; re-run the schematic check and the PCB DRC.
3. After backing up, do one round of layout optimisation: shorten the copper, add +/− silkscreen to the connector, and understand why component placement affects routing; there is no need to change the circuit function for appearance.
4. For real verification, prefer simulation, or a low-voltage current-limited supply test under the teacher's supervision, watching the LED while pressing and releasing; check the power rating, capacitor polarity, button type and supply connection. Follow the lab rules when using a soldering iron.
5. Find the teacher's formal Shield assignment brief, choose the microcontroller/module actually to be connected, and then research pins, voltage, power and interfaces according to the functional requirements. This practice does not mean the formal assignment is complete.
6. If the teacher allows fabrication, learn to export the Gerber, BOM and pick-and-place coordinates (needed for assembly), and review the factory requirements and manufacturing preview before ordering. None of these operations were completed in this record.

Nothing was physically produced this time, so next time it should not be written as “the circuit has already run successfully”. At this learning stage, completing the whole experience of digital design from schematic to PCB is itself real progress.

## 9. Sources and verification notes

### Original material for this session

- The complete learning conversation with ChatGPT from 2026-12-14 to 2026-12-15: used to record the actual operations, questions, the user's own words and the teaching process.
- The 23 original WebP screenshots/photos uploaded in this conversation: all kept with the archive, with the original file names retained and a sequential number added; Figures 01–23 in the text correspond one-to-one with the attachments.
- `原始记录_Cardboard Project Review and Electronic Design Launch_20261208.docx`: the class recording transcript, mainly pages 20–36 (on the course's electronics design goals, components and software demonstration). The transcript may contain speech-recognition errors and was not used as a precise source of part numbers.
- `Class 01 - Program_ 制造万物 5000292001801.pdf`: lab operating rules on page 1. `Class 01 - Lesson Notes_ 制造万物 5000292001801.pdf`: course background on hands-on practice, process documentation and AI use for learning.

### Official software documentation cross-checked while compiling

- [Professional edition introduction (project formats eprj2/eprj3)](https://prodocs.lceda.cn/cn/introduction/introduction/index.html)
- [Professional edition quick start](https://prodocs.lceda.cn/cn/quick-start.html)
- [Schematic design](https://prodocs.lceda.cn/cn/private/designer/design-schematic.html)
- [Placing devices](https://prodocs.lceda.cn/cn/schematic/place-device/index.html)
- [Shortcuts and different configurations](https://prodocs.lceda.cn/cn/introduction/hotkeys/index.html)
- [Update/convert schematic to PCB](https://prodocs.lceda.cn/cn/schematic/design-update-convert-schematic-to-pcb/index.html)
- [PCB design](https://prodocs.lceda.cn/cn/private/designer/design-pcb.html)
- [Single routing](https://prodocs.lceda.cn/cn/pcb/route-single-routing/)
- [Border/board outline](https://prodocs.lceda.cn/cn/pcb/place-board-outline/)
- [C17557 part information](https://www.lcsc.com/product-detail/Chip-Resistor-Surface-Mount_UNI-ROYAL-Uniroyal-Elec_C17557.html); [cross-reference for part power ratings (unofficial data)](https://lrks.github.io/jlcpcb-economic-parts/index.html). The official product page could not be opened fully this time, so the power rating still needs to be checked directly against the formal datasheet.

### About the files

Markdown references the original images in `images/` with relative paths. The MD and the images folder must stay at the same level; downloading only the MD will not bring the images with it. This repository is that archive location: the 23 screenshots and the `261214学习1` project source files have all been committed with the repository (only Figure 02 has been privacy-processed as described above).
