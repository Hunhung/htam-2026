# 261124 How Things Are Made — Class Notes | Laser Cutting and Structural Design

[中文](README.md) · [English](README.en.md)

[Course notes index](../README.md) · [Assignments 3–4](../../assignments/assignment-03-04/README.en.md)

2026.11.24 · Week 11

## 1、3D Printing Assignment Review
1、Fusion 360's timeline allows editing earlier steps; the final model updates automatically, which suits parametric design.<br>
2、In Bambu Studio, select the left or right extruder manually; the right extruder holds TPU, and the left holds four PLA colors.<br>
3、Print orientation affects layer strength; complex models can be split into parts to reduce supports, improve strength, and reduce material waste.<br>
4、Sliding fits such as dovetail joints need at least 0.2 mm clearance; load-bearing parts such as hooks should be printed sideways so layer lines align with the load direction.

## 2、Laser Cutting Safety Rules
1、Someone must stay at the laser cutter while it is running; pause the machine before leaving.<br>
2、PVC is forbidden: cutting it releases corrosive, toxic chlorine gas, damages the machine, and harms health.<br>
3、Confirm the material type and thickness before cutting; a caliper can be used to measure thickness.<br>
4、The laser is hot; watch for fire risk and keep the material flat and secured.

## 3、Laser Cutting Parameters and Machine Operation
1、The laser cutter is a CO2 laser CNC machine; its X/Y/Z axes are similar to those of a 3D printer, and mirrors and lenses focus the laser.<br>
2、Cutting parameters: speed (laser movement speed) and power (laser heat). Start slowly, increase speed until the cut fails, then reduce power to the lowest value that still cuts through.<br>
3、Engraving: defocusing can produce dark marks without cutting through; deep engraving uses a focused laser with adjusted speed and power.<br>
4、Color rule: black = engraving, red = cutting; after importing an SVG, assign the process by color.<br>
5、XTool machine: built-in cameras measure thickness and focus automatically; select the material, adjust parameters, and use clamps to secure uneven cardboard.<br>
6、Kerf compensation: the laser burns away material; design joints about 0.2 mm smaller than the 4 mm board thickness for a tight fit.

## 4、Laser Cutting Structural Design
1、Laser cutting can turn 2D outlines into 3D structures; common connections include slot joints, mortise-and-tenon joints, tabs, and interlocking joints.<br>
2、Cardboard is directional: it bends easily along the corrugation direction and is stiffer across it; load-bearing structures should align with the load direction.<br>
3、Design must account for kerf, material thickness, and assembly clearance; complex structures can be split into parts.<br>
4、Gears and other transmission parts need high precision; cardboard gears wear easily, and important transmissions can combine 3D-printed parts.

## 5、Guest Sharing: Paper Practice
1、Using 3D scanning and Slicer for Fusion 360 to make laser-cut EVA foam sculptures and custom mannequins.<br>
2、Zero-waste fashion: modular felt and circular/square cutting to reduce offcuts.<br>
3、Material experiments: alum crystallization, soft robotics, inflatable clothing, and upcycling textile waste.<br>
4、Handmade paper: collecting garden plant waste to make paper; the open workshop explores sugarcane waste paper and edible paper.
