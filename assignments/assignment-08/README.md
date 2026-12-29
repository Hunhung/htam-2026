# 261229 制造万物 课程 焊接

[中文](README.md) · [English](README.en.md)

[双语网页版（在线）](https://hunhung.github.io/htam-2026/assignments/assignment-08/tva-261229-bilingual-review.html)

[PCB 设计](../assignment-06/README.md) · [外壳制作](../assignment-07/README.md)

## 1. 课堂焊接

今天课上做了焊接，把电子元件焊接到了板子上。这个内容我在高中学习过，所以还听有经验的，不过贴片的焊接并没有学习过，所以把这个很小的元件焊接上去的过程对我来说非常有趣。

Arduino Nano的引脚没有直接焊接在PCB板上面，而是选择了用排母，这样如果nano出现故障了可以更换。从背面焊接引脚的时候，需要注意适当的量的焊锡。我设计的电子原件都放在了宇宙树的那一面，都是贴片的元件。贴片的元件焊接方式和金属脚不同，贴片的元件需要先在一个焊盘上上一点锡，再把这点锡熔开，然后一边用镊子调整一边先固定住一头，再去焊接另一头，最后调整两端，这一片元件就算焊好了。\
LED灯需要注意正负极，元件的底部有标识符号，但是我的PCB板上的标识不够明显，所以我还重新打开了嘉立创里面的图纸进行确认，不过这个也可以通过辨认GND来辨认哪边是负极。不过我认为，下一次如果还需要做极性的元件，我会在pcb板的制作的时候就注意加上一个更加鲜明的标志，这样可以减少后期安装的麻烦。

![焊接前的排母和贴片元件](images/261229/01-parts-before-soldering.jpg)

**图 01｜焊接前的排母和贴片元件。**

![PCB 和待焊元件](images/261229/02-pcb-and-loose-components.jpg)

**图 02｜PCB 和待焊元件。**

![课堂上用烙铁焊接 PCB](images/261229/03-soldering-in-class.jpg)

**图 03｜课堂上用烙铁焊接 PCB。**

![PCB 焊接过程中的板面](images/261229/04-pcb-soldering-progress.jpg)

**图 04｜PCB 焊接过程中的板面。**

## 2. 安装 Nano 与冒烟测试

焊接完成后就插上了Arduino nano，nano的金属脚已经有一点歪了，不过用镊子扳回来了。首先需要先进行冒烟测试。连接到电源之后（这里我连接了我的电脑，老师在上课的时候展示用了一个充电宝，但是充电宝并不是一个非常理想的电源），能看到我的nano板子上的电源指示灯亮了，还有一个板子上的led灯也亮了，这是正确的，这个灯在上传之前确实是会常亮，上传了代码之后就不会常亮了。冒烟测试正常通过了。

![插上 Arduino Nano 后的板面](images/261229/05-nano-fitted-on-pcb.jpg)

**图 05｜插上 Arduino Nano 后的板面。**

![Nano 和板面近照](images/261229/06-nano-and-pcb-detail.jpg)

**图 06｜Nano 和板面近照。**

![USB 通电后 Nano 指示灯亮](images/261229/07-nano-power-indicator.jpg)

**图 07｜USB 通电后 Nano 指示灯亮。**

![USB 连接电脑时的 PCB](images/261229/08-usb-connected-pcb.jpg)

**图 08｜USB 连接电脑时的 PCB。**

![Arduino IDE 与 PCB 同框](images/261229/09-arduino-ide-and-pcb.jpg)

**图 09｜Arduino IDE 与 PCB 同框。**

## 3. 编译、烧录与排错

Arduino里面需要选择Arduino Nano，port也要选择对应的接口，这些操作和以前使用Arduino Uno都是一样的。完成代码之后，Verify检查没有问题，但是Upload的时候出错了，所以Processor从ATmega328P修改成了ATmega328P (Old Bootloader)，这样就成功上传了。

![Arduino IDE 中的初版代码](images/261229/10-initial-sketch.png)

**图 10｜Arduino IDE 中的初版代码。**

![Arduino Nano 开发板选择菜单](images/261229/11-board-selection.png)

**图 11｜Arduino Nano 开发板选择菜单。**

![初版固件通过 Verify，输出存储空间统计](images/261229/12-verified-compile.png)

**图 12｜初版固件通过 Verify，输出存储空间统计。**

![COM3 初次上传未同步](images/261229/13-upload-not-in-sync.png)

**图 13｜COM3 初次上传未同步。**

![处理器菜单显示 Old Bootloader 选项](images/261229/14-old-bootloader-option.png)

**图 14｜处理器菜单显示 Old Bootloader 选项。**

![更换处理器设置后重试的 IDE 界面](images/261229/15-ide-after-upload-retry.png)

**图 15｜更换处理器设置后重试的 IDE 界面。**

## 4. 灯效调试

灯从树干最低端开始亮，其次是树干的中部，最后是树冠；在熄灭的时候也会按照顺序熄灭，和我最初的概念是吻合的，关于宇宙之树的。一开始设计的间隔0.4s，但是节奏太快了，很难表现出来树的生长的感觉，所以最后把灯光的发光的间调整到了0.8s。

[视频 01｜早期灯效测试（倒序熄灯改动前）](videos/261229/early-led-test-h264.mp4)

[最终版 Arduino 固件](firmware/world_tree/world_tree.ino)

## 5. Loki 证件照

所有零件都完成之后，我在证件的那一面，计划贴上一张Loki的证件照，以达到更加还原的效果。由于背面有nano的排母的金属脚的焊点，所以需要一定高度来跨过这个焊点。我打印了27*34mm的贴纸，用有一定厚度（1-2mm）的透明亚克力胶占在了证件照的位置，也和焊点没有冲突，效果很不错。

## 6. 外壳组装与挂绳

最终安装就是按照计划把四个M3*20的螺丝安装在四角就好了。为了模仿工牌的样子，我还加了一个挂绳，成品我很喜欢！

![最终组装前，PCB 在黄色外壳中的试装](images/261229/16-enclosure-dry-fit.jpg)

**图 16｜最终组装前，PCB 在黄色外壳中的试装。**
