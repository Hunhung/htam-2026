[File inventory](source-inventory.csv) · [Project source files](source/261214学习1/)

[中文](README.md) | [English](README.en.md)

[Bilingual web page](https://hunhung.github.io/htam-2026/assignments/assignment-05/eda-20261215-bilingual-review.html)

How Things Are Made 05 · A self-directed practice attempt

# How Things Are Made 05｜From Schematic to PCB for the First Time

> **Note: this is a self-directed practice attempt, not a course assignment.** What the teacher demonstrated in the 12-08 class was a small four-component lamp board. I added a capacitor and a charging current-limiting resistor on top of it, because I wanted to see the “hold to light, release and it fades slowly” effect. I filed it under 05 to follow the course sequence, but I'm not submitting it as formal coursework.

## Background: a little exploration of my own

The 12-08 class was about the Shield — the expansion board you make for a microcontroller. What was actually demonstrated in class was a very small four-component circuit: one LED, one resistor, one switch and a two-pin header. I added two things to that circuit — a polarised electrolytic capacitor C2 (1000μF), and a 220Ω R2 in series ahead of the capacitor to limit the current. The effect I wanted: while I hold the button the LED is lit and the capacitor charges at the same time; after I let go, the capacitor discharges through R1 and the LED, and the light fades out slowly.

Just a little exploration of my own. No assignment asked for it, and I wasn't planning to have it fabricated.

- Study time: late night 2026-12-14 into the early hours of 12-15
- Project name: `261214学习1`
- Software: EasyEDA（嘉立创 EDA）Professional edition, semi-offline client, V4.1.126 → V4.1.128
- Result this time: schematic, PCB routing, board outline and 3D preview all done; PCB DRC 126 checks, 0 problems. No fabrication, no power-up, no simulation.

## 1. Creating a project: stuck on settings nobody explains

What I saw first when I opened the software was a schematic sample that ships with it: common libraries on the left, a properties panel on the right, and a sheet in the middle with square-wave generation and sine-wave conversion drawn on it. I wasn't trying to understand it, I just went straight to File → New → Project.

![Figure 01](images/01_image(7).webp)

**Figure 01｜Initial screen:** the sample project and the teaching notes that ship with the software, version V4.1.126. My own design hasn't started yet.

The first place I really got stuck wasn't the drawing, it was those settings in the new-project window — and not one of them is explained anywhere in the interface.

![Figure 02](images/02_image(8).webp)

**Figure 02｜New project window:** the first real obstacle was all those unexplained settings.

| Setting | What I did this time |
|---|---|
| Project | Typed `261214学习1` |
| File format | Chose eprj3 (Git-friendly). eprj2 is a database-based single-file format; eprj3 stores the project as several files in a project directory, which suits version control better |
| Template | Left empty, started from blank |
| Description | Optional explanatory text; didn't write one this time |
| Project path | Defaults to LCEDA-Pro/projects under OneDrive — that's the path in the screenshot |

![Figure 03](images/03_image(9).webp)

**Figure 03｜Project created:** Board1, Schematic1, P1, PCB1 and Panel1 appear on the left, and the software is downloading the 4.1.128 update at the same time.

The project tree is structured like this:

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
- Schematic1 / P1: the schematic, and the page you actually draw on.
- PCB1: the editing page where footprints, copper and the board outline live.
- Panel1: the panelisation page, not used this time. It sits at the same level as Board1, not underneath it.

Double-click `1. P1` to open the blank schematic.

![Figure 04](images/04_image(10).webp)

**Figure 04｜Blank schematic:** the white grid is the workspace. The red border and the title block in the bottom-right corner are only the schematic sheet's layout, not the PCB cut outline. On the right are the sheet properties, currently A4 — I didn't change them.

## 2. From a circuit drawn on paper to symbols in the EDA

Before drawing, I drew it once on paper: battery, resistor and diode in one loop. The long line is the battery's positive terminal; going by that drawing, the diode's cathode bar is on the left, so conventional forward current passes through the diode from right to left.

![Figure 05](images/05_image(20261214-162609).webp)

**Figure 05｜The circuit I drew:** the starting point for the schematic; I didn't need to learn how to draw a simple loop all over again.

But in an EDA a component is not just a symbol. It carries a symbol, pins, a footprint（封装）, parameters and purchasing information at the same time, and some also have a 3D model. The software uses all of that to tie the symbol on the sheet to a real part.

| Concept | Meaning |
|---|---|
| Symbol（符号） | An abstract drawing of electrical function, not drawn to physical size |
| Reference designator（位号） | The number inside the project, e.g. R1, LED1, C2 |
| Pin（引脚） | An electrical connection endpoint of the component, e.g. resistor 1/2, diode A/K |
| Footprint（封装） | The actual pads, drills, relative positions and outline |
| Device（器件） | The library object that links symbol, footprint and part information together |
| Part number / supplier code | Which physical part you actually buy; not the same thing as the designator |

## 3. Finding parts: I clicked the wrong entry first

At first I clicked the “Components” tab under “Engineering design” on the left, which showed Schematic1 (0).

![Figure 06](images/06_image(20261214-163357).webp)

**Figure 06｜Wrong entry:** this is the list of components already placed in this project, not the place to search for parts. I went round in circles here before I realised I'd picked the wrong thing.

The real place to get parts is at the top: Place → Device (it may also show as Device / Reusable module), there's a chip icon on the toolbar, and the shortcut is Shift+F. The “Common library” on the left also lets you grab preset parts directly.

![Figure 07](images/07_image(20261214-163703).webp)

**Figure 07｜Parts library:** you can filter by category, brand, footprint, capacitance or resistance, and tolerance, or search directly by part number and product code. Prices, stock and datasheets show up because the EDA is linked to a parts store — placing a part is not the same as ordering one.

In the screenshot I stopped on `FCC0805B104K500DT`: 0805 size, 100nF capacitance, ±10% tolerance, 50V rated voltage, product code C5137467. The 100nF is just an example I happened to click on; it can't produce a visible delay.

## 4. Capacitors and τ: where I got stuck the longest

I got stuck the moment I scrolled to the capacitors in the parts library: does a bigger capacitor charge more slowly? What on earth is τ? At first I thought τ was one fixed value shared by every circuit.

![Figure 08](images/08_image(20261214-164528).webp)

**Figure 08｜Where I got stuck:** At that point I only had the two results τ=RC and 63.2% to look at. I had not worked out what τ actually was, which parts are fixed and which can change, so I wrongly assumed it was a universal constant.

Let me get the capacitor itself straight first. The simplest capacitor is two conductors with a layer of insulating dielectric between them. Connect a supply and equal, opposite charges build up on the two sides, forming an electric field and storing energy. The two plates are not a wire; while charging there can be current in the circuit, but in the ideal DC steady state the charging current tends to zero.

- Q = C × U: Q is charge in coulombs; C is capacitance in farads; U is the voltage across the capacitor. At the same voltage, a larger capacitance needs more charge.
- E = ½CU²: the energy stored in an ideal capacitor, in joules. At the same voltage, a larger capacitance stores more energy.
- 1 F = 1000 mF = 1,000,000 μF; 1 μF = 1000 nF = 1,000,000 pF.

The 100nF that turned up in the library this time is 0.1μF; the 1000μF I switched to later is 10,000 times that. The 16V rating is a voltage-withstand spec, not a requirement to connect a 16V supply — this board runs at 5V. Electrolytic capacitors are polarised and must not be connected backwards.

### Why time is involved

Charge doesn't get into a capacitor instantaneously and without limit. Current says how much charge moves per second; if there's more charge to move, or less of it moves per second, reaching the same voltage takes longer.

For an ideal circuit where a constant-voltage source charges a capacitor through a resistor (fixed R and C, capacitor starting at 0V, no other parallel load), with supply voltage Vs:

- The total charge the capacitor eventually needs: Qfinal = C × Vs.
- At the start the capacitor is at 0V, so the resistor takes the whole Vs and the initial current is I0 = Vs/R.
- Divide the total charge by the initial charging rate: Qfinal / I0 = (C × Vs)/(Vs/R) = RC.

The unit of that result really is seconds: Ω × F = (V/A) × (Coulomb/V) = Coulomb/A = s. It describes a characteristic time, not “how long until it's full”, because the initial current doesn't stay constant.

### Why it gets slower the more it charges

The capacitor gradually builds up its own voltage Uc. The voltage across the series resistor is Vs − Uc, so the current is I = (Vs − Uc)/R; the closer Uc gets to Vs, the smaller the current.

Assume Vs=5V and a fixed resistor:

| Capacitor voltage right now | Voltage across the resistor | Charging current |
|---|---|---|
| 0V | 5V | maximum |
| 1V | 4V | smaller |
| 3V | 2V | smaller still |
| 4.9V | 0.1V | very small |
| approaching 5V | approaching 0V | approaching 0 |

It's precisely because charging gets slower and slower that the ideal model has no finite “absolutely full time”, which is why τ is used as one common scale for describing how fast or slow it is.

### What exactly is the relationship between τ and 63.2%

The time constant τ（时间常数）of a first-order RC circuit is defined as:

**τ = R × C (unit: seconds)**

The ideal charging formula is Uc(t) = Vs × (1 − exp(−t/τ)). Substitute t=τ and you get Uc/Vs = 1 − exp(−1) ≈ 0.632. exp is the exponential function; you don't need to be able to solve differential equations here.

| What it is | Is it fixed? |
|---|---|
| 63.2% | A fixed mathematical result — as long as the circuit meets the conditions above it's always this, not a number someone picked at random |
| τ | A constant for one specific ideal circuit with a given R and C; change the circuit and it changes |
| R, C | Determined by the parts and the design; you can adjust them |
| 3.16V | The 63.2% point at this example's 5V final voltage; change the supply and it changes too |

So τ is the time it takes to charge from 0V to about 63.2% of the final voltage. Discharging through a pure resistor, after τ about 36.8% of the initial voltage is left; after 5τ, ideal charging reaches about 99.3%. Those last two points are comparisons I added while writing this up — I didn't measure them.

### Two sets I compared myself

| Circuit | R | C | τ | Time to 5V × 63.2% | Ideal energy stored at 5V steady state |
|---|---:|---:|---:|---:|---:|
| A | 1000Ω | 100μF | 0.1 s | 0.1 s | 1.25 mJ |
| B | 1000Ω | 1000μF | 1 s | 1 s | 12.5 mJ |
| C | 10000Ω | 100μF | 1 s | 1 s | 1.25 mJ |

B and C have the same time constant, so with the same supply and the same initial state the two voltage curves are identical. But B's capacitance is 10 times C's, its charging current is also 10 times, and both the charge it has to move and the energy it stores are 10 times. That's the difference between “the voltage changes at the same speed” and “the same amount of charge actually moves per second”.

The way I made sense of it was a water tank: B is a big tank filling fast, C is a small tank filling slowly, and the two can take the same time to reach the same fraction. In a real RC circuit the inflow rate changes with the capacitor voltage, so it can't be treated as a constant inflow.

My judgement was that a capacitor like B's should keep the LED lit longer while discharging. That step is a judgement, not a measurement.

### What use is this for design

Change R and C and you change how voltage varies with time — that feeds into light fades, button debouncing, filtering and timing. Real applications usually need transistors, comparators or dedicated driver circuits to do it more precisely.

The LED branch on this board is not a pure linear resistor, and there's a parallel load while charging, so **τ=R1×C2 or R2×C2 must not be taken directly as the number of seconds until the LED goes out**. That's something I'll have to settle with simulation or a real board next time.

## 5. Resistors, LEDs, wires and nets

Back to the parts library. Pick the resistor category, filter the footprint to 0805, filter the resistance to 330Ω, apply the filter. Watch out: 330mΩ, 330Ω and 330kΩ are three completely different things — don't go by the digits alone.

![Figure 09](images/09_image(20261214-164936).webp)

**Figure 09｜Filter results:** 381 matches in total. The same value and footprint still come in different manufacturers, tolerances, power ratings and purchasing categories. I picked the third entry in the screenshot, `0805W8F3300T5E` (C17630): basic library, 0805, 330Ω.

0805 is a common imperial SMD size code, nominally about 2.0 × 1.25 mm. Picking this footprint was a design decision I made myself — a 330Ω resistor doesn't have to be this size. The actual pad dimensions follow the footprint and the datasheet.

Click “Place” on the right of the part row, move the mouse, left-click once on the canvas, Esc to stop placing continuously. Press space to rotate while placing; when moving or deleting, make sure the whole component is selected, not just the text beside it.

![Figure 10](images/10_image(20261214-165252).webp)

**Figure 10｜R1 placed:** Schematic1 (1) on the left means one component is already in. The R2 in the picture is still following the mouse waiting to be placed, so it doesn't count as a second resistor already placed; Esc cancels it.

In the properties on the right: reference R1, footprint R0805, value 330Ω, supplier LCSC, supplier code C17630, add to BOM yes, transfer to PCB yes. Normally you just leave these at their defaults — no need to go changing part numbers and footprints at random just to learn.

Next, place the LED. Place → Device / chip icon / Shift+F, search `C84256`, place the red 0805 LED, part number NCD0805R1.

![Figure 11](images/11_image(20261214-165435).webp)

**Figure 11｜LED and resistor:** two components now. The two arrows pointing outward on the LED mean it emits light; the bar inside the diode symbol is the cathode K, which faces left in this drawing, and the other side is the anode A. Grey dots mark pin endpoints that aren't connected yet.

While drawing I kept wanting to ask what that short blue line was. It's an editing indicator line shown when a component is selected, there to help you see how the text properties map onto the component. It isn't an electrical wire, it doesn't form a net, and it doesn't go into the PCB. Deselect and you can watch it change. In this version I never confirmed its exact name in the interface, so I'm not writing it down as a conclusion.

Then the wires. The menu is Place → Wire, the toolbar has the polyline-with-endpoints icon, and the Professional edition defaults to Alt+W (the Standard edition uses W, and it's customisable). Click the grey dot on the right of the LED first, then the grey dot on the left of the resistor, Esc to exit. A green line appears between the pins, which means they're electrically connected.

![Figure 12](images/12_image(20261214-165914).webp)

**Figure 12｜The wire connected:** the extra line on the right is just me practising, it doesn't count as a mistake.

A net（网络）is the whole of the nodes, pins and wires that are directly connected electrically. In the schematic the net name can be generated automatically; the same net eventually has to be really connected in the PCB, and copper of different nets must not touch.

## 6. At first I put the capacitor in the wrong place, in series

I first put NET1 and NET2 at the two ends, thinking they were the actual input and output connections. They're actually net ports（Net Port）, which only express a logical connection and signal direction — they're not physical parts you can plug a power cable into.

![Figure 13](images/13_image(20261214-170142).webp)

**Figure 13｜Net ports:** I thought this was the power connector; it's really just a connection marker on the sheet.

Then I placed a 100nF C1 and put the LED, resistor and capacitor in series as one branch.

![Figure 14](images/14_image(20261214-170240).webp)

**Figure 14｜The capacitor put in series:** what I was thinking at the time was “a capacitor in series in the loop will give me a delay”, and I also asked what the input and output were and whether it needed grounding.

If this series branch were connected to a DC supply of the right polarity, the capacitor's initial charging might give a brief current, but in the ideal steady state the current tends to zero, so the lamp wouldn't stay lit at all, let alone fade slowly after release. And 100nF is far too small — even if there were an effect you couldn't see it.

Later I changed it to: delete the NET ports at both ends and C1, use a 1000μF polarised electrolytic capacitor C2, put the capacitor in parallel with the LED+R1 branch, and put R2 and the button in series ahead of their common positive node.

## 7. Finishing the circuit: GND, +5V, the button and the power connector

![Figure 15](images/15_image(20261214-171021).webp)

**Figure 15｜The main circuit after the changes:** LED1, R1, C2, R2, SW1, +5V and GND are all placed. What's actually used is a push button, not the slide switch I first imagined. C2's positive end faces right and connects between R1 and R2; the negative end goes to GND.

Here I confirmed one thing: GND is the point that represents 0V, and in practice it connects to the supply's negative terminal. That's how it is for this board, which only has a 5V supply — we pick the negative terminal as the 0V reference and label it GND; +5V means 5V above that reference. GND isn't necessarily real earth, and it isn't always the negative terminal of any circuit's supply.

Place → Net label; the first row of the floating toolbar lets you pick +5V and GND directly (the three-bar icon). The label itself doesn't supply power and doesn't create a physical footprint. Within the same sheet, identical net names are enough to express a connection; for cross-sheet or hierarchical nets you also have to watch the software's scope.

Then the power connector. In the common library pick a two-pin, 2.54 mm pitch pin header, or find it under Place → Device. 2.54 mm is the centre-to-centre distance between adjacent pins, i.e. 0.1 inch. I decided pin 1 goes to the external +5V and pin 2 to GND; the header itself has no inherent polarity.

![Figure 16](images/16_image(20261214-171408).webp)

**Figure 16｜The complete schematic:** I wired H1 straight back to the existing circuit with long wires.

At first I didn't understand why the power connector had to be drawn as a separate block. Then I understood the equivalent way of drawing it:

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

Both drawings express the same set of connections. What gets saved is the long wires on the schematic; not one bit of copper on the real PCB is saved. The first time I saw this I really did stop for a second. The screenshot I finally handed in is still the direct wiring of A — I'm not assuming it was later changed to B.

The nets and components on this board are like this:

| Net (functional name, not the software's automatic net name) | Connected endpoints |
|---|---|
| +5V | H1.1, SW1.2 |
| Node after the button | SW1.1, one end of R2 |
| Capacitor positive node A | The other end of R2, one end of R1, C2 positive |
| LED anode node | The other end of R1, LED anode (footprint pin 2, per the screenshot) |
| GND | H1.2, C2 negative, LED cathode (footprint pin 1, per the screenshot) |

| Reference | Component and parameters | Part number / code |
|---|---|---|
| R1 | 330Ω, 0805 SMD resistor | UNI-ROYAL 0805W8F3300T5E, C17630, confirmed by screenshot |
| R2 | 220Ω, 0805 SMD resistor | UNI-ROYAL 0805W8F2200T…, C17557, code confirmed by screenshot; the full part number needs checking against the code |
| LED1 | Red 0805 LED | NCD0805R1, C84256, confirmed by screenshot |
| C2 | 1000μF, polarised through-hole electrolytic capacitor | Capacitance, polarity and through-hole footprint confirmed by screenshot; 16V and C89788 were suggested earlier, but the full part number, code and rated voltage finally selected are still unconfirmed |
| SW1 | Two-pin SMD push button | Visible in the screenshot and in 3D; the exact part number, whether it's normally open, and the current rating still need checking |
| H1 | Two-pin pin header, planned 2.54mm pitch | Picked from the generic library; footprint and physical preview visible; the purchasing part-number mismatch warning is still unresolved |

C1 (100nF) is a trial component that has been replaced, so it isn't counted among these six. H1's pin 1/2 assignment is my own decision; later I could add +/− silkscreen（丝印）to reduce the risk of plugging it in backwards.

The parameters were estimated like this: 5V supply, red LED forward drop estimated at 2V, aiming for around 10mA, which gives (5−2)/0.01=300Ω, so I picked the common 330Ω. That's the calculation with only one current-limiting resistor. Once R2 is added, the LED's steady-state current is smaller — with the same 2V estimate, holding the button with the capacitor at steady state gives I ≈ (5−2)/(220+330) ≈ 5.45mA, and the capacitor's steady-state voltage is about 5−0.00545×220 ≈ 3.8V. A real LED's drop changes with current and temperature, so this is only an estimate, not a measurement.

R2 is there to limit the initial charging current. Assuming the capacitor starts at 0V, the supply is an ideal 5V and the switch is closed, the initial current through R2 is at most about 5/220 = 22.7mA, and the initial power about 5²/220 = 0.114W, falling after that. The part data I looked up says C17557 is usually rated 125mW (1/8W), while the guidance I saw earlier said at least 0.25W — the two don't match. This needs rechecking against the datasheet, pulse conditions and derating requirements; before building it for real it would be best to switch to a part with a higher power rating and check the footprint. **This isn't something DRC can check for me.**

## 8. Moving to the PCB: footprints, ratlines, routing

Once the schematic is saved, Design → Update/Convert Schematic to PCB at the top. The software generates the PCB's initial layout from the components, footprints and net information in the schematic.

![Figure 17](images/17_image(20261214-171715).webp)

**Figure 17｜Confirming the import information:** all six physical components show as “add component”: C2, H1, LED1, R1, R2, SW1. +5V and GND don't come in as physical components, which confirms the difference between net labels and parts.

| Setting | What I did this time |
|---|---|
| Group by | Kept “object”, so I could look at each component separately |
| Include design rules | Left unchecked; this time I just practised with the PCB's default rules |
| Filter | Left empty |
| Changes | All checked (first import of six components) |
| Also update the nets of wires | Kept checked; there were no existing traces to migrate this time |
| Preferred library paths | Kept project and system |

After clicking “Apply changes”, a yellow warning appears at the bottom: **H1 component attributes don't match the supplier code; device standardisation is recommended.** It didn't block the conversion, but I didn't resolve it either.

![Figure 18](images/18_image(20261214-171842).webp)

**Figure 18｜First time in the PCB:** black canvas, red pads, yellow silkscreen, grey through-hole pads, blue-violet ratlines. The capacitor is obviously much bigger than the 0805 resistors — a size difference you can't see at all in the schematic.

| Interface element | What it is in reality |
|---|---|
| Red rectangles | Top-layer SMD pads — the actual copper surface and the place you solder |
| Grey circles/squares with holes | The holes and copper rings a through-hole pin needs (colour depends on the layer) |
| Yellow outlines, references | Top-layer silkscreen（丝印）, the marks for assembly and identification |
| Thin blue-violet lines | Ratlines（飞线）, hints of physical connections not yet made; they don't conduct and won't be manufactured |
| Black background | The current editing canvas, not the shape of the board |

On layers: top and bottom are conductive copper layers; silkscreen is text and graphics; solder mask decides where copper is exposed and where it's covered with insulation; the board outline decides the shape; ratlines are only an auxiliary layer. When two different nets need to cross you can use both layers plus a via, but I didn't practise layer changes or vias this time.

It was only at this point that I thought to ask: do I have to solder this myself in the end? Fabrication only gives you a bare board; SMT/assembly services can solder the parts they support, and the rest you might have to do yourself with a soldering iron. Whether the course requires me to solder is still unclear. According to the lab rules on page 1 of the Class 01 Program, using a soldering iron needs the teacher present.

For routing I used Route → Single route; there's a matching icon on the PCB toolbar, and the Professional edition defaults to Alt+W. First select the red top layer as the active copper layer on the right, click the starting pad, move the mouse, then click the target pad of the same net. The first one I practised was LED1's right-hand pad → R1's left-hand pad; a red copper line with width appears and the matching ratline disappears, which means it's connected.

![Figure 19](images/19_image(20261214-172408).webp)

**Figure 19｜The routed trace:** the software finds part of the path by itself according to the current mode, going round obstacles and obeying constraints. So I have to be clear about this: going round the pads was its doing — when I was clicking I hadn't actually worked out how to route it yet. This step counts as me choosing the connection and using the tool, plus the software's assisted avoidance; it's not me planning the route independently.

This trace is on the long side, and several sections run close to other pads or across component outlines. Repositioning things should improve it, but I didn't keep optimising this time. Trace-width design, vias and copper pours are all still unlearned.

## 9. Board outline and 3D preview

First switch the unit dropdown at the top to mm (shortcut Q). Then Place → Border/Board outline, choose a rectangular outline, and draw a closed frame outside all the components and copper. Watch out that the board-outline layer is selected, not an ordinary silkscreen rectangle. The 2mm all round is a practice value I chose myself, not a general manufacturing rule.

![Figure 20](images/20_image(20261214-172704).webp)

**Figure 20｜Board outline and properties:** width 35.687 mm, height 25.908 mm, corner radius 0 mm, with the rectangular outline shown on the board-outline layer. You can edit the size and corner radius directly on the right. There's a `*` on the PCB tab, meaning there were still unsaved changes at that point, so it should be saved once more before finishing.

A board's shape and its circuit logic can actually be separated. Later, within what the manufacturing rules allow, I could try shapes like a cat, an aeroplane or a mahjong tile, and combine them with 3D-printed enclosures or laser-cut structures. I didn't do any of that this time.

Then click 3D at the top (the 3D preview can also be reached from the View menu).

![Figure 21](images/21_image(20261214-172735).webp)

**Figure 21｜3D preview, angle one:** the blue board, the through-hole capacitor, the pin header, the button and the SMD parts become one visible whole for the first time. On the right it shows a board thickness of 1.6 mm, top and bottom copper 0.035 mm each, 1.510 mm dielectric and 0.010 mm solder mask on each side. These are the stack-up parameters of the current preview, not measurements of a physical object.

![Figure 22](images/22_image(20261214-172742).webp)

**Figure 22｜3D preview, angle two:** you can feel directly how big the capacitor is, how much room the components take up, where the copper runs and what shape the board is. The blue and gold are the preview's appearance settings; they don't mean I chose the same process when ordering.

A lot of things only lined up once I saw the 3D: a schematic symbol's size is not the physical size, the footprint decides where it gets mounted, the board outline decides the final shape, the silkscreen is those white characters on the board, and the copper is the connection that really exists on the board. I'd learned soldering before, so this was the moment the experience I already had in my hands connected up with the software logic I'd just learned.

## 10. DRC and where things stand now

Back in the PCB editor, Design → Check DRC at the top, and there's also a DRC button on the toolbar. DRC (Design Rule Check) checks connectivity, trace width, clearance and so on against the rules currently set; what exactly it checks depends on how the rules are configured.

![Figure 23](images/23_image(20261214-172816).webp)

**Figure 23｜DRC result:** “DRC check complete, no problems found”, 126 checks, all (0). The interface also shows a 2-layer board, 35.687 × 25.908 mm, and a reference quote of 20 yuan for 5 pieces. That's the reference price the software gave at the time, not a purchase record, and there's no guarantee it includes components, assembly or shipping.

**Passing DRC doesn't mean the circuit is correct, and it doesn't mean it can go straight into production.** Right now there's been no power-up, no simulation, no Gerber review and no purchasing check; the H1 schematic warning is still hanging there, and the final save was never confirmed in a screenshot either.

| Item | Current record |
|---|---|
| Physical components | 6 |
| Rectangular board outline | 35.687 × 25.908 mm, corner radius 0mm |
| Copper layers | 2-layer board, visible traces all on the red top layer |
| Preview board thickness | 1.6mm |
| Preview appearance | Blue board surface, gold pads |
| PCB DRC | 126 checks, 0 problems |
| Schematic check | An H1 device-standardisation warning appeared; the result of re-checking hasn't been confirmed |
| 3D | Preview successful |
| Fabrication / assembly | Not ordered, not manufactured |
| Power-up / delay | Not simulated, not measured |

## 11. Looking back: what I got wrong and what didn't occur to me

- At first I thought the hard part would be the circuit theory; in fact everything that tripped me up was software settings: project format, the parts entry, units, layers.
- I clicked the wrong entry when looking for parts and rummaged around in the “Components” list for ages.
- I put the capacitor in series with the LED branch at first, just assuming it would work; a series capacitor doesn't conduct at all in steady state, and 100nF is far too small to see any effect.
- I memorised only the shortcuts and not the menus, so two days later I forget the shortcut and can't find the function. Later I changed to learning the menu, the icon and the shortcut together.
- While routing I thought going round the pads was my own planning; it was actually the software's automatic avoidance. I have to own that.
- R2's power rating doesn't match the guidance I saw earlier, C2's full part number isn't checked, and H1's warning isn't dealt with. Those three are the first things to do next time.
- What that short blue line on the schematic actually is — I've only confirmed that it “isn't a wire”, not what its official name is.

What I can do on my own now: create a project, filter parts, place components, draw wires, connect net labels, convert to PCB, route, draw a board outline, look at 3D, run DRC.
What I'm not confident about yet: designing a complex circuit independently, choosing real parameter values, complex layouts, layer changes and vias, copper pours, BOM, Gerber, simulation, and actually soldering and powering it up.

## 12. How to carry on next time

1. First open `261214学习1`, confirm the project path and the save state, and back up the current version without overwriting it.
2. Check the part number, rated parameters, footprint and pin mapping of each physical component one by one, and deal with the H1 warning.
3. Against the net panel on the left, check the five net groups above against the PCB pads, and re-run the schematic check and PCB DRC.
4. After backing up, do one round of layout optimisation: shorten the copper, add +/− silkscreen to the connector, and get a feel for why component placement affects routing.
5. If I want to really verify it, simulation comes first, or try it under the teacher's supervision with a low-voltage current-limited supply and watch how the LED behaves while holding and releasing the button; while I'm at it, check the power rating, capacitor polarity, button type and how the supply is connected. Follow the lab rules for the soldering iron.
6. Before ordering a prototype I need to learn to export Gerber, BOM and pick-and-place coordinates, and check the factory's requirements and the manufacturing preview before ordering.

This board has no physical existence, so I can't write it up as “the circuit has been running successfully”. For me, walking the whole digital design path from schematic to PCB once, end to end, is the biggest thing I got out of this.

## File downloads

| File | Contents |
|---|---|
| [Project file](source/261214学习1/261214学习1.eprj3) | eprj3 folder-based format, referencing the sub-files below |
| [Schematic sheet](source/261214学习1/sch/Schematic1/P1.esch2) | Symbols and nets |
| [PCB file](source/261214学习1/pcb/PCB1.epcb2) | Footprints, copper and board outline |
| [Panel file](source/261214学习1/panel/Panel1.epan2) | Not used this time |
| [Project format notes](source/261214学习1/eprj3-intro.md) | What eprj3 is and how it's organised |
| [23 original screenshots](images/) | Numbered in the order of operations, filenames kept as they are |
| [File inventory](source-inventory.csv) | Which image and which project file correspond to what |

The “Project path” field in Figure 02 contains my local account name; it's painted over with `***` before publishing, and no other pixels were changed.
