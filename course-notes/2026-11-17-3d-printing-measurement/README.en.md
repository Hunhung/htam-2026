# 261117 How Things Are Made — Class Notes | 3D Printing and Vernier Caliper Measurement

[中文](README.md) · [English](README.en.md)

[Course notes index](../README.md) · [Assignment 2](../../assignments/assignment-02/README.en.md)

2026.11.17 · Week 10

## 1、3D Scanning Feedback
1、Scanner condition affects results; calibration or infrared camera problems reduce accuracy.<br>
2、Phone photogrammetry: keep a continuous shooting path and maintain tracking; shiny objects are hard to scan and can be sprayed with matte coating, but may need cleaning or may be discarded; high-accuracy mode is not recommended for face scanning.<br>
3、Models can be repaired with MeshMixer, Blender, or other tools after scanning.

## 2、3D Printing Basics
1、3D printing is additive manufacturing: it builds objects by adding material layer by layer, unlike subtractive manufacturing that removes material from a solid block.<br>
2、Basic workflow: create a 3D model → slice to generate G-code → print.<br>
3、FDM printers heat and extrude material through a nozzle, depositing it layer by layer.

## 3、FDM Materials and Design Rules
1、Common FDM materials<br>
&emsp;&emsp;① ABS: heat-resistant, rigid plastic.<br>
&emsp;&emsp;② PLA: corn-based, biodegradable.<br>
&emsp;&emsp;③ PETG: transparent, tougher than PLA.<br>
&emsp;&emsp;④ TPU: rubber-like flexible material.<br>
2、Filaments absorb moisture; damp filament causes bubbles and poor print quality, so it must be kept dry.<br>
3、Design rules: print orientation affects layer strength (anisotropy); a 0.4 mm nozzle cannot print features smaller than 0.4 mm; moving parts need at least 0.4 mm clearance; overhangs beyond 75° need support; the first layer needs enough contact area, with a brim if necessary.

## 4、3D Printing Software and Slicing
1、Fusion 360: free for students; parametric design with a history timeline that allows editing earlier steps and updating the final model.<br>
2、Rhino: professional 3D modeling software for creating base models.<br>
3、Slicing software, such as Bambu Studio: import the model, set material, layer height, support and other parameters, generate G-code; check the preview and first layer after slicing.<br>
4、STL is suitable for printing; keep STEP or the original model when dimensions or structure still need editing.

## 5、Vernier Caliper Measurement
1、A vernier caliper has two scales; read the integer millimeters from the zero mark on the lower scale, then find the aligned line between the upper and lower scales for the decimal.<br>
2、Example: the lower zero mark is between 23 and 24 mm, and the aligned line corresponds to 0.6, giving 23.6 mm.<br>
3、0.1 mm precision matters for industrial design and 3D printing fits; for example, 0.6 mm clearance was too tight, 0.7 mm fit well, and 0.8 mm was too loose.<br>
4、A mechanical vernier caliper is suitable for high-precision measurement and can detect small dimensional errors.
