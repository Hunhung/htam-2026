# 261229 How Things Are Made: Soldering Workshop

[中文](README.md) · [English](README.en.md)

[Bilingual page (online)](https://hunhung.github.io/htam-2026/assignments/assignment-08/tva-261229-bilingual-review.html)

[PCB design](../assignment-06/README.en.md) · [Enclosure fabrication](../assignment-07/README.en.md)

English translation of the [Chinese original](README.md).

## 1. In-class soldering

Today in class I soldered the electronic components onto the board. I learned soldering in high school, so I already had some experience. I had never soldered surface-mount parts before, though, and I found it really interesting to solder something so small onto the board.

I used female headers for the Arduino Nano instead of soldering its pins directly to the PCB. That way I can replace the Nano if it fails. When soldering the pins from the back, it is important to use the right amount of solder. I placed the electronic components I designed on the World Tree side, and they are surface-mount parts. Soldering them is different from soldering metal leads through the board. You first put a little solder on one pad and reheat it. Then you position the part with tweezers and tack down one end, solder the other end, and adjust both ends to finish.\
LEDs have a positive and a negative side, and there is a polarity mark on the underside of the component. The marks on my PCB were hard to see, so I reopened the drawings in EasyEDA to double-check. You can also trace GND to identify the negative side. Next time I use polarized components, I want to add clearer marks when I design the PCB. That would make assembly easier.

![Female header and surface-mount parts before soldering](images/261229/01-parts-before-soldering.jpg)

**Figure 01 | Female header and surface-mount parts before soldering.**

![PCB and loose components](images/261229/02-pcb-and-loose-components.jpg)

**Figure 02 | PCB and loose components.**

![Soldering the PCB in class](images/261229/03-soldering-in-class.jpg)

**Figure 03 | Soldering the PCB in class.**

![PCB during soldering](images/261229/04-pcb-soldering-progress.jpg)

**Figure 04 | PCB during soldering.**

## 2. Installing the Nano and smoke testing

Once the soldering was finished, I plugged in the Arduino Nano. Its pins were already a little bent, but I straightened them with tweezers. The next step was a smoke test. I used my computer as the power source. The teacher demonstrated with a power bank in class, though a power bank is not an ideal power source. I could see the power indicator and another LED on the Nano light up. That was expected: the second LED stays on before the upload and no longer stays on afterwards. The smoke test passed.

![Arduino Nano fitted to the PCB](images/261229/05-nano-fitted-on-pcb.jpg)

**Figure 05 | Arduino Nano fitted to the PCB.**

![Close-up of the Nano and PCB](images/261229/06-nano-and-pcb-detail.jpg)

**Figure 06 | Close-up of the Nano and PCB.**

![Nano power indicator illuminated over USB](images/261229/07-nano-power-indicator.jpg)

**Figure 07 | Nano power indicator illuminated over USB.**

![PCB connected over USB](images/261229/08-usb-connected-pcb.jpg)

**Figure 08 | PCB connected over USB.**

![Arduino IDE and the PCB on the workbench](images/261229/09-arduino-ide-and-pcb.jpg)

**Figure 09 | Arduino IDE and the PCB on the workbench.**

## 3. Compiling, uploading and troubleshooting

In Arduino IDE I had to select Arduino Nano and choose the corresponding port, just as I had previously done with the Arduino Uno. Once the code was ready, Verify ran without errors, but Upload failed. I changed Processor from ATmega328P to ATmega328P (Old Bootloader), and the code uploaded successfully.

![Initial sketch in Arduino IDE](images/261229/10-initial-sketch.png)

**Figure 10 | Initial sketch in Arduino IDE.**

![Arduino Nano board selection menu](images/261229/11-board-selection.png)

**Figure 11 | Arduino Nano board selection menu.**

![Initial sketch passed Verify](images/261229/12-verified-compile.png)

**Figure 12 | Initial sketch passed Verify.**

![Initial upload on COM3 did not sync](images/261229/13-upload-not-in-sync.png)

**Figure 13 | Initial upload on COM3 did not sync.**

![Processor menu with the Old Bootloader option](images/261229/14-old-bootloader-option.png)

**Figure 14 | Processor menu with the Old Bootloader option.**

![Arduino IDE after retrying the upload](images/261229/15-ide-after-upload-retry.png)

**Figure 15 | Arduino IDE after retrying the upload.**

## 4. Lighting tests

The lights start at the foot of the trunk, then move to the middle of the trunk and finally to the canopy. They go out in sequence too, which fits my original concept for the World Tree. I started with a 0.4-second interval, but it felt too fast to convey the tree growing, so I increased the interval to 0.8 seconds.

[Video 01 | Early lighting test before reverse shutoff was added](videos/261229/early-led-test-h264.mp4)

[Final Arduino sketch](firmware/world_tree/world_tree.ino)

## 5. Loki ID photo

Once all the parts were ready, I wanted to put an ID photo of Loki on the badge side so it would look more like the original. The solder joints for the Nano’s female headers stick out on the back, so the photo needed to sit high enough to clear them. I printed a 27 × 34 mm sticker and used transparent acrylic adhesive about 1–2 mm thick to attach it in the photo area. It cleared the solder joints and looked good.

## 6. Enclosure assembly and lanyard

For the final assembly, I followed the plan and fitted one M3 × 20 screw in each corner. I also added a lanyard to make it look like a real badge. I really like how it turned out!

![Dry fit of the PCB in the yellow enclosure before final assembly](images/261229/16-enclosure-dry-fit.jpg)

**Figure 16 | Dry fit of the PCB in the yellow enclosure before final assembly.**
