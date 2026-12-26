# Rain Gauge

A small solar rain gauge that you can print and build yourself. Rain runs through a funnel into a little bucket that tips over each time it is full, and the gauge counts the tips. It sends by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

![The rain gauge: a tall round funnel beside a small case with a solar panel, both on one plate over a pole](docs/images/hero.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

## What it does

- **Rain of the last 24 hours**, how hard it rains now, and a running total, in steps of about 0.2 mm.
- **Tells you when rain begins.** The first tip after a dry hour is sent at once, without waiting for the next report.
- **Runs on sunlight.** The bucket needs no power, so a 500 mAh battery and a small solar panel are enough.
- **Funnel and panel keep apart.** The panel sits beside the funnel and about 90 mm below its rim, so it should neither block rain nor splash into it.
- **Easy to clean.** The leaf guard lifts out of the funnel, and three screws free the bucket.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.
- **Ready for a weather station.** The rain part works alone and [comes off with four screws](#using-the-rain-part-elsewhere).

```mermaid
flowchart LR
  F[Funnel and tipping bucket] -- switch, 2 wires --> A[Solar case]
  A -- LoRa --> R[Home receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Where to put it](#where-to-put-it) · [Calibration](#calibration) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the rain gauge on its pole: the tipping bucket under the funnel, and the battery and radio in the solar case beside it](docs/images/cutaway.png)

![Exploded view of the rain gauge with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and wires and small screws are left out. The five feet for a flat place are not shown.

## How it works

![Section through the rain part, with its parts named](docs/images/inside.png)

The funnel's mouth is 120 mm across, which catches 113 cm². On that area 0.2 mm of rain is 2.26 ml of water. When about that much has run into the upper half of the bucket, the bucket tips, empties that half through the slots in the floor, and brings the other half under the spout.

A magnet on one end of the bucket closes a sealed reed switch while that end is down. On the other side the switch is open. So **every change of the switch is one tip**, and the program ignores the chatter of the contact for a quarter of a second. A second magnet on the other end only keeps the balance.

## Parts and cost

The electronics cost about **₹2,010**, plus about ₹800 for printing and assembly, so about **₹2,800** in all. Prices are before delivery, seen in December 2026, so check them before you order. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,009** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| Reed switch, normally open, 2 × 14 mm glass ([ElectronicsComp](https://www.electronicscomp.com/white-reed-switch-y213-214mm-normal-open)). Buy a few, because the glass breaks easily | 1 | 14 |
| Neodymium magnet, disc 5 × 3 mm ([JustKraft](https://justkraft.com/product/5mm-round-neodymium-magnet---3mm-thick---powerful-rare-earth-n35-disc-magnet---1-piece-nm5x3)) | 2 | 10 |
| Resistors 470 kΩ and 1 kΩ, capacitor 10 nF | 1 each | 10 (est.) |
| **Printing and assembly** | | **800 (est.)** |
| ASA filament, about 390 g, at ₹850 to ₹1,100 a kg, and PETG, about 12 g | | 400 |
| Stainless steel rod, 2 mm, cut to 44 mm. Stainless screws: M3 × 20 mm (2), self-tapping M2.5 × 10 mm (15) and M2.5 × 14 mm (3), M2.5 × 12 mm countersunk with plain nuts (4), M4 × 20 mm countersunk with nuts (4), and an M4 × 50 mm bolt with a locking nut. For a flat place instead of a pole, five 4 mm screws about 40 mm long | | 200 |
| Two-wire cable, about 40 cm; cable ties; neutral-cure silicone; epoxy; foam tape; thin wire; heat-shrink | | 200 |

A 1 inch steel pipe (33.7 mm outside) for the pole is extra.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. The four `all_printed_parts` 3MF files in [`hardware`](hardware) are ready-arranged plates. [The STEP file](hardware/rain_gauge.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Material | |
|---|---|---|---|
| `funnel` | 1 | ASA | Prints rim down. Smooth the slope if water hangs on it |
| `rain_unit_base` | 1 | ASA | Carries the bucket, the switch and the drains |
| `carrier_plate` | 1 | ASA | About 226 mm long. Needs a 256 mm bed, or lay it diagonally on a 220 mm one |
| `pole_socket` | 1 | ASA | For a pole. 6 walls, 60% infill |
| `foot_print_5` | 5 | ASA | For a flat place, instead of the pole socket. Print solid |
| `case_base`, `tray`, `hood`, `sunshade`, `wire_sleeve` | 1 each | ASA | The solar case, shared with other sensors |
| `spacer_print_4` | 4 | ASA | Print solid |
| `tipping_bucket`, `leaf_guard` | 1 each | PETG | Print solid |

Use a 0.4 mm nozzle, 0.2 mm layers, 4 walls and 30% infill, or 40% for the carrier plate. ASA stands the sun. The plates include both the pole socket and the feet, so remove the ones that you do not need.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| 470 kΩ | Between 3V3 and D6 |
| 10 nF | Between D6 and GND |
| 1 kΩ | Between D6 and the reed switch's first wire |
| Reed switch's second wire | GND |

The reed switch works either way round. The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

You can build the gauge with the hand wiring above, or with this board, which replaces it.

The pictures of the board are [at the top of this page](#rain-gauge).

The radio boards are the same bought ones, and the program does not change. The pictures of them are simplified. The board adds two things to the wiring: a transistor that protects the XIAO from a reversed battery, and two small capacitors at the radio's supply.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/rain_gauge_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Files.** [`hardware/pcb`](hardware/pcb) has the KiCad 9 project. Its [`fabrication`](hardware/pcb/fabrication) folder has the [Gerber files](hardware/pcb/fabrication/rain_gauge_gerbers.zip), the [parts list](hardware/pcb/fabrication/rain_gauge_parts_list.csv), the placement file, the [schematic](hardware/pcb/fabrication/rain_gauge_schematic.pdf) and the [assembly drawing](hardware/pcb/fabrication/rain_gauge_assembly_drawing.pdf).

**Ordering.** 2 layers, 1.6 mm, lead-free finish. The board maker can fit the small parts, or you solder them by hand. Shop part numbers are left empty, so choose them yourself and look at the maker's preview for each part's direction. We have no price for the board yet, and it is not in the cost above.

**Measure first.** The height of the LoRa board's sockets and the thickness of both radio boards are our estimates. Measure your kit before you order.

| Plug on the board | Type | For |
|---|---|---|
| `BATTERY` | JST PH, 2 pins | The battery, + and − as marked |
| `SOLAR` | JST XH, 2 pins | The solar panel, + and − as marked |
| `HEAT SW` | JST XH, 3 pins | The heat switch on the two outer pins, either way round |
| `RAIN` | JST XH, 4 pins | The reed switch on the two outer pins, `SW` and `G`, either way round |

**Building the board**

1. Solder the small parts, then the four sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, then solder its 14 pins and the two wires.
3. Solder two 1 × 7 pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. **Cut every pin under the board to 2 mm or less.** Two of them end close above the tray's steel screws.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. First power it from USB only, without the battery, and load the program.

**In the case.** Follow the [assembly](#assembly), with these changes:

- In step 12, put plugs on the cables instead of soldering them to the boards. Finish this before the battery goes into the case.
- After step 13, **stick insulating (Kapton) tape over the heads of the tray's three screws**. Lay the board on 2.5 mm foam tape that does not conduct, and bring the cables up through the tray's opening beside it.
- In step 14, put the soft foam pad on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. About 10 × 12 mm and 7 mm thick should fit: the gap to the hood's roof is 5.7 mm in the 3D model. Measure yours, and take foam that is 1 to 1.5 mm thicker. The closed hood then holds the board down. Do not use a cable tie, because it would press on the battery's space.
- Connect the battery without USB.

The board needs the hood that is in this repository now. It is 3 mm taller than in the first version.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/rain_gauge`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

**Test it on the table:** tip the bucket by hand ten times, about once a second. The next report should show 2.0 mm of rain. If it stays at 0, check that the switch opens and closes as the bucket tips.

## Assembly

**The rain part**

1. Clear the axle hole of the bucket until the 2 mm rod can be pushed through it and stays tight. The rod must turn freely in the wider holes of the two posts.
2. Glue one magnet into each end of the bucket with epoxy, level with the plastic, and let it set.
3. Solder the cable to the reed switch. Hold the wire with pliers between the glass and any bend, because the glass cracks easily. Insulate both ends.
4. Hold the bucket between the posts and push the rod through all three.
5. Slide the switch into its block from the outer end, with the cable going down through the floor. Measure with a multimeter: it must be **closed with the bucket down on that side and open on the other**. Shift the switch until it is, and only then seal the block and the cable's hole with silicone.
6. Turn the two M3 × 20 mm screws in from below until the bucket rests at about 20° on both sides. Calibration sets them finally.
7. Fix the funnel to the base with three M2.5 screws and press in the leaf guard. If the guard is too tight, scrape its three thin ribs.

**Plate and case.** Finish all soldering before the battery goes into the case.

8. **For a pole**, bolt the pole socket under the carrier plate with the four countersunk M4 bolts first: the units cover them later. **For a flat place**, screw the plate down at the end, through **all five** ears with a foot under each. With only the three behind the funnel, the plate failed our strength check.
9. Screw the rain part and the empty case base to the plate from below, with four M2.5 × 10 mm screws each.
10. Lead the switch's cable down through the plate, tie it to the two slots so that it hangs in a small loop, and take it up through the hole under the case. Rain then drips off the loop.
11. Screw the sunshade to the hood through the spacers with the four countersunk M2.5 × 12 mm screws and plain nuts, nuts inside the hood (a locking nut is taller and could touch the radio), lead the panel's wires through the wire sleeve, bond in the panel, and seal its edge, the sleeve and the screws with silicone. Stick the LoRa antenna flat inside the hood's long wall.
12. Fix both boards to the tray with foam tape that does not conduct, and solder everything in the [wiring table](#wiring), with the switch's cable, the panel's wires and the board's half of the battery plug. If the cell needs a different plug, change it away from the case, **one wire at a time**, so that the two bare ends can never touch.
13. Only now tape the battery to the case base, with the heat switch touching it and the plug still open. Screw the tray over them with the three **M2.5 × 14 mm** screws. Shorter ones barely grip, and the boards could then shift onto the battery.
14. Seal the hole under the case with silicone. Put a pad of soft foam on top of the boards, so that the closed hood lightly holds them down. **Check the battery's plus and minus with a multimeter before you plug it in**: the cell's plus must meet the wire that goes to BAT+. JST plugs are sold with either wire order, so do not trust the colours. Then plug it in and close the hood with four M2.5 × 10 mm screws.
15. On a pole, drill the pipe 4.5 mm for the M4 bolt that goes through the pole socket, so that the gauge can neither turn nor lift off.

## Where to put it

- **Open sky.** Keep it away from walls, trees and roofs by at least twice their height, and better four times. [Campbell Scientific's manual](https://s.campbellsci.com/documents/ca/manuals/arg100_man.pdf) for a similar gauge gives twice as a rule of thumb. A roof or a balcony gives wrong readings.
- **Level.** Put a spirit level across the funnel's rim, both ways. A tilted gauge tips too early on one side.
- **Panel toward the midday sun**, funnel behind it. In India that means the panel to the south, and then the funnel hardly shades it.
- **Firm.** A pole that shakes can tip the bucket without rain.
- **Clear of splashes**, with the rim at least 30 cm above the ground, and away from sprinklers.

Look into the funnel once a month and after storms. A blocked funnel looks like dry weather.

## Calibration

Every printed bucket is a little different, so do this once, before you trust the numbers.

1. Level the gauge and note `rain_mm`.
2. Let **500 ml** of water run slowly into the funnel, over 30 minutes or more. A bottle with a pinhole does it. Weigh the water if you can: 500 g is 500 ml.
3. Note `rain_mm` again after the next report. 500 ml on this funnel is **44.2 mm** of rain.
4. New `rain_um_per_tip` = old value × 44.2 ÷ the millimetres it showed. For example, 200 × 44.2 ÷ 42.9 = 206.

If it is off by more than about a fifth, turn the stop screws. Further in means less water for a tip. By our calculation one full turn of both screws changes it by roughly a tenth. Keep both sides alike, then calibrate again. The setting also changes the total that is already counted.

Later, 100 ml poured slowly should show about 8.8 mm. If it no longer does, clean the gauge.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The gauge has its own card there.
2. Open the card's settings and give it a name. These settings belong to the gauge:

| Setting | At first | What it does |
|---|---|---|
| **Rain for one tip** (`rain_um_per_tip`) | 200 | Thousandths of a millimetre for each tip, 50 to 2000. See [Calibration](#calibration) |
| **Time between readings** (`period_s`) | 600 s | How often it reports |

It reports:

| Name | Meaning |
|---|---|
| `rain_24h_mm` | Rain in the last 24 hours |
| `rain_rate_mmh` | How hard it rains, in mm an hour, from the tips of about the last ten minutes |
| `rain_mm` | All rain since the start |
| `temperature_c` | Inside the case, **not the air**. The sun heats it |
| `battery_mv`, `charging`, `battery_low` | Its battery |

To be warned of heavy rain, set a limit for the rain rate or the 24 hours on the receiver. For rain by calendar day, take the difference of `rain_mm` from one day's end to the next.

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set rain_um_per_tip 206`. Close the Serial Monitor and the sensor starts again with them. The 24 hours then begin anew.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The gauge takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 15}` | `00 01 88 0E` | Minutes between readings, 1 to 720 |
| `{"rain_um_per_tip": 206}` | `00 1C 9C 03` | 0.206 mm of rain for one tip |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The gauge keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked.

## Battery life

**These are estimates. Nothing has been measured.** With the home receiver the gauge should use about 4 mAh a day. The closed switch adds up to 0.17 mAh a day, because about 7 µA flows through the 470 kΩ resistor while the bucket rests on that side. A 500 mAh cell would then last **roughly three months without any sun**. The panel should refill a day's use in well under an hour of good sun. LoRaWAN over a long distance uses more. Below 3.55 V it reports only once an hour.

## Using the rain part elsewhere

The funnel, bucket and base form a unit of their own, meant to go on a weather station too. It needs only two wires and four M2.5 screws from below, in a rectangle of 30 × 32 mm, which is the same pattern as the solar case. Leave the drains and the two stop screws open below, as the windows in the carrier plate do. In the program, [`rain_math.h`](firmware/rain_gauge/rain_math.h) does all the counting and uses no Arduino code.

## Limits and cautions

- **Not for official records, insurance claims or flood warnings.** Reports can get lost, and a gauge can block just when it matters.
- **Heavy rain reads low.** Water that runs in while the bucket tips is not counted. Wind also carries drops past any gauge that stands above the ground.
- **Light rain comes late or not at all.** The first 0.2 mm only shows when the bucket tips, and drizzle can dry in the funnel.
- **Rain only.** Snow and hail are not measured properly.
- **Strength is only calculated, not tested.** A computer check of wind at 180 km/h on plastic at 60 °C estimated 2.4 times the strength needed for the carrier plate on a pole, 2.1 for the pole socket and 4.4 for the plate on its five feet. Under the gauge's own weight for ten years at that heat, the lowest estimate was 3.1. These figures are for a good print: a poor one could break in that wind. The screws, the pole and shaking were not checked. Do not put the gauge where it could fall on somebody.
- **Lightning.** A metal pole in an open place can attract it. Do not make it the highest point near a house, and stay away from it in a storm.
- **Magnets are dangerous if swallowed.** Keep them away from children.
- **Battery.** Do not use a swollen, dented or unprotected cell. The heat switch acts only on solar charging, not on USB charging.
- **The total** is saved every 6 hours and before a restart by USB. If the battery runs flat, up to 6 hours of the count can be lost.
- **The case** sheds rain but is not sealed against standing water.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the rain gauge and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 280 x 250 x 210 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The volume of a tip on both sides, with several printed buckets, at rates from drizzle to 200 mm an hour.
- The friction of the axle, and whether dust, algae or insects stop it after a monsoon.
- Whether the magnet works the switch every time, hot and cold, and never twice.
- A season beside a calibrated reference gauge.
- Radio range, battery life, rain tightness, sun and wind on real units.

**Improve**

- Mould the bucket and give it proper bearings. Printed layers hold drops and differ from piece to piece.
- Use a wider funnel with a sharp metal rim. Many professional gauges catch 200 cm² or more.
- Correct the loss in heavy rain in the program, from a measured curve.
- Notice a blocked funnel, and add a bubble level and a bird guard.
- Put everything on one circuit board with its own certified radio module, in place of the two bought radio boards on [our board](#circuit-board). Seal the case with a gasket and a vent.
- Give every unit its own radio key at the factory.

**Standards and approvals to look at** (named as a starting point, we have not checked the design against them)

- Rain measurement: WMO Guide No. 8, IS 5225 for rain gauges in India (check its current status), and EN 17277, which sorts rain intensity instruments into classes.
- Radio: equipment type approval (WPC ETA) in India, CE under the Radio Equipment Directive in Europe, FCC in the United States.
- Battery: IEC 62133-2 (IS 16046 in India) and UN 38.3 for transport.
- Case: IEC 60529 for the IP rating.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/rain_gauge`](firmware/rain_gauge) | The program. `rain_gauge.ino` and `rain_math.h` are about rain. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the design's source, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
