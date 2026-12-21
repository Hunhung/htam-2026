# 261221 · TVA Badge PCB Learning Record

[中文](README.md) | [English](README.en.md)

[Bilingual page (online)](https://hunhung.github.io/htam-2026/assignments/tva-pcb/tva-261221-bilingual-review.html) · [Asset map](source-inventory.csv)

> **Archive location:** The text and materials do not give a formal assignment number. The repository already has records 1, 2, 3–4 and 5, so this record is kept temporarily at `assignments/tva-pcb` instead of being called the “sixth assignment”.
>
> **Current status:** The schematic and PCB design checks have been taken through the final optimized project. The schematic recheck has one warning left; PCB DRC in the optimized version shows 126 checks and no problems found. No records were found for fabrication, soldering, power-on, lighting behaviour, current measurements, a finished enclosure or an instructor's review conclusion. The light sequence described below is still an idea for an interaction, not a measured result.

## Part 1 | Morning of 261215: following the teacher to make an Arduino Nano breakout board

On the morning of last Tuesday, I followed the teacher's guidance and used EasyEDA Professional to make an Arduino Nano breakout board. I followed the teacher from creating a project and placing the Nano, added an LED output, a button input and 1×3 headers in the schematic, then moved to the PCB for placement, routing, the board outline and four corner mounting holes, and ran DRC. In class I learned to tell physical pin numbers from logical pin names, and I was introduced to net labels, footprints, two-layer routing and vias. This part looks back only at that class; the TVA badge design starts below.

![Classroom schematic from the morning of 261215](images/261215-class-schematic.png)

**Class figure 1 | Classroom schematic: an Arduino Nano breakout board with an LED and current-limiting resistor, a button connected to D2 with a pull-down resistor, and two 1×3 headers on the right for power and signals.**

![3D preview of the classroom PCB from the morning of 261215](images/261215-class-3d.png)

**Class figure 2 | 3D preview of the classroom PCB: the blue board holds the Nano, button, LED, resistors and headers, and mounting holes are visible at the four corners.**

## Part 2 | 261221: TVA Badge PCB Design Record

### From Loki's badge to the idea of holding down a button

Loki is a character I like very much. From Loki's badge in *Avengers 5*, I thought of recreating it with PCB fabrication while adding my own idea: bringing in the concept of the “Cosmic Tree”. In the original story, Loki becomes one with the Cosmic Tree and maintains the stable operation of the multiverse, which is the tree's life force. I then thought of simplifying this action into a small interaction on the tree behind his badge. Thus, the time for which the button is held down determines the Cosmic Tree's life force, which is the time the LED lights stay on. In the end I arrived at this idea for an interaction: hold down the button, and the lights gradually come on starting from the trunk, extend up to the higher part of the trunk, and finally reach the crown.

![TVA badge reference thumbnails](images/01-tva-badge-reference.jpg)

**Figure 01 | TVA badge reference thumbnails: on the left, the white traces on the back of the dark board look like a world tree; on the right, the black-and-gold front carries a title, badge number, logo and photo area.**

Reference credit: the physical PCB photo is from Xiaohongshu user 「饿伶」, and the front/back design drawings are from 「美咲文绘」. The source is kept here and copyright remains with the original authors; the reference images are not covered by this repository's CC BY-NC 4.0 license.

### Starting from the simplest circuit: V1 → V2 → V3

Again I started from the part I understood most easily: I first drew the simplest circuit, then gradually arrived at the final circuit form based on how the Arduino works, using the Nano to control how the length of time the button is held affects the order in which the lights turn on. Here I tried connecting the three green LEDs in parallel and putting one resistor in series with their combined circuit. But I thought there might still be practical variations and interaction between them, so in the end I chose to put a current-limiting resistor in series next to each LED.

![Hand-drawn basic circuits and world-tree light positions](images/05-circuit-and-light-layout.png)

**Figure 05 | Basic circuits and world-tree light positions: the upper sketches show a simple series circuit and a parallel-LED branch; below, two yellow light positions, three green light positions and the button at the roots are drawn inside the badge outline.**

Editorial check | How the three hand-drawn versions changed: V1 gives each of the five LEDs its own output. V2 puts the three green LEDs on D9 with one shared resistor. V3 keeps D9 driving the three green LEDs together, but gives each LED its own series 499 Ω resistor on the cathode side; D3 and D5 still drive the two yellow LEDs separately. The final project uses the V3 connection. This records a design choice; the text says the concern was “practical variations and interaction”, but there are no measured current-sharing data.

![Hand-drawn V1 and V2](images/06-handdrawn-v1-v2.jpg)

**Figure 06 | Hand-drawn V1 and V2: V1 gives each of the five LEDs its own output; V2 puts the three green LEDs together on D9 with one shared resistor, while D3 and D5 each drive a yellow LED.**

![Hand-drawn V3](images/08-handdrawn-v3.jpg)

**Figure 08 | Hand-drawn V3: D9 still drives all three green LEDs together, but each green LED now has its own series current-limiting resistor; the three headers are drawn on the right.**

### The red lines, signals, and the question about two GNDs

Following what I had learned from the teacher in the previous class, I made an approximate circuit. One big difference from high-school circuits is that it adds signals controlled by the Arduino, rather than being only an analysis of current, voltage, series and parallel connections. I had thought that controlling the lighting order of five LEDs might require a sensor resistor, or a capacitor. Later I realised that this is where the Arduino Nano comes in, and eventually I also understood the internal mechanism of the Nano. In the drawings I made, the red lines are not current conduction; they are better understood as a kind of signal propagation.

![Red-line current guess](images/12-red-line-guess.jpg)

**Figure 12 | Red-line current guess: red marks connect VCC, the button and D2, and also join D3, D5 and D9; this was a question sketch at the time, not the final routing.**

Editorial check | Signals and current: the red lines in figure 12 are notes from that moment of guessing, not copper connections in the final PCB. In the final connection, D2 reads the button, while D3, D5 and D9 are three separate outputs and must not be joined together. The button sends a logic-level signal to D2, but the LED branches still carry current: D3 → LED1 → R1 → GND, D5 → LED2 → R2 → GND, and D9 → the anode and then cathode of each green LED → R3, R4 or R5 → GND. Pins 4 and 29 of the Nano are both labelled GND; nets with the same name are the same electrical ground.

### Components, the 1206 package and the first DRC

For component selection I mostly chose what the teacher used in class. I noticed that the 1206 package is very important. For the current-limiting resistors I also referred to the teacher's example. For the specific current calculations I used AI to calculate and judge whether each electronic component was being used within its safe operating range.

Editorial check | Final parts: LED1 and LED2 are two yellow XL-3216UYC LEDs, and LED3–LED5 are three green XL-3216UGC LEDs. R1–R5 are five 499 Ω current-limiting resistors, and R0 is one 10 kΩ pull-down resistor. The text mentions using AI for current calculations, but the supplied materials contain no calculation sheet or result. This page does not add specific current values or present them as measurements.

The first DRC produced 15 warnings, all about nets not on the schematic grid or unused pins. This did not mean there was an error in the principle, so I adjusted the position on the grid and it was fine. Unused pins can be marked with an × symbol, but I left those out; I thought I would just keep an eye on them each time.

![First schematic DRC](images/14-schematic-drc-first.png)

**Figure 14 | First schematic DRC: 0 fatal errors, 0 errors and 15 warnings; the list contains net graphics not on the grid and one floating-pin notice.**

![Schematic DRC recheck after adjusting the grid](images/15-schematic-drc-recheck.png)

**Figure 15 | Schematic recheck after adjusting the grid: 0 fatal errors, 0 errors and 1 warning; the remaining one is the floating-pin summary for unused U1 pins and SW2.1.**

Editorial check | DRC numbers: of the first 15 warnings, 14 were “net graphic not on the schematic grid” and one was “component pin left floating”. After the adjustment, one floating-pin summary warning remained, so the count went from **15 → 1**, not to zero. That last warning corresponds to the no-connect markers the text says were omitted. DRC is a software rule check; it does not prove the circuit principle is correct, and it is not a physical test.

### From airwires to a world tree: PCB placement

The PCB part basically followed the style of Loki's badge. I first vectorised the world-tree pattern and imported it onto the top layer, placed the LEDs, button and other components according to the original sketch, put the Nano and headers at the roots, and also prepared mounting holes for the enclosure.

![Imported components and airwires](images/16-imported-parts-and-airwires.png)

**Figure 16 | Imported components and airwires: right after the schematic was transferred to PCB, the Nano, five LEDs, resistors, button and three headers were still scattered; blue airwires show the connections not yet routed.**

![World tree with the five LEDs trial-placed](images/18-tree-and-five-leds-trial.png)

**Figure 18 | World tree with the five LEDs trial-placed: the rounded outline now contains the tree pattern; three green LEDs sit on the left branch, crown top and right branch, two yellow LEDs run along the trunk, and the button is lower on the trunk.**

![Four corner mounting holes and Nano adjustment](images/20-corner-holes-and-nano.png)

**Figure 20 | Four corner mounting holes and Nano adjustment: a round hole has been added at each corner of the outline; the Nano lies horizontally below the roots, with the three headers above it, leaving positions for fixing the future enclosure.**

### Silkscreen, copper and layered routing

For the pattern I chose silkscreen printing: the Cosmic Tree on the top layer and the badge content on the bottom layer.

When routing, I deliberately made the traces between the lights and the button follow the structure of the branches, integrating the circuit into the pattern. For other traces less related to the pattern, I put vias in the middle to go to the bottom layer, so as not to affect the pattern and to make the top-layer circuit easier to distribute.

![Layered routing explanation for the world tree](images/21-layered-routing.svg)

**Figure 21 | Layered routing explanation for the world tree: the left view shows bottom-layer copper for D3, D5 and D9 running up the trunk; the right view shows D9 changing to the top layer through a via at the centre of the crown and then branching to the three green LEDs. Only key traces are emphasised; this is not a complete routing diagram.**

![Double-sided design illustration for the optimized Loki badge](images/design-front-back.png)

**Design illustration | Double-sided illustration of the optimized Loki badge: left is the world-tree side with components; right is the front with title, badge number, logo and photo area. This is a design illustration, not a photograph of a physical board or a fabrication result.**

Editorial check | Silkscreen and copper: in PCB terms, “silkscreen” is the marking layer printed on the board, not copper. The grey tree shape in figure 21 is a silkscreen reference; the coloured lines are the copper traces that have been emphasised. This figure explains only selected routing and is not a complete routing diagram. The final project is `Loki_工牌优化`; the double-sided illustration only explains the intended appearance and placement, and is not a finished, fabricated badge.

### Division of work, tool assistance and version changes

The interaction idea, the V1–V3 hand drawings, the component and placement choices, and the resistor adjustments and moves I made myself were my work. WorkBuddy assisted with visual assets and tables, including the BOM, the pin assignment table and the process image index. Codex assisted with the specific routing, optimisation and checks. The final `Loki_工牌优化` therefore must not be described as entirely hand-routed by me.

Comparing project versions shows that after the first version the positions and orientation of R1 and R2 changed, and the orientation of R3–R5 also changed. The available materials do not say who performed each individual move, so this page records only the verifiable changes and does not assign any particular move to a particular person.

### Engineering reference tables

WorkBuddy compiled the two tables below from the final project. For this publication they were checked against the embedded device library, designators and pad nets in `Loki_工牌优化`. The tables describe connections only; they do not turn a design intention into a physical test result. On a phone, swipe the tables sideways to see all columns.

| Ref | Part / value | Package | Qty | LCSC part no. |
| --- | --- | --- | ---: | --- |
| U1 | Arduino Nano A000005 | COMM-TH_A000005, 30-pin through-hole module | 1 | C19189484 |
| R0 | 1206W4F1002T5E, 10 kΩ ±1%, 250 mW | 1206 | 1 | C17902 |
| R1–R5 | FRC1206F4990TS, 499 Ω ±1%, 250 mW | 1206 | 5 | C2933713 |
| LED1–LED2 | XL-3216UYC, yellow, Vf 2.4 V | 1206 | 2 | C965824 |
| LED3–LED5 | XL-3216UGC, emerald green, Vf 3.4 V | 1206 | 3 | C965825 |
| H1–H3 | LAIL-PZ2.54-3P-L, 1×3P, 2.54 mm | through-hole header | 3 | C54950604 |
| SW2 | SH-6X6X5H-TP, 6×6×5 mm tactile switch | library package name includes 4.5H | 1 | C42416254 |

Total: 16 components of 7 types. In the library symbols, pin 2 of LED1 and LED2 is the anode, while pin 1 of LED3–LED5 is the anode. The two LED types are therefore drawn in opposite orientations, but in the final circuit each D pin goes to an anode and each cathode goes through its own 499 Ω resistor to GND.

| Function | Nano pin | Final connection |
| --- | --- | --- |
| Button input | D2 (pin 5) | SW2.4; SW2.3 to VCC; SW2.2 through R0 (10 kΩ) to GND; SW2.1 unconnected |
| Yellow LED 1 | D3 (pin 6) | LED1 anode → LED1 cathode → R1 (499 Ω) → GND |
| Yellow LED 2 | D5 (pin 8) | LED2 anode → LED2 cathode → R2 (499 Ω) → GND |
| Three green LEDs together | D9 (pin 12) | LED3, LED4 and LED5 anodes share D9; their cathodes go through R3, R4 and R5 (499 Ω each) to GND |
| Header H1 | D7 (pin 10) | H1.3 is the signal; H1.1 is GND and H1.2 is VCC |
| Header H2 | D10 (pin 13) | H2.3 is the signal; H2.1 is GND and H2.2 is VCC |
| Header H3 | A0 (pin 19) | H3.3 is the signal; H3.1 is GND and H3.2 is VCC |
| Power | 5V (pin 27) | VCC: pin 2 of H1, H2 and H3, and SW2.3 |
| Ground | GND (pins 4 and 29) | One end of each R0–R5 and pin 1 of H1–H3; pins 4 and 29 share the GND net |

The other 20 Nano pins are unconnected in the project. SW2.1 is also unconnected; the text explains that the no-connect markers were omitted. The switch's internal normally-connected and pressed connections still need to be confirmed against the physical datasheet or with a multimeter. The SW2 part number states a height of 5 mm, while the library package and 3D model names include `4.5H`; whether the package shape matches the physical part also remains to be checked. The LCSC numbers above come from the embedded library and were not checked online for stock, price or lifecycle status.

This page publishes only the edited text and the selected, processed process images. It does not provide engineering source files for download. The final project remains the local `Loki_工牌优化`; publishing its source files would require separate confirmation and a check for personal metadata.
