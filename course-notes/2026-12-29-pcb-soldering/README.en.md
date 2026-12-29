# 261229 How Things Are Made — Class Notes | PCB Soldering and Testing

[中文](README.md) · [English](README.en.md)

[Course notes index](../README.md) · [Assignment 8](../../assignments/assignment-08/README.en.md)

2026.12.29 · Week 16

## 1、Soldering Safety and Tools
1、A soldering iron tip can reach about 400°C; hold the handle and do not touch the metal tip.<br>
2、Return the iron to its stand when not in use; switch it off before leaving the work area.<br>
3、Keep the tip clean and shiny with a wet sponge or copper wool.<br>
&emsp;&emsp;① A dirty tip obstructs heat transfer.<br>
&emsp;&emsp;② A dry sponge damages the tip.

## 2、Solder and Hand Soldering
1、Solder: a soft alloy containing rosin flux; long component leads may be trimmed.<br>
2、Hand soldering<br>
&emsp;&emsp;① Heating: heat the pad and lead together with the iron.<br>
&emsp;&emsp;② Feeding solder: feed solder at the junction of the iron tip, pad and lead, not directly onto the iron.<br>
&emsp;&emsp;③ Judging the joint: a good joint is shiny and volcano-shaped; excessive solder, a dull surface or a cold joint weakens the connection.

## 3、Through-Hole and SMD Soldering
1、Through-hole<br>
&emsp;&emsp;① Check the PCB side; use tape to hold components in place.<br>
&emsp;&emsp;② Heat the pad and lead, then feed solder.<br>
2、SMD<br>
&emsp;&emsp;① Pre-tin one pad with a small amount of solder, place the component and reflow to fix it.<br>
&emsp;&emsp;② Solder the other pad, then reflow the first pad and add a little solder.<br>
3、Polarized components (such as LEDs): check the PCB silkscreen before soldering.

## 4、BOM and Parts Preparation
1、Prepare a paper BOM first.<br>
2、List the Arduino, pin headers, resistors, LEDs and other parts with quantities.<br>
3、Count and collect parts by group according to the BOM before starting soldering.

## 5、Testing and Troubleshooting
1、First power-up: smoke test<br>
&emsp;&emsp;① Power indicator LED on → no obvious short in the supply circuit.<br>
&emsp;&emsp;② Watch for smoke or an abnormal smell.<br>
2、Infrared camera → locate local overheating → usually indicates a short circuit.<br>
3、Arduino upload failure → try ATmega328P (Old Bootloader) in the IDE processor menu.
