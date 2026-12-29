# Futura

🇬🇧 English | [🇩🇪 Deutsch](README.de.md)

**A retro-futuristic, low-profile mechanical keyboard with an exposed PCB.**

<p align="center">
  <img src="docs/images/hero.jpg" alt="Futura keyboard" width="900">
</p>

Futura is the keyboard I wanted and could not buy: wireless, low-profile, made for the Mac, with a German ISO layout, in white with orange accents. I designed the PCB, the frame and the stabilizers myself and printed my own keycaps, starting in May 2026.

<p align="center">
  <img src="docs/media/reveal.webp" alt="Product animation" width="800">
</p>

## Highlights

- **Exposed PCB:** no classic case. The board sits on a 3D-printed frame, and no traces are visible on the front.
- **Low-profile 75% layout** with 80 keys, ISO-DE legends and Mac symbols only.
- **Self-printed keycaps,** made with a 0.2 mm nozzle.
- **Own stabilizers** for low-profile, plate-mounted use.
- **Bluetooth** with a 1200 mAh battery and a power switch.
- **Own USB-C port and charging circuit** on the board.
- **Rotary encoder,** hot-swap switches, orange underglow with 26 LEDs.
- **Magnetic feet** that tilt the keyboard to 5°.

## Why I built it

My first mechanical keyboard was a cheap 60% high-profile "gaming" board with an ANSI layout. When I started studying I got a MacBook and came to love typing on a flat keyboard. Apple's Magic Keyboard was too expensive for me and offered none of the customisation that draws me to mechanical keyboards.

So I moved through low-profile mechanical boards:

- **NuPhy Air75 V2:** the typing feel I liked best, and I could add keycaps in my style. But it was ANSI, and even though I type blind with ten fingers, I kept searching for symbols.
- **Lofree Flow Lite (ISO-DE):** a familiar layout at last. But low-profile ISO-DE keycaps are very hard to find, mostly plain black or white. A screenshot key above Backspace caught me again and again, I never used Home, End or the page keys, and the double Mac and Windows legends were visual clutter.

Then I found two boards by Work Louder. The [KNOB](https://www.worklouder.cc/shop/keyboards/knob1) matched my taste exactly, silver with white keycaps and orange highlights, with a keycap shape I loved. It was ANSI, though, and beyond my budget, and its keycaps did not exist in ISO-DE with the right legends. The [XYZ Work Board](https://www.worklouder.cc/shop/keyboards/xyz-work-board-2) had a PCB screwed onto a printed stand, which looks wonderfully technical, but its compact ortholinear layout and black look were not for me.

That was the moment I decided to build my own and combine the best of them: the exposed look of the Work Board, keycaps inspired by the KNOB, every key my MacBook has, and a normal staggered layout.

## Challenges

- **Stabilizers:** I could not find plate-mounted low-profile stabilizers to buy, so I designed them and went through many iterations. Only the wires come from a regular stabilizer set.
- **A clean front:** to show no traces on the front, every part had to be placed and routed carefully.
- **Charging:** the position of the controller made its own USB port awkward to reach. I added an external USB-C port with its own charger IC. I searched for a long time and found no existing example of this.
- **Controller:** I chose the XIAO BLE after seeing it in a ZMK keyboard video. At the time I did not yet trust myself to design a board around a bare microcontroller.
- **Keycaps:** getting legends that read well and caps that feel good out of a 0.2 mm nozzle took a lot of testing.

## Specifications

| | |
|---|---|
| Layout | 75%, 80 keys, ISO-DE |
| Switches | [Lofree Hades low-profile POM](https://www.lofree.co/products/hades-low-profile-pom-switches), hot-swappable |
| Controller | Seeed Studio XIAO BLE (nRF52840) with two MCP23017 I/O expanders |
| Connectivity | Bluetooth |
| Firmware | [ZMK](https://zmk.dev/) |
| Battery | 1200 mAh LiPo, with power switch |
| Encoder | EC11, surface-mounted |
| Lighting | 3 status LEDs, 1 charging LED, 26 underglow LEDs (orange) |
| Typing angle | flat, or 5° with the magnetic feet |
| Height | 2.3 cm (without the encoder) |
| Width × depth | about 32.5 × 13.5 cm |
| Weight | 417 g |

### Layout

<p align="center">
  <img src="docs/images/layout.svg" alt="Layout with 80 keys in ISO-DE" width="900">
</p>

### Indicator LEDs

| LED | Meaning |
|---|---|
| left | blinks when the battery is low |
| middle | lights up when a device is connected, blinks when ready to pair |
| right | Caps Lock is on |

A fourth LED near the charging port shows that the battery is charging.

All LEDs are orange. You can solder in other colours.

## Design

<p align="center">
  <img src="docs/images/glow.jpg" alt="Underglow on a dark background" width="900">
</p>
<p align="center">
  <img src="docs/images/layers.jpg" alt="Exploded view: keycaps, switches, PCB and frame" width="900">
</p>

The plate is laser-cut from 1.5 mm acrylic. The frame, keycaps and stabilizers are printed in PLA. The orange cylinders are spacers that guide the screws into the threads and add a splash of colour to the frame.

<p align="center">
  <img src="docs/images/knob.jpg" alt="Rotary encoder" width="440">
  <img src="docs/images/keys.jpg" alt="Keycaps close-up" width="440">
</p>

## You will need

### Mechanical parts

| Qty | Part |
|---|---|
| 1 | plate, 1.5 mm acrylic, laser-cut |
| 1 | frame, 3D-printed |
| 4 | spacers, 3D-printed in orange |
| 1 set | tilt feet, 3D-printed |
| 80 | Lofree Hades switches |
| 80 | low-profile keycaps of your choice that fit the switches |
| 3 | stabilizers for Space, Enter and Backspace (6 printed housings and actuators, wires from a regular set) |
| 1 | knob, 3D-printed (choose one of four designs) |
| 4 | M3 × 12 mm bolts (PCB to frame) |
| 4 | M3 4 × 4 heat-set inserts (in the frame) |
| 6 | M2 × 4 mm bolts (stabilizers) |
| 6 | M2 3 × 3.5 heat-set inserts (in the stabilizers) |
| 8 | neodymium magnets, 6 × 2 mm |
| optional | stick-on rubber feet, 8 mm diameter, 3 mm high |

### Electronics

| Qty | Part | Designator |
|---|---|---|
| 1 | Futura PCB | |
| 1 | Seeed Studio XIAO nRF52840 | U1 |
| 2 | MCP23017 I/O expander (addresses 0x20 and 0x21) | U2, U3 |
| 1 | MCP73831-2 LiPo charger | U4 |
| 80 | diode, SOD-123 | D1–D80 |
| 80 | hot-swap socket for Lofree Hades / Choc V2 | S… |
| 30 | LED, 0805 (26 underglow, 3 status, 1 charging) | D81–D110 |
| 1 | TVS diode SMAJ5.0A | D111 |
| 1 | N-channel MOSFET AO3400A | Q1 |
| 1 | EC11 rotary encoder with switch, surface-mount | SW1 |
| 1 | slide switch MSK12C02 | SW2 |
| 1 | USB-C socket, power only (GCT USB4135) | J3 |
| 1 | JST PH 2-pin battery connector | J2 |
| 1 | 1200 mAh LiPo battery | |
| 1 | double-sided adhesive pad for the battery | |
| 2 + 2 | capacitors 0805: 100 nF and 4.7 µF | C1–C4 |
| 30 | resistor 0805, 330 Ω | R1–R29, R34 |
| 2 + 2 | resistors 0805: 4.7 kΩ and 5.1 kΩ | R32, R33, R37, R38 |
| 1 + 1 | resistors 0805: 100 Ω and 100 kΩ | R30, R31 |
| 1 | resistor 0805, 2 kΩ (see below) | R36 |

The full list with all designators is in [`hardware/pcb/fabrication/bom.csv`](hardware/pcb/fabrication/bom.csv).

## Files

| Path | Content |
|---|---|
| [`hardware/pcb/`](hardware/pcb/) | KiCad project, schematic as PDF |
| [`hardware/pcb/fabrication/`](hardware/pcb/fabrication/) | Gerber files, bill of materials, part positions |
| [`hardware/plate/plate.dxf`](hardware/plate/plate.dxf) | plate for laser cutting |
| [`hardware/stand/stand.stl`](hardware/stand/stand.stl) | frame that carries the PCB (2 parts) |
| [`hardware/stand/spacers.stl`](hardware/stand/spacers.stl) | the 4 orange spacers |
| [`hardware/stand/tilt-feet.stl`](hardware/stand/tilt-feet.stl) | 2 magnetic tilt feet |
| [`hardware/stabilizer/case.stl`](hardware/stabilizer/case.stl), [`actuator.stl`](hardware/stabilizer/actuator.stl) | stabilizer parts, print each file 3 times (2 parts per file) |
| [`hardware/knobs/`](hardware/knobs/) | four knob designs: `half`, `middle`, `inner_cross`, `outer_cross` |
| [`firmware/`](firmware/) | ZMK configuration, own module, prebuilt firmware |

The KiCad project uses footprints that are stored inside the project files, so it opens without extra libraries. The 3D models of some parts are not included, so they are missing in the 3D view.

## Build notes

- The prototype was soldered by hand.
- In `plate.dxf`, cut only the layer `Acrylic Plate` (about 324 × 133 mm). The layer `Dimensions` is for reference.
- Frame and other parts were printed with a 0.4 mm nozzle, fine parts with a 0.2 mm nozzle.
- The battery is fixed to the underside of the PCB with a double-sided adhesive pad.
- Heat-set inserts make the screw connections in the frame and the stabilizers stronger.

## Known issues of this board revision

Read this before you order or solder the PCB.

- **D111 (TVS diode):** the symbol does not show a direction. The stripe has to point **towards the USB-C socket J3**. The other way round, charging does not work.
- **R36 (charging current):** the bill of materials says 2 kΩ (about 500 mA). The prototype uses 3.9 kΩ (about 256 mA) to keep heat low.
- **Battery polarity:** check it before you connect the battery. Pin 1 of J2 is plus.
- **Never connect the XIAO's USB port and the charging port J3 at the same time** while the power switch is on. Two chargers would feed one cell.
- A very faint glow of the underglow can remain when it is switched off.
- The key matrix stopped responding once during testing. Switching off and on fixed it.

## Firmware and usage

J3 (USB-C on the board) only charges the battery. Flashing and wired typing use the USB port of the XIAO.

### Flash the prebuilt firmware

1. Connect the XIAO by USB and press its reset button twice. It appears as a drive.
2. Copy [`firmware/futura.uf2`](firmware/futura.uf2) onto the drive.
3. On the Mac, choose the input source **German**, otherwise umlauts and symbols will be wrong.

### Build it yourself

You need a [ZMK toolchain](https://zmk.dev/docs/development/local-toolchain/setup). The prototype firmware was built with ZMK commit `641514a9`. These commands have not been tried in this folder layout:

```bash
cd firmware/zmk-config
west init -l config
west update
west build -s zmk/app -b xiao_ble//zmk -- -DSHIELD=futura -DBOARD_ROOT="$PWD" -DZMK_CONFIG="$PWD/config" -DZMK_EXTRA_MODULES="$PWD/../zmk-module-futura-status"
```

### Keys and knob

| Input | Function |
|---|---|
| F-keys | brightness, Mission Control, Spotlight, media and volume (F5 and F6 have no function yet) |
| Fn + F-keys | F1–F12 |
| turn the knob / press it | volume / mute |
| Fn + turn / Fn + press | screen brightness / lock the Mac |
| Fn + 1, 2, 3 | choose Bluetooth profile; hold to pair it again |
| Fn + B | underglow on/off |
| Fn + Insert / Delete | bootloader / restart |
| Fn + right Shift (hold) + turn | underglow brightness |
| Fn + arrows | Page Up, Page Down, Home, End |

After 30 seconds without input the lights go off, after 3 minutes the keyboard sleeps. From sleep, only some keys (for example Esc, R, Space, right arrow) and pressing the knob wake it.

## In use

<p align="center">
  <img src="docs/media/typing.webp" alt="Typing on Futura" width="640">
</p>
<p align="center">
  <a href="docs/media/typing.mp4">Typing video with sound</a> · <a href="docs/media/reveal.mp4">Product video</a>
</p>

## Gallery

<p align="center">
  <img src="docs/images/photo-desk.jpg" alt="The finished keyboard" width="900">
</p>
<p align="center">
  <img src="docs/images/desk.jpg" alt="Render on a desk" width="440">
  <img src="docs/images/room-close.jpg" alt="Render, close-up on a desk" width="440">
</p>

## License

- **Hardware designs** (PCB, plate, frame, stabilizers, knob, layout): [CC BY-NC-SA 4.0](LICENSE). You may build and modify Futura with attribution, not commercially, and share changes under the same license.
- **Images and videos:** all rights reserved.
- **Firmware:** based on [ZMK](https://github.com/zmkfirmware/zmk) (MIT). The Futura-specific files are MIT as well.

### Third-party parts of the design

- Several footprints (diodes, LEDs, encoder and the hot-swap footprints, which I adapted for the Hades switches) come from [ScottoKeebs](https://github.com/joe-scotto/scottokeebs) by Joe Scotto, CC BY-NC-SA 4.0.
- The XIAO footprint and symbol come from [Seeed Studio](https://wiki.seeedstudio.com/XIAO_BLE/) (CC BY-SA 4.0).

**Keycaps:** their shape follows the keycaps of Work Louder's [KNOB](https://www.worklouder.cc/shop/keyboards/knob1). I modelled and printed them for my own keyboard, so the keycap files are not included.

Everything else in the designs is my own work. The exposed frame was inspired by Work Louder's XYZ Work Board. This project is not affiliated with any of the brands mentioned.

Created by Robin Mayer.
