# 261215 How Things Are Made — Class Notes | Introduction to PCB Design

[中文](README.md) · [English](README.en.md)

[Course notes index](../README.md) · [Assignment 6](../../assignments/assignment-06/README.en.md)

2026.12.15 · Week 14

## 1、Schematic Design Basics
1、Project: an Arduino Nano breakout board that brings out the Nano's limited power and signal pins.<br>
2、The schematic is the core of the design; place the Arduino Nano and other components first, define the connections, then convert to PCB.<br>
3、Nets with the same name connect automatically; net labels can replace long wires.

## 2、Onboard Input and Output Circuits
1、Onboard output: a 1206 LED and a 499Ω 1206 current-limiting resistor connected to PWM pin D11; LED polarity must match the current direction, or it will not light.<br>
2、Onboard input: a 6×6 mm through-hole tactile button on D2 with a 10kΩ 1206 pull-down resistor to prevent a floating pin; released = LOW, pressed = HIGH.<br>
3、The resistor position does not affect the current in the series loop; the LED and resistor are connected in series to GND.

## 3、External Connectors and Net Naming
1、External connector: a 1×3 pin header with 2.54 mm (100 mil) pitch, in the standard GND-VCC-signal order.<br>
2、Net naming: connect pins by using the same net name instead of drawing long wires; nets with the same name connect automatically.<br>
3、Several components can share one Arduino pin; the function is determined by the uploaded code.

## 4、PCB Layout and Routing
1、Layout: place functionally related components close together to reduce crossing traces; use both top and bottom layers and switch layers through vias.<br>
2、Routing: use 45° corners instead of 90°; keep traces short and avoid unnecessary detours.<br>
3、DRC (Design Rule Check): run DRC after routing to check for unconnected pads and rule violations; fix them before continuing.

## 5、Board Outline, Silkscreen and Manufacturing Files
1、Board outline: draw a custom board outline; mounting holes have a 1.6 mm radius (3.2 mm diameter) to fit M3 screws.<br>
2、Silkscreen: add text and labels on the top silkscreen; import black-and-white images for decorative silkscreen.<br>
3、Manufacturing files: export Gerber files, pick-and-place files, and a BOM (bill of materials) for production.
