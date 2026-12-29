# 261229 How Things Are Made — Class Notes | PCB Soldering, Inspection and Testing

[中文](README.md) · [English](README.en.md)

[Course notes index](../README.md) · [Assignment 8](../../assignments/assignment-08/README.en.md)

2026.12.29 · Week 16 · Instructor: Saverio Silli

This session covered PCB soldering and testing, including soldering safety, through-hole and surface-mount soldering, PCB design checks, bill of materials preparation, and testing methods.

## Key points

![Week 16 class mind map](images/261229-mindmap.en.png)

### 1. Soldering Safety and Tools

A soldering iron tip can reach about 400°C. Hold the iron by its handle and never touch the metal tip. Return the iron to its stand when not in use and switch it off before leaving the work area. Keep the tip clean and shiny with a wet sponge or copper wool; a dry sponge can damage the tip, and a dirty tip obstructs heat transfer.

### 2. Solder and Hand Soldering

Solder is a soft alloy containing rosin flux, which helps it flow; long component leads may be trimmed as needed. For through-hole soldering, the iron heats the PCB pad and component lead together. Feed solder at the junction of the iron tip, pad and lead, not directly onto the iron. A good joint is shiny and volcano-shaped; excessive solder, a dull surface or a cold joint can weaken the connection.

### 3. Through-Hole and SMD Soldering

Before soldering through-hole parts, check the board side and use tape to hold components in place. Keep the tip clean, heat the pad and lead, then feed solder. For surface-mount parts, pre-tin one pad with a small amount of solder, place the component and reflow the joint to fix it, then solder the other pad, reflow the first pad and add a little solder. Check the polarity of LEDs and other polarized parts against the PCB silkscreen.

### 4. BOM and Parts Preparation

Before soldering, prepare a bill of materials (BOM) listing the Arduino, pin headers, resistors, LEDs and other parts with quantities. Count and collect the parts by group according to the list before starting work.

### 5. PCB Inspection

Check that all traces are connected and route any unconnected pins to confirm the connection. Arrange resistors and other parts neatly to make routing easier.

### 6. Testing and Troubleshooting

On first power-up, perform a smoke test and watch for smoke or an abnormal smell. If the power indicator LED lights, the supply circuit is usually free of an obvious short. An infrared camera can locate local overheating and help identify a short circuit. If Arduino code fails to upload, try selecting “ATmega328P (Old Bootloader)” in the IDE processor menu.
