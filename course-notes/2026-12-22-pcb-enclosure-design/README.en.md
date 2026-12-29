# 261222 How Things Are Made — Class Notes | PCB Enclosure Design and DFM/DFA

[中文](README.md) · [English](README.en.md)

[Course notes index](../README.md) · [Assignment 7](../../assignments/assignment-07/README.en.md)

2026.12.22 · Week 15

## 1、Enclosure Design Principles
1、Enclosure design should start from the internal PCB: determine the electronic components and interfaces first, then design the shell; do not design the exterior first and work backward.<br>
2、Internal structure order: PCB → fixing screws → wires → external components (screen, USB, sensors) → shell; reserve space for wiring and interfaces.<br>
3、Use 3D printing for the main body and laser cutting for auxiliary parts such as transparent windows, panels, and lids; 3D printing is anisotropic, so consider print orientation.

## 2、DFM and DFA
1、DFM (Design for Manufacturing): design must match the actual manufacturing process, including minimum wall thickness, overhang angle, and part clearance.<br>
2、DFA (Design for Assembly): design must consider assembly order and method so workers can assemble it easily.<br>
3、Example: the iPad is easy to assemble but hard to disassemble, a typical DFA trade-off.<br>
4、Priority: manufacturability, easy assembly, and structural reliability come before visual complexity; do not start with an AI-generated beautiful image and reverse-engineer the structure.

## 3、Assembly Methods
1、Screw and nut: screwing directly into thin 3D-printed parts can cause layer separation; use a nut and bolt to clamp the parts.<br>
2、Press fit: held by interference fit; strong but requires tolerance control.<br>
3、Snap fit: snaps together during assembly but is difficult to disassemble.<br>
4、Friction fit: held by friction; suitable for simple removable structures.

## 4、PCB Design Specifications
1、PCB function: at least one input and one output; no complex circuit or battery power is required.<br>
2、Trace width: VCC/GND power traces 0.45 mm, carrying relatively high current (about 2 A); I/O signal traces 0.25 mm or 0.35 mm.<br>
3、Mounting holes: radius 1.6 mm; through-hole components can connect directly to the top and bottom layers without extra top-layer traces; text labels can be added to the PCB.<br>
4、Export: board outline, component positions, and screw-hole positions can be exported as DXF; 3D models can be exported as STEP.<br>
5、LEDs on separate pins can be controlled independently; check schematic connections to avoid missing links; 90° traces and inconsistent trace widths are common signs of AI-generated PCB layouts and should be avoided.
