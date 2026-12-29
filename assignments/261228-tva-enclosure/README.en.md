# 261228 TVA Badge Enclosure Fabrication

[中文](README.md) | [English](README.en.md)

[Earlier PCB design record](../assignment-06/README.en.md)

### Ordering the PCB

I ordered the PCB after running the design-rule check. I chose a 1.6 mm green board with an OSP finish because that option let me try the fabrication service with a free sample. When the boards arrived, I used a bare board to check whether the four mounting holes lined up with the enclosure.

![PCB order options showing lead-free OSP and full electrical testing](images/261228/pcb-order-options.png)

PCB order options showing lead-free OSP and full electrical testing.

### From a heart-shaped button to a simpler badge case

My first sketches had Loki's horns and a heart-shaped button at the roots of the World Tree. I imagined holding the heart down to light the LEDs in sequence.

For the first build, I used two printed bars to hold the PCB at its four corners, leaving the tree silkscreen visible. A transparent acrylic panel protects the badge face. The panel follows the outline of the printed frame, which has a lanyard loop at the top.

The PCB already had four 3.2 mm mounting holes. I carried those positions through the frame, bars and front panel. When I switched from 2 to 3 mm acrylic, I shortened the rear frame and the bar feet by 1 mm at the same interface, taking 1 mm out of the assembled stack. Four M3×20 screws enter from the World Tree side and the nuts sit on the badge face.

![Early enclosure sketch with Loki horns](images/261228/enclosure-sketch.jpg)

Early enclosure sketch with Loki horns.

![Side-view study of the horns](images/261228/horn-side-sketch.jpg)

Side-view study of the horns.

![Sketch of the simplified frame with a lanyard loop](images/261228/lanyard-sketch.jpg)

Sketch of the simplified frame with a lanyard loop.

### Laser-cutting the acrylic faceplate

I used the layout workflow from the cardboard assignment for the rounded panel and its four holes. With clear acrylic, the distance measurement needed more attention.

On my first cut I removed the protective film and used automatic measurement. The edges came out scorched. Saverio explained that the reading had picked up a surface below the clear sheet. For the second attempt, I used an opaque sheet of paper as the target under his guidance. The manual reading at that point was 40.1 mm. I removed the paper before cutting. That distance was specific to this setup. I followed the lab's instructions for handling the protective film.

![Laser software layout for the rounded four-hole faceplate](images/261228/acrylic-cut-layout.png)

Laser software layout for the rounded four-hole faceplate.

![Positioning view of the laser work area](images/261228/laser-bed-view.png)

Positioning view of the laser work area.

![Positioning the clear stock on the laser bed](images/261228/laser-material-view.png)

Positioning the clear stock on the laser bed.

![Clear stock and a sheet of paper inside the laser cutter](images/261228/laser-paper-setup.jpg)

Clear stock and a sheet of paper inside the laser cutter.

![Stock and cut outlines inside the laser cutter](images/261228/laser-machine.jpg)

Stock and cut outlines inside the laser cutter.

### Printing and test fitting

I put the frame and both bars on the same H2D plate in Bambu Studio. The badge face of the frame rested on the bed. The broad faces of the bars went down with their round feet pointing up. The slice preview also showed the side notch that gives the Nano's USB plug clearance.

![The frame and both retaining bars arranged on one H2D plate](images/261228/h2d-arrangement.png)

The frame and both retaining bars arranged on one H2D plate.

![Slice preview showing the USB notch and all three parts](images/261228/h2d-slice.png)

Slice preview showing the USB notch and all three parts.

![Export menu for the sliced plate](images/261228/h2d-export.png)

Export menu for the sliced plate.

The printed frame, acrylic and bare PCB lined up at all four holes, and the screws went through. I liked how the actual green solder mask and yellow frame brought Loki's colours into the build.

![First physical fit of the bare PCB, yellow frame and bars](images/261228/assembled-back.jpg)

First physical fit of the bare PCB, yellow frame and bars.

### Bringing the horns back on the upper bar

After the first fit, I sketched the horns over a photo to see if I could bring back the helmet shape by replacing only the upper bar. I tried projecting the horns from the outer face of the bar and then reduced the curl at their tips. The mounting holes, feet and original lanyard loop stay in place. The horn update reached the modelling and slicing stage. The physical photo shows the bare-board fit before the horns were added. Soldering, power-on and lighting tests are reserved for a later entry.

![Hand-drawn horn placement over the assembly photo](images/261228/horn-markup.jpg)

Hand-drawn horn placement over the assembly photo.

![Checking the horn geometry in Bambu Studio](images/261228/horn-geometry.png)

Checking the horn geometry in Bambu Studio.

![Support preview for the horn model](images/261228/horn-supports.png)

Support preview for the horn model.

![Another angle on the supports under the horns](images/261228/horn-support-detail.png)

Another angle on the supports under the horns.
