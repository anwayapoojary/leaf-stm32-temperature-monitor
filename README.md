# LEAF 02 | STM32 temperature monitor

A 45 × 40 mm two-layer sensor board for an external STM32. A thermistor measures local temperature. An optional I²C port accepts a second sensor for comparison. The example sketch streams the thermistor reading over UART.

![KiCad render of the populated board](Board.png)

**Design status** — AI-assisted KiCad 10 prototype. ERC, DRC and schematic parity passed under the project settings. The board has not been fabricated or bench-tested. The example firmware has not been compiled or flashed.

## Project files

| Task | Files |
| --- | --- |
| Open in KiCad 10 | [Project](Leaf02.kicad_pro) · [Schematic](Leaf02.kicad_sch) · [PCB layout](Leaf02.kicad_pcb) |
| Select components | [Bill of materials](BOM.csv) |
| Review manufacturing outputs | [Gerbers and drill file](fabrication/) |
| Program the external STM32 | [Arduino sketch](firmware/Leaf02/Leaf02.ino) |
| Inspect design checks | [Electrical rules](checks/ERC.txt) · [PCB design rules](checks/DRC.txt) |

Download the full repository using **Code → Download ZIP** and extract it before opening the KiCad project. The STM32 board and USB–UART adapter are external.

## Signal path

3.3 V → R3 (10 kΩ) → ADC node → RT1 (10 kΩ NTC at 25 °C) → ground. C2 filters the ADC node. At 25 °C the nominal source resistance is 5 kΩ, giving a 0.5 ms time constant with 100 nF. Using the same supply for the divider and ADC reference makes the conversion ratiometric. The back copper pour provides a ground return.

The sketch averages 32 samples and flags near-rail readings before applying the beta equation. The temperature estimate depends on the actual thermistor beta and resistor tolerance. Verify against a reference thermometer.

## Wiring

Use an external STM32F103C8 development board with 3.3 V logic. Connect by signal name with power removed. Pin 1 is square.

| Header | Pins in order | Connection |
|---|---|---|
| J1 | 3V3, GND, SCL, SDA, TX, RX, ADC | 3V3, GND, PB6, PB7, PA9, PA10, PA0 |
| J2 | 3V3, GND, SCL, SDA | Optional 3.3 V I²C breakout. Fit R1/R2 only if the bus lacks pull-ups. |
| J3 | GND, TX, RX | 3.3 V USB-UART adapter GND, RX, TX. Leave adapter power disconnected. |

## Assembly and bench test

1. Open Leaf02.kicad_pro in KiCad 10. Inspect the schematic, refill zones and run DRC. Compare the parts in BOM.csv with actual dimensions. RT1 uses a generic disc capacitor footprint and model as a mechanical placeholder for a radial NTC. Verify lead spacing and body clearance before ordering.
2. Review the Gerbers and drill file in fabrication/ against your board supplier’s rules. Solder the parts and check for a supply short before applying 3.3 V.
3. For a divider check, substitute a 10 kΩ resistor for RT1. Expect about 1.65 V at J1 pin 7. Disconnect power before changing parts.
4. Open firmware/Leaf02/Leaf02.ino in Arduino IDE with the STM32duino core. Select the matching F103 board and upload via ST-Link. Read J3 at 115200 baud, 8N1. The resistor test should give about 2048 counts and 25 °C.
5. Install RT1. Warm it gently and check that ADC counts fall as calculated temperature rises. Record reference temperature, raw counts and error at three temperatures. With RT1 removed, expect HIGH_RAIL. The optional I²C port is not used by the sketch.

## Expected serial output

At 115200 baud, the sketch reports elapsed milliseconds, the averaged 12-bit ADC reading, temperature in °C and a status flag. It sends one row roughly every second.

| Status | Interpretation |
| --- | --- |
| OK | The reading is within the conversion range. Check accuracy against a reference thermometer. |
| LOW_RAIL | ADC ≤ 4 counts. Check for a short to ground or an open R3. |
| HIGH_RAIL | ADC ≥ 4091 counts. Check for a disconnected RT1 or a short to 3.3 V. |

These are expected behaviors from the circuit and firmware. Bench measurements are still pending.
