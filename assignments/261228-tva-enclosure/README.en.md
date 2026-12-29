# Assignment 7 | TVA Badge Enclosure Fabrication

[中文](README.md) | [English](README.en.md)

[Bilingual page (online)](https://hunhung.github.io/htam-2026/assignments/261228-tva-enclosure/tva-261228-bilingual-review.html)

[Earlier PCB design record](../assignment-06/README.en.md)

## 1. Ordering the PCB

Last class I made the PCB and ran DRC. Once the checks looked fine, I ordered it. I chose OSP because it was eligible for free sampling, so I got to try ordering a PCB for free. The board was 1.6 mm thick.

![PCB order specifications showing two-layer FR-4, 1.6 mm thickness, five boards, green solder mask, white silkscreen, lead-free OSP and full electrical testing](images/261228/pcb-order-options.png)

**Figure 01 | PCB order specifications showing two-layer FR-4, 1.6 mm thickness, five boards, green solder mask, white silkscreen, lead-free OSP and full electrical testing.**

## 2. Enclosure concept and simplification

For the enclosure, I originally wanted to include some Loki elements and drew a sketch by hand. The basic idea was a protective case for a badge, with a heart-shaped button in the button position. It would represent the heart of the World Tree and Loki’s heart. Holding it down would gradually light the LEDs on the World Tree PCB in sequence.

I later simplified the enclosure while keeping the protective badge case idea. For the first attempt I took out the complicated button housing and the Loki helmet horns. I made a simple enclosure with two retaining bars at the screws to secure the PCB. This protects the board and its components while keeping the World Tree silkscreen visible. A transparent acrylic panel protects the badge face. The panel and the 3D-printed case have the same outline, giving the badge a neat appearance. I also added a lanyard loop to the case, so I could put a strap on it and wear it around my neck like a real badge.

The PCB already had mounting holes at the four corners of its rounded rectangle, so the case and the acrylic panel also needed mounting holes. With the 3 mm acrylic, the 1.6 mm PCB and space for the Arduino Nano in mind, I chose and bought 20 mm screws, M3×20. M3 means a nominal diameter of 3 mm, corresponding to the mounting holes I had made with a radius of 1.6 mm.

![Early enclosure sketch with Loki horns](images/261228/enclosure-sketch.jpg)

**Figure 02 | Early enclosure sketch with Loki horns.**

![Side-view study of the horns](images/261228/horn-side-sketch.jpg)

**Figure 03 | Side-view study of the horns.**

![Sketch of the simplified frame with a lanyard loop](images/261228/lanyard-sketch.jpg)

**Figure 04 | Sketch of the simplified frame with a lanyard loop.**

## 3. Laser-cutting the acrylic faceplate

Cutting acrylic followed much the same workflow as cutting corrugated cardboard last time. My outline was simple, just a regular rounded rectangle, so the mounting holes and corner radii had to be consistent. But when I used the xTool laser cutter, I ran into something new. I was told to peel off the acrylic protective film because it could be hazardous during cutting. I had previously cut acrylic with the film on, so I was unsure about this. Perhaps the machines were different, or perhaps my earlier practice had been incorrect.

For the first cut, I peeled off the film, ran the automatic distance measurement and started cutting. The cut edges came out scorched. Saverio explained that with the film removed, the sheet was so clear that the machine measured down to the bottom rather than to the acrylic surface. He explained that the resulting nozzle distance was too close and could scorch the material. He suggested putting an opaque sheet of paper on the acrylic for the measurement. I selected manual measurement, picked a point on the paper and got a reading of 40.1 mm. I removed the paper after measuring and then cut again, avoiding the distance error from the first attempt.

![Laser software layout for the rounded four-hole faceplate](images/261228/acrylic-cut-layout.png)

**Figure 05 | Laser software layout for the rounded four-hole faceplate.**

![Positioning view of the laser work area](images/261228/laser-bed-view.png)

**Figure 06 | Positioning view of the laser work area.**

![Positioning the clear stock on the laser bed](images/261228/laser-material-view.png)

**Figure 07 | Positioning the clear stock on the laser bed.**

![Clear stock and a sheet of paper inside the laser cutter](images/261228/laser-paper-setup.jpg)

**Figure 08 | Clear stock and a sheet of paper inside the laser cutter.**

![Stock and cut outlines inside the laser cutter](images/261228/laser-machine.jpg)

**Figure 09 | Stock and cut outlines inside the laser cutter.**

## 4. 3D printing and test fitting

3D printing was much the same as last time. I chose an orientation with forces and strength in mind. In this case, putting the face with the largest area on the bottom worked well.

The first test print and cut came out well. When I put the parts together with the PCB, all the mounting holes lined up and the screws fit. So I wanted to add a shape to the upper retaining bar to return to the idea of Loki’s helmet horns. I was pleased that the green solder mask and yellow enclosure worked well with Loki’s colours. The result was simple, but it was an interesting attempt for me.

![The frame and both retaining bars arranged on one H2D plate](images/261228/h2d-arrangement.png)

**Figure 10 | The frame and both retaining bars arranged on one H2D plate.**

![Slice preview showing the USB notch and all three parts](images/261228/h2d-slice.png)

**Figure 11 | Slice preview showing the USB notch and all three parts.**

![Export menu for the sliced plate](images/261228/h2d-export.png)

**Figure 12 | Export menu for the sliced plate.**

![First physical fit of the bare PCB, yellow frame and bars](images/261228/assembled-back.jpg)

**Figure 13 | First physical fit of the bare PCB, yellow frame and bars.**

## 5. Upper bar horn sketches and slicing

![Hand-drawn horn placement over the assembly photo](images/261228/horn-markup.jpg)

**Figure 14 | Hand-drawn horn placement over the assembly photo.**

![Checking the horn geometry in Bambu Studio](images/261228/horn-geometry.png)

**Figure 15 | Checking the horn geometry in Bambu Studio.**

![Support preview for the horn model](images/261228/horn-supports.png)

**Figure 16 | Support preview for the horn model.**

![Another angle on the supports under the horns](images/261228/horn-support-detail.png)

**Figure 17 | Another angle on the supports under the horns.**
