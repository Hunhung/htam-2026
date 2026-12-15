[Source inventory](source-inventory.csv) · [Project source files](source/261214学习1/)

[中文](README.md) | [English](README.en.md)

[Bilingual web page](https://hunhung.github.io/htam-2026/assignments/assignment-05/eda-20261215-bilingual-review.html)

How Things Are Made 05 · A self-initiated practice attempt

# How Things Are Made 05｜From Schematic to PCB for the First Time

> **Note: this is a self-initiated practice attempt.** The teacher demonstrated a four-component lamp board in the 12-08 class. I used an AI Agent to help me understand some of the details and put together a fairly complete small attempt.

## Background: a small exploration of my own

The 12-08 class was about Shields, the expansion boards for microcontrollers. What was actually demonstrated was a very small four-component circuit: one LED, one resistor, one switch and a two-pin header. On my version I added a polarized electrolytic capacitor C2 (1000μF), and a 220Ω R2 in series in front of it to limit the current. The effect I wanted: hold the button and the LED lights while the capacitor charges; release it and the capacitor discharges through R1 and the LED, so the light fades out.

- Study time: 2026-12-14
- Project: `261214学习1`
- Software: EasyEDA（嘉立创 EDA）Professional, semi-offline client, V4.1.126 → V4.1.128
- Result: schematic, PCB routing, board outline and 3D preview are all done, PCB DRC reports 126 checks and 0 problems. Fabrication and simulation were not done afterwards.

## 1. Creating the project

The software opens on a schematic example that ships with it: library on the left, properties panel on the right, and a drawing in the middle with a square-wave generator and a sine-wave converter. Just start a new project.

![Figure 01](images/01_image(7).webp)

**Figure 01｜Initial screen:** the sample project and teaching notes that ship with the software, version V4.1.126.

![Figure 02](images/02_image(8).webp)

**Figure 02｜New project window:**

| Item | Handling |
|---|---|
| Project | `261214学习1` |
| File format | eprj3 (Git friendly). eprj2 is a single database file; eprj3 stores the project as a folder of several files, which suits version control better |
| Template | left empty |
| Description | optional text |
| Project path | defaults to LCEDA-Pro/projects under OneDrive, which is the path in the screenshot |

![Figure 03](images/03_image(9).webp)

**Figure 03｜Project created:** Board1, Schematic1, P1, PCB1 and Panel1 appear on the left, and the software is downloading the 4.1.128 update.

The project tree looks like this:

```text
261214学习1
├── Board1
│   ├── Schematic1
│   │   └── 1. P1
│   └── PCB1
└── Panel1
```

- Project: the container for the design files.
- Board1: the design unit for one board.
- Schematic1 / P1: the schematic, and the page you actually draw on.
- PCB1: the page where footprints, copper and the board outline live.
- Panel1: the panelization page.

Double-click `1. P1` to open a blank schematic.

![Figure 04](images/04_image(10).webp)

**Figure 04｜Blank schematic:** the white grid is the work area. The red border and the title block at the bottom right are just the sheet format.

## 2. From a circuit on paper to symbols in EDA

Before drawing anything I sketched the simplest circuit on paper: a battery, a resistor and a diode in one loop. The long line is the battery positive terminal; going by this drawing, the diode cathode bar is on the left, so normal forward current flows through it from right to left.

![Figure 05](images/05_image(20261214-162609).webp)

**Figure 05｜My circuit:**

In EDA, each component package carries its symbol, pins, footprint, parameters and purchasing information, and sometimes a 3D model; the software uses all of that to match the symbol on the sheet to a real part.

| Concept | Meaning |
|---|---|
| Symbol | the electrical function graphic |
| Reference | the designator inside the project, e.g. R1, LED1, C2 |
| Pin | an electrical connection point, e.g. resistor 1/2, diode A/K |
| Footprint | the actual pads, drill holes, relative positions and outline |
| Device | the library object that links symbol, footprint and device data |
| Part number / supplier code | the actual part in use |

## 3. Finding parts: I picked the wrong entry first

I first clicked the "Components" tab under Engineering Design on the left, which showed Schematic1 (0).

![Figure 06](images/06_image(20261214-163357).webp)

**Figure 06｜Wrong entry:** this is the list of parts already placed in the project, not a place to search for parts.

The place to take parts from is at the top: Place → Device (it may also read Device / Reusable module), the chip icon on the toolbar, or Shift+F. The common library on the left also gives you preset parts directly.

![Figure 07](images/07_image(20261214-163703).webp)

**Figure 07｜Device library:** you can filter by category, brand, footprint, capacitance or resistance and tolerance, or search by part number and product code. Prices, stock and datasheets appear because the EDA is linked to the parts store; placing a part is not ordering it.

In the screenshot I stopped on `FCC0805B104K500DT`: 0805 size, 100nF capacitance, ±10% tolerance, 50V rating, product code C5137467. The 100nF was just an example I happened to click; it cannot produce a visible delay.

## 4. Capacitors and τ: understanding the capacitor

τ is the time constant in the formula τ=RC.

![Figure 08](images/08_image(20261214-164528).webp)

**Figure 08｜Where I got stuck:** I only saw the two results τ=RC and 63.2%, and did not work out what τ was, which parts are fixed and which can change, so I assumed it was a universal constant.

Q = C × U: Q is charge in coulombs, C is capacitance in farads, U is the voltage across the capacitor. At the same voltage, a larger capacitance needs more charge.
E = ½CU²: the energy stored in an ideal capacitor, in joules. At the same voltage, a larger capacitance stores more.

Electrolytic capacitors are polarized and must not be connected backwards.

### Why time is involved

Charge does not flow into a capacitor in unlimited amounts instantly. Current is how much charge moves per second; if there is more charge to move, or less moving per second, reaching the same voltage takes longer.

For an ideal constant-voltage source charging a capacitor through a resistor (fixed R and C, capacitor starting at 0V, no other parallel load), with supply voltage Vs:

- Total charge the capacitor eventually needs: Qfinal = C × Vs.
- At the start the capacitor is at 0V, so the resistor takes all of Vs and the initial current is I0 = Vs/R.
- Total charge divided by the initial charging rate: Qfinal / I0 = (C × Vs)/(Vs/R) = RC.

The unit of that result is indeed seconds: Ω × F = (V/A) × (Coulomb/V) = Coulomb/A = s. It is a characteristic time, not how long it takes to fill up, because the initial current does not stay constant.

### Why it charges more slowly

The capacitor gradually builds up its own voltage Uc. The voltage across the series resistor is Vs − Uc, so the current is I = (Vs − Uc)/R; the closer Uc gets to Vs, the smaller the current.

Because of that, the ideal model has no finite "fully charged" time, which is why τ is used as a single scale to describe how fast it changes.

### What τ has to do with the fixed 63.2%

The time constant of a first-order RC circuit is defined as:

**τ = R × C (in seconds)**

The ideal charging formula is Uc(t) = Vs × (1 − exp(−t/τ)). Substituting t=τ gives Uc/Vs = 1 − exp(−1) ≈ 0.632. exp is the exponential function; no differential equations are needed here.

τ is therefore the time to charge from 0V to about 63.2% of the final voltage.

### Why this matters for design

Changing R and C changes how the voltage varies over time, which is useful for light fades, button debouncing, filtering and timing. Real applications usually need transistors, comparators or dedicated driver circuits to do it accurately.

The LED branch on this board is not a pure linear resistor, and there is a parallel load while charging, so **you cannot take τ=R1×C2 or R2×C2 as the number of seconds until the LED goes out**.

## 5. Resistor, LED, wires and nets

Back in the device library: pick the resistor category, filter footprint 0805 and resistance 330Ω, apply the filters.

![Figure 09](images/09_image(20261214-164936).webp)

**Figure 09｜Filtered results:** I picked the third item, `0805W8F3300T5E` (C17630).

0805 is a common imperial SMD size code, nominally about 2.0 × 1.25 mm.

![Figure 10](images/10_image(20261214-165252).webp)

**Figure 10｜R1 placed:** Schematic1 (1) on the left means one component is already in the project.

The properties on the right are: reference R1, footprint R0805, value 330Ω, supplier LCSC, supplier code C17630, add to BOM yes, transfer to PCB yes.

Next the LED. Place → Device / chip icon / Shift+F, search `C84256`, and place a red 0805 LED, part number NCD0805R1.

![Figure 11](images/11_image(20261214-165435).webp)

**Figure 11｜LED and resistor:** two components are placed. The two arrows pointing out of the LED mean it emits light; the bar in the diode symbol is the cathode K, facing left in this drawing, with the anode A on the other side. Grey dots mark pin ends that are not connected yet.

The short blue line is an editing indicator shown when a component is selected; it helps you see which text belongs to which component.

Then the wires. The menu is Place → Wire, the toolbar has a polyline icon with endpoints, and the professional edition defaults to Alt+W (the standard edition uses W, and it is configurable). Click the grey dot on the right of the LED, then the grey dot on the left of the resistor, and press Esc. A green line between the pins means they are electrically connected.

![Figure 12](images/12_image(20261214-165914).webp)

**Figure 12｜Connected wire:**

A net is the whole set of nodes, pins and wires that are electrically connected. Net names in a schematic can be generated automatically; the same net has to be really connected in the PCB, and copper of different nets must not touch.

## 6. I put the capacitor in the wrong place

I first put NET1 and NET2 at the two ends, thinking they were the actual input and output connectors. They are net ports (Net Port), which only express logical connection and signal direction; they are not physical parts you can plug a supply into.

![Figure 13](images/13_image(20261214-170142).webp)

**Figure 13｜Net ports:** I thought this was the power connector; it is only a connection marker on the sheet.

Then I placed a 100nF C1 and put the LED, resistor and capacitor in one series branch.

![Figure 14](images/14_image(20261214-170240).webp)

**Figure 14｜The capacitor in series:** I wrongly put the capacitor in series in the circuit; to make the LED fade out, the capacitor should be in parallel with the LED.

Later I deleted the two NET ports and C1, replaced them with a 1000μF polarized electrolytic capacitor C2, put the capacitor in parallel with the LED+R1 branch, and put R2 and the button in series in front of the shared positive end.

## 7. Finishing the circuit: GND, +5V, button and power connector

![Figure 15](images/15_image(20261214-171021).webp)

**Figure 15｜The finished main circuit:** LED1, R1, C2, R2, SW1, +5V and GND are all placed. The C2 positive terminal faces right and connects between R1 and R2; the negative terminal goes to GND.

GND is the point that represents 0V, in practice the negative terminal of the supply.

Place → Net label; the first row of the floating toolbar lets you pick +5V and GND directly (the three-line icon).

Then the power connector. From the common library pick a two-pin, 2.54 mm pitch pin header, or find one under Place → Device. 2.54 mm is the centre-to-centre distance between adjacent pins, i.e. 0.1 inch. I defined pin 1 as the external +5V and pin 2 as GND; a pin header has no inherent polarity.

![Figure 16](images/16_image(20261214-171408).webp)

**Figure 16｜Complete schematic:** I wired H1 straight back to the existing circuit with long wires.

The equivalent drawing is an important part here, and it is not the same as what we learned in high school. In high school we aimed at one complete circuit diagram, but real circuits are far more complex, so we do not run every wire that should reach the negative terminal back to it; instead GND represents the negative terminal (the 0V reference).

```text
A. Fully drawn out
      ┌─ SW1 ─ R2 ───●── R1 ─ LED ──┐
      │              │              │
      │              └── (+C2−) ────┤
      │                             │
   H1.1                           H1.2
    +5V                            GND

B. Same net name (no long wire across the page)
 +5V ─ SW1 ─ R2 ─●─ R1 ─ LED ─ GND
                  └─ (+C2−) ─── GND

 +5V ─ H1.1       H1.2 ─ GND
```

The nets and components on this board are:

| Net (functional name, not the software's automatic net name) | Connected ends |
|---|---|
| +5V | H1.1, SW1.2 |
| Node after the button | SW1.1, one end of R2 |
| Capacitor positive node A | the other end of R2, one end of R1, C2 positive |
| LED anode node | the other end of R1, LED anode (footprint pin 2, from the screenshot) |
| GND | H1.2, C2 negative, LED cathode (footprint pin 1, from the screenshot) |

| Ref | Component and value | Part number / code |
|---|---|---|
| R1 | 330Ω, 0805 SMD resistor | UNI-ROYAL 0805W8F3300T5E, C17630, confirmed in the screenshot |
| R2 | 220Ω, 0805 SMD resistor | UNI-ROYAL 0805W8F2200T…, C17557, code confirmed in the screenshot; the full part number has to be checked from the code |
| LED1 | red 0805 LED | NCD0805R1, C84256, confirmed in the screenshot |
| C2 | 1000μF, polarized through-hole electrolytic | the screenshot confirms the value, polarity and through-hole footprint; 16V and C89788 were suggested earlier, but the exact part number, code and voltage rating actually selected are not confirmed |
| SW1 | two-pin SMD button | visible in the screenshot and the 3D view; exact part number, whether it is normally open, and the current rating still need checking |
| H1 | two-pin header, planned 2.54mm pitch | picked from the general library, footprint and body visible in the preview; the purchasing part-number warning is not resolved |

C1 (100nF) was a trial part that has been replaced and is not counted among these six. The pin 1/2 assignment of H1 is my own choice; adding +/− silkscreen later would reduce the risk of plugging it in backwards.

The values were estimated like this: 5V supply, red LED forward drop taken as about 2V, aiming for around 10mA, which gives (5−2)/0.01=300Ω, so I picked the common 330Ω. That calculation assumes a single current-limiting resistor. With R2 added, the steady-state LED current is smaller — using the same 2V estimate, with the button held and the capacitor at steady state, I ≈ (5−2)/(220+330) ≈ 5.45mA and the capacitor settles at about 5−0.00545×220 ≈ 3.8V. A real LED's forward drop varies with current and temperature, so this is an estimate, not a measurement.

R2 limits the initial charging current. Assuming the capacitor starts at 0V, an ideal 5V supply and the switch closed, the initial current through R2 is at most about 5/220 = 22.7mA and the initial power about 5²/220 = 0.114W, dropping from there. The part data I found shows C17557 usually rated 125mW (1/8W), while the advice I had seen earlier was at least 0.25W; the two do not match. That needs checking against the datasheet, pulse conditions and derating, and it would be better to pick a higher-rated part and check the footprint before building it for real. **This is not something DRC can check for me.**

## 8. Moving to the PCB: footprints, ratlines, routing

After saving the schematic, Design → Update/Convert Schematic to PCB. The software generates the initial PCB layout from the components, footprints and nets in the schematic.

![Figure 17](images/17_image(20261214-171715).webp)

**Figure 17｜Confirm import:** all six physical components show as "add component": C2, H1, LED1, R1, R2, SW1. +5V and GND do not come in as components, which again shows the difference between a net label and a part.

After clicking Apply Changes, a yellow warning appears at the bottom: **H1 component attributes do not match the supplier code; device standardization is recommended.** It did not block the conversion, and I did not resolve it either.

![Figure 18](images/18_image(20261214-171842).webp)

**Figure 18｜First look at the PCB:** black canvas, red pads, yellow silkscreen, grey through-hole pads, blue-violet ratlines. The capacitor is clearly much larger than an 0805 resistor; that size difference is invisible in the schematic.

| Element | What it is in reality |
|---|---|
| Red rectangle | top-layer SMD pad, the actual copper and solder area |
| Grey round or square pad with a hole | the hole and copper ring a through-hole pin needs (colour depends on the layer) |
| Yellow outline and reference | top-layer silkscreen, the assembly and identification marks |
| Blue-violet thin line | a ratline, a reminder of a physical connection not made yet |
| Black background | the editing canvas |

On layers: top and bottom are the conductive copper layers; silkscreen is text and graphics; solder mask defines where copper is exposed and where it is covered; the board outline defines the shape. When two different nets have to cross, you can go through both layers with a via.

Routing uses Route → Single Route. First make the red top layer the active copper layer on the right, click the start pad, move the mouse, then click the target pad on the same net. The first one was LED1's right pad → R1's left pad; a red copper track of some width appears and the matching ratline disappears.

![Figure 19](images/19_image(20261214-172408).webp)

**Figure 19｜Routed:** the software finds part of the path itself in the current mode, avoids obstacles and follows the constraints. This track is rather long, and a few sections run close to other pads or across component outlines.

## 9. Board outline and 3D preview

First switch the unit dropdown at the top to mm (shortcut Q). Then Place → Border/Board outline, choose a rectangle, and draw a closed outline around all components and copper. Note that the board outline layer is selected, not an ordinary silkscreen rectangle.

![Figure 20](images/20_image(20261214-172704).webp)

**Figure 20｜Outline and properties:** 35.687 mm wide, 25.908 mm high, corner radius 0 mm, and the rectangle is on the board outline layer. You can edit the size and corners directly on the right.

The board shape and the circuit logic can be fairly independent. Later, within what the manufacturing rules allow, other shapes are worth trying, and it can also be combined with 3D-printed enclosures or laser-cut structures.

Then click 3D at the top (or go through the View menu).

![Figure 21](images/21_image(20261214-172735).webp)

**Figure 21｜3D preview, angle one:** the blue board, the through-hole capacitor, the header, the button and the SMD parts become one visible object for the first time. The panel on the right shows board thickness 1.6 mm, top and bottom copper 0.035 mm each, dielectric 1.510 mm, solder mask 0.010 mm on each side.

![Figure 22](images/22_image(20261214-172742).webp)

**Figure 22｜3D preview, angle two:** you can directly feel how big the capacitor is, how much space the parts take, where the copper runs and what shape the board is. The blue and gold are preview appearance settings.

A lot of things only line up when you see the 3D view: schematic symbols are not to scale, the footprint decides where a part sits, the board outline decides the final shape, the silkscreen is the white text on the board, and the copper is the real connection on the board.

## 10. DRC and where things stand

Back in the PCB editor, Design → Check DRC at the top, or the DRC button on the toolbar. DRC (Design Rule Check) checks connections, track width, clearance and so on against the current rules; what exactly it checks depends on how the rules are configured.

![Figure 23](images/23_image(20261214-172816).webp)

**Figure 23｜DRC result:** "DRC check complete, no problems found", 126 checks, all (0).

**Passing DRC does not mean the circuit is correct, and does not mean it can go straight to production.** Nothing has been powered, simulated, checked against Gerber output, or matched against purchasing.

| Item | Current record |
|---|---|
| Physical components | 6 |
| Rectangular outline | 35.687 × 25.908 mm, corner radius 0mm |
| Copper layers | 2-layer board, the visible routing is all on the red top layer |
| Preview board thickness | 1.6mm |
| Preview appearance | blue board, gold pads |
| PCB DRC | 126 checks, 0 problems |
| Schematic check | an H1 device standardization warning appeared; the re-check result is not confirmed |
| 3D | preview works |
| Fabrication / assembly | not done |
| Power-up / delay | not simulated or measured |

## 11. What I take away

The main problem is converting the ideal circuit knowledge from high school into something usable in practice, and into the ability to draw a PCB in EasyEDA. The circuits work the same way in reality; what has to be dealt with is the non-ideal behaviour and the different ways of expressing the same thing.

## File downloads

| File | Content |
|---|---|
| [Project file](source/261214学习1/261214学习1.eprj3) | eprj3 folder format, references the sub-files below |
| [Schematic page](source/261214学习1/sch/Schematic1/P1.esch2) | symbols and nets |
| [PCB file](source/261214学习1/pcb/PCB1.epcb2) | footprints, copper and board outline |
| [Panel file](source/261214学习1/panel/Panel1.epan2) | not used this time |
| [Project format notes](source/261214学习1/eprj3-intro.md) | what eprj3 is and how it is organized |
| [23 original screenshots](images/) | numbered in order of operations, file names kept as they were |
| [Source inventory](source-inventory.csv) | mapping between each image and each project file |
