# People Counter

A small box above a door that counts how many people go in, how many go out, and how many are inside. You can print and build it yourself. It measures distances only: **no camera, no sound, no names.** It runs on a phone charger, has a battery for power cuts, and reports by radio.

| On the wall | Seen from below: the opening that the sensor looks through |
|---|---|
| ![Front of the people counter: battery pack at the top with its turning bar, lid with the name below](docs/images/front.png) | ![Underside of the case with the opening for the distance sensor](docs/images/from_below.png) |

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

> [!CAUTION]
> **Never use it to know who is still inside in a fire or another emergency.** Every counter of this kind makes mistakes, and they add up. Use a roll call and the rules of your building.

## Who it is for

| Industry | What the count helps with |
|---|---|
| Shops and malls | Visitors by the hour, staff at the right times |
| Offices and coworking | Which meeting rooms and floors are really used |
| Schools, colleges and libraries | How full a reading room or hall is |
| Hospitals and clinics | How full a waiting room is, without a camera |
| Hotels, restaurants and gyms | When it gets crowded |
| Public toilets and washrooms | Clean by use and not by the clock |
| Temples, museums and events | Visitors through one narrow door |
| Building managers | Fresh air, light and cooling to suit the number of people |

**Do not use it for:**

- **Evacuation, rescue or a legal limit of people.** See above.
- **Access control, attendance or pay.** It cannot tell who somebody is, and it can miss people.
- **Following one person.** At a door that only one person uses, a count tells when that person comes and goes. Do not hang it there without that person's consent.
- **Wide doors, open passages and crowds.** People side by side count as one.
- **Outdoors,** or above a door in direct sun or rain.

## Tell people about it

Put a notice at the door before you switch it on: what is counted, why, for how long the numbers are kept, and whom to ask. The lid says "PEOPLE COUNTER, no camera, no sound", but few people will read that from below. Do not hang it in secret. Counts of a small team can still say something about single people, so report by the hour or the day where you can. Ask what the law of your country, your building's owner and your staff's representatives want.

## What it does

- **Counts in and out** with a laser distance sensor that looks down in two views, one behind the other. Their order tells the direction.
- **Works out how many are inside,** and warns when there are more than you allow.
- **Starts again from zero** after some hours without anybody, so that yesterday's mistakes do not stay.
- **Ignores people who turn round** below it, and learns fixed things in its view, such as a cupboard.
- **Keeps counting in a power cut** for about two and a half days, by our calculation, and tells you that the power is off.
- **Uses our receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  P[People walk below] --> D[Distance sensor, two views]
  D --> S[People counter]
  U[Phone charger, 5 V] --> S
  S -- LoRa --> R[LoRa receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

## How it fits together

![Cutaway of the people counter on the wall above a door: battery pack at the top, radio with the USB cable in the middle, distance sensor at the bottom, looking down](docs/images/cutaway.png)

![Exploded view of the people counter with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. In the cutaway, the lid and the turning bar are taken off, the door is drawn much too small, and the antenna, the thin wires and the spring contacts are not shown.

The case is 83 × 93 × 24 mm, plus 1.4 mm at the battery latch and 6 mm at the turning bar. It weighs about 160 g.

## Is your door right for it?

| Look at | Good |
|---|---|
| Width | Up to about 90 cm, where people pass one by one |
| Height of the sensor | 2.0 to 2.5 m above the floor |
| Side | The side to which the door leaf does **not** open. A leaf that swings below the unit disturbs the count |
| Wall below the unit | Flat. The sensor looks down only about 11 mm in front of the wall, so a frame that sticks out more is in its way. Then put a flat board of the same thickness behind the unit |
| Below it | Nobody waits or queues right there. A counter, a chair or a curtain is a bad neighbour |
| Light | No direct sun on the floor or on the sensor |
| Power | A socket near enough for a fixed cable |

Anything more than 1.25 m below the sensor does not count, so that the floor and most dogs are ignored. **Small children can be missed too:** with the sensor at 2.2 m, everybody shorter than about 95 cm, and at 2.5 m, everybody shorter than about 1.25 m.

## Parts and cost

About **₹2,900** before delivery, if you have a spare phone charger and cable. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| VL53L1X laser distance sensor board, about 25 × 10.5 mm ([Quartz Components](https://quartzcomponents.com/products/nano-a000005), ₹480 and GST) | 566 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb). Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Resistor 1 kΩ, ¼ W | 2 (est.) |
| Screws: 3 M2.5 × 8 mm pan head, 4 M2.5 × 8 mm countersunk, 1 M3 × 16 mm pan head with a washer | 35 (est.) |
| For the wall: two 4 mm pan head and two 3.5 mm countersunk screws, with plugs | 20 (est.) |
| Only for the [circuit board](#circuit-board): three M2 × 5 mm screws and a jumper cap. The board and its parts are priced by the board maker | 15 (est.) |
| About 85 g of PETG or ASA filament | 95 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, cable ties and clips, epoxy | 170 (est.) |
| USB phone charger with a BIS mark, 5 V, and a USB-A to USB-C cable with a straight plug | have one, or 250 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

**Before you buy the sensor board,** see that it is a VL53L1X and not the older VL53L0X, and that it works from 3.3 V.

## Printing

> [!TIP]
> Measure the sensor board, the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change `board_l`, `board_w` and `board_t` (sensor) or `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt), and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm. Do not press in a larger one. The slot for the USB cable is 4.2 mm wide: `cable_d` in `case.part.txt`.

Use PETG or ASA with 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls | Infill |
|---|---|---|---|
| `case.stl` | 1 | 6 | 50 % |
| `lid.stl`, `pack_shell.stl` | 1 each | 4 | 30 % |
| `pack_cover.stl`, `turning_bar.stl` | 1 each | 4 | 60 % |

[`people_counter_plate.3mf`](hardware/people_counter_plate.3mf) holds all five with these settings, and [`people_counter.step`](hardware/people_counter.step) is for changing them in a CAD program. Print one battery pack first and try its latch: its release was calculated, not tried.

**Strength in a simulation** of PETG parts at 40 °C. It hangs above people's heads, so we asked for a factor of 3 or more. These are estimates, not tests of printed parts:

| Load | Weakest part | Safety factor |
|---|---|---|
| 20 N (about 2 kg) at the battery pack, held by the turning bar | bar / case at the bar's screw | 4.2 / 3.0 |
| 20 N at the lid, with all four screws in the wall | case | 10 |
| 1 N for ten years, more than the pack weighs | bar / case | 16 / 12 |

The simulation does not cover the screws, the plugs in your wall, or knocks.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads, on its underside |
| Phone charger | The XIAO's own USB-C socket |
| 1 kΩ resistor | between 5V and GND. It drains the charger after a cut, so that the cut is noticed soon |
| Sensor board VIN, GND, SCL, SDA | 3V3, GND, D6, D7 |
| D0 | to GND **only** if in and out are to be swapped, see [Which way is in](#which-way-is-in). Else leave it open |

1. **First, cut the XIAO's D0 pin** flush with its black strip, before you join the two boards. It must not enter the radio board, which has a button and a resistor there. Solder to D0 on the XIAO itself.
2. Solder the battery lead to the BAT pads before the radio board covers them.
3. Join the boards. With no battery and no USB, check with a meter: there **must not be about 10 kΩ between D0 and 3V3**.
4. Insulate every joint.

Leave the sensor board's XSHUT and GPIO1 pins open. The radio board uses D1 to D5 and D8 to D10, so leave those free too.

## Circuit board

The pictures of the board are [at the top of this page](#people-counter).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/people_counter_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): a KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the files for the board maker, the parts list, the [schematic](hardware/pcb/fabrication/people_counter_schematic.pdf) and an [assembly drawing](hardware/pcb/fabrication/people_counter_assembly_drawing.pdf). Order [`people_counter_gerbers.zip`](hardware/pcb/fabrication/people_counter_gerbers.zip) with 2 layers, 1.6 mm thick, with a lead-free finish. It is 64 × 35 mm with one corner cut out, and carries no mains voltage. The shop part numbers are left empty, because we have not checked any.

Compared with the hand wiring, it adds protection against a reversed battery (Q1) and two capacitors at the radio's supply, and no pin has to be cut. R6 is the 1 kΩ resistor that drains the phone charger.

| On the board | What goes there |
|---|---|
| BATTERY (JST PH, 2 pins) | Wires from the spring contacts in the case, + and − as marked |
| DISTANCE (JST XH, 4 pins) | Sensor board: 3V to VIN, G to GND, CL to SCL, DA to SDA |
| SWAP IN/OUT (2 pins) | A jumper cap, only if in and out are to be swapped |
| The XIAO's own USB-C socket | Phone charger's cable. Its plug lies above the empty part of the board |

1. Solder the small parts, or have the board maker do it. Then solder the plugs and the two pins.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes marked + and −. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut everything below the board to 2 mm or less.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The other way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery comes near it, check with a meter that BAT+ and GND, and 3V3 and GND, are not joined. Between 5V and GND it should show about 1 kΩ, which is R6, and not a short.
5. Power it from USB alone first, and load the program. Then unplug USB, **check the battery's plus and minus with a meter**, and plug the battery in. From then on, always connect the battery before the phone charger.
6. Put the two wall screws at the ends of the bay in before the board. Then fix the board on the three posts in the case with **M2 × 5 mm** screws. Longer ones can come through the floor.

Not confirmed: the height of the LoRa board's sockets (we assumed 8.5 mm) and the thickness of both radio boards. Measure them before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **VL53L1X 1.3.1** by Pololu.
3. Open `firmware/people_counter`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table. Move a hand 30 cm in front of the sensor from one long edge of its board to the other, and look at the counts.

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
3. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
4. Charge the pack through its own USB-C socket until the board's light shows that it is full. The XIAO charges with only about 50 mA. Its charger chip gives up after 10 hours, so it can keep a pack full, but not fill an empty one.
5. Peel the clear film off the sensor. Slide its board into the groove, with the chip toward the opening. **The long side of the small black chip has to run along the wall.** On most boards of this size it does, but look at yours. If it stands across, set `CHIP_LONG_SIDE_ALONG_WALL` in `config.h` to `false`.
6. Leave the opening free. Glass, tape or a cover there sends light back and blinds the sensor.
7. Solder everything as in the wiring diagram, or use the circuit board. Hand-wired: stick in the radio on its side, with its USB socket toward the cable slot. Keep the antenna flat along a wall, away from the battery.
8. Put a small piece of foam on the sensor board, so that the lid holds it down.

### Hanging it above the door

Two people, a steady ladder, and no work above others' heads.

1. Find out what is inside the wall above the door, such as cables, before you drill.
2. Hold the empty case over the middle of the door with the **sensor's opening down** and the battery at the top. Mark all four holes: two behind the pack, 32 mm apart, and two at the ends of the electronics bay, 71.6 mm apart.
3. Use plugs that suit the wall, and all four screws. **Tape is not enough above people's heads.** The two at the ends of the bay go in before the electronics.
4. Plug the USB cable into the XIAO, lay it into the slot, and put a cable tie round it just inside the wall, so that it cannot be pulled out. Screw on the lid.
5. Put the pack's two tabs into the slots, press the other end down until it clicks, and **turn the bar over it**. Tighten its M3 screw until the bar moves only stiffly.
6. Clip the cable to the wall along its whole way, so that nobody can catch it and no loop hangs down where children play. Plug in the charger last.
7. Pull at the case and at the pack with a hand. Nothing may move.

### Which way is in

If the unit hangs **inside** the room, people who come in walk away from its wall, and it is right as it is. If it hangs **outside**, join D0 to GND, or put on the jumper marked SWAP IN/OUT. Test it: walk in once and look at the receiver's page.

### Try it

Walk in and out ten times at your usual speed. Then stand there for an hour at a busy time and count by hand too. That tells you how far you can trust it at **your** door. Do this again after you move anything near it.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The counter has its own card there. Open the card's settings to give it a name.

It reports every 10 minutes, and at once when it gets crowded, when the power goes or comes back, or when something is wrong:

| Name | Meaning |
|---|---|
| `inside` | people in the room now, never less than 0 |
| `people_in`, `people_out` | since the counts last started again |
| `crowded` | more people inside than `most_inside`. It ends when there are a tenth fewer |
| `mains_on` | whether the phone charger gives power. A change is told after a minute |
| `sensor_fault` | no answer from the distance sensor, or something sits right in front of it |
| `battery_mv`, `battery_low` | its battery |

In a long power cut, once the battery is low, it stops counting and sends only the last three. Its counts are kept through a restart, up to two hours old.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 600 | Time between reports when nothing special happens |
| `most_inside` | 50 | `crowded` above this |
| `quiet_minutes` | 240 | Start again from zero after this long without anybody at the door, 20 to 720. If your door is used day and night, choose the longest quiet time that it really has |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`.

`quiet_minutes` also counts while people sit in the room and nobody passes the door. In a cinema or an exam hall, set it longer than the longest show.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"most_inside": 30}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour, so news can be some minutes late.

## Battery

While the power is on, the charger runs the counter and keeps the pack full. In a cut it goes on for **about two and a half days**, by calculation: the sensor takes about 20 mA while it counts, out of about 1500 usable mAh. Counting ends at 3.6 V, and the rest is kept for the reports. This is not measured. It is made for a charger, not for running on the battery alone.

To take the pack out, turn the bar aside, press the button at the pack's end, and lift that end. It charges from any USB-C charger. To put it back, tabs in first, press down until it clicks, and **turn the bar back over it**.

> [!WARNING]
> - Charge an empty pack where you can see it, on a hard surface, at room temperature. Its charger board gets warm, so keep the slots open.
> - The pack stays on a charger all the time. Look at it every few months. If it bulges or its cover no longer sits flat, stop using it.
> - Do not use a swollen, dented or unprotected cell.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## How good is the count?

We do not know yet, because nobody has tried it at a real door. On a computer, with simple moving shapes in place of people, it counted walkers of 1.1 to 1.9 m at up to 1.8 m/s correctly, and nobody who turned round. Real people carry bags, hold hands and stop to talk. Expect mistakes like these:

- **Side by side, or close behind each other:** counted as one.
- **Trolleys, wheelchairs, prams, umbrellas and large bags:** may count wrongly.
- **Dark hair and dark, rough cloth** send little light back. Some people may be missed.
- **Standing in the doorway for minutes:** is taken for a thing, and is not counted.
- **`inside` drifts,** because each mistake stays until the counts start again. `people_in` alone is the better number for trends.
- **Two doors:** one counter sees one door. The receiver does not add them up.

## More cautions

- **The laser** is invisible and weak. The chip's maker, ST, states Class 1 for it, which is safe for eyes in normal use. Do not look into it with a magnifying glass, and do not change the program to drive it harder.
- **Dry rooms only.** Dust and cobwebs in the opening cause faults, so brush it out twice a year.
- **Other sensors:** a gesture tap or robot vacuum with the same kind of infrared light nearby could disturb it. We have not tried that.
- **Readings can be seen.** Those to our receiver are signed, so they cannot be forged without your key, but they are not encrypted. Somebody nearby could learn when the room is empty. LoRaWAN encrypts them.
- **Radio rules.** The link to our receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the people counter and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 175 x 150 x 85 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further.

- **Test first:** hundreds of real people at several doors, compared with a hand count or a video that the people agreed to; dark hair, scarves, helmets and turbans; children; sun on the floor; other mounting heights; the direction of the two views on the bought board, which we took from the documents of others and not from ST's own manual; the latch and the contacts over a thousand changes; what years on the charger do to the cell.
- **Improve:** the VL53L8CX sensor has 8 × 8 zones and could tell two people side by side apart, and cover a wider door. Add a window made for these sensors against dust, a way to add up several doors, a mount for high ceilings, and a count that is corrected each night.
- **Electronics:** one circuit board with its own certified radio module, a charger made for standby use that holds the cell below 4.2 V and reads its temperature, and encryption on the link to our receiver. A different key in each unit.
- **Case:** an injection-moulded, flame-retardant plastic such as UL 94 V-0, and a tamper-proof mount with a safety cord.
- **Look into, for India:** WPC equipment type approval for the radio, BIS registration for the cell (IS 16046 Part 2) and for the charger if you supply one, the rules for battery and electronic waste, and the Digital Personal Data Protection Act if counts are joined with anything about people. **Elsewhere:** laser safety after IEC 60825-1 for the finished unit, CE with the Radio Equipment Directive, or FCC. UN 38.3 applies to shipping the cells. Rules change, so ask a test laboratory for the current list.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/people_counter`](firmware/people_counter) | The program. `door_count.h` turns two distances into people in and out, and `distance_views.h` works the sensor. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license, and [Pololu's VL53L1X library](https://github.com/pololu/vl53l1x-arduino), which has the BSD 3-clause license.
