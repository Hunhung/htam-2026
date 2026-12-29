# 261208 How Things Are Made — Class Notes | Cardboard Project Review and Electronic Design Kick-off

[中文](README.md) · [English](README.en.md)

[Course notes index](../README.md) · [Assignment 5](../../assignments/assignment-05/README.en.md)

2026.12.08 · Week 13

## 1、Cardboard Project Review
1、Projects presented included window-sill storage racks, storage trays, rotating gourd pen holders, gear door signs, hexagonal shelves, mahjong storage boxes, Huluwa mascots, Christmas countdown calendars, and message boards.<br>
2、The review focused on fit clearance, cardboard grain direction, gear precision, structural strength, connections, and teamwork.<br>
3、Iteration examples: the storage tray went through three versions to fix slot fit and strength; the gear door sign was simplified from four gears to two; the hexagonal shelf became a foldable single-board structure; the mahjong box length was adjusted by 0.5 cm to fit the slots.<br>
4、Teamwork: instead of three people each proposing an idea and picking one, brainstorm and decide together.

## 2、Laser Cutting Recap
1、The fire was caused by uneven cardboard causing loss of focus, not by insufficient power; flatten the material and check focus first, and do not blindly increase power when the cut fails.<br>
2、Someone must stay at the machine while it is running; leaving for 2–3 minutes can turn a small problem into a large fire.<br>
3、Cardboard is directional; hands-on test cuts are more important than screen-only design; use the finished work and observe its durability.<br>
4、White glue does not need the cap fully removed; unscrew it slightly to dispense and prevent drying and waste.

## 3、Fundamentals of Electronic Design
1、Goal: design an Arduino/ESP-compatible shield, not the microcontroller itself; design students do not need an electrical engineering background.<br>
2、Electrical quantities: voltage V (volts), current A (amperes), resistance Ω (ohms); current splits at nodes, and branch currents do not exceed the input current; current is the same before and after a resistor.<br>
3、Components: resistors, capacitors, diodes, LEDs, transistors, crystals, and microcontrollers; through-hole parts are mechanically strong, while SMD parts are small.<br>
4、Standard through-hole pitch is 2.54 mm; common SMD packages include 0603 and 0805.<br>
5、The schematic is the authoritative design source; the PCB view is generated from the schematic; the board view allows moving parts but not adding or removing components; nets with the same name connect automatically.

## 4、EasyEDA, Schematic and PCB
1、EasyEDA is a browser-based electronic design tool; use the professional version; it includes a component marketplace.<br>
2、Workflow: new project → place components → schematic wiring/net naming → convert to PCB → layout and routing → 3D preview/DRC.<br>
3、Example circuit: power header → LED → current-limiting resistor → button → GND; convert the schematic to a PCB.<br>
4、Nets with the same name connect automatically in the schematic; the PCB shows footprints and the board outline, but components cannot be added or removed in the board view.
