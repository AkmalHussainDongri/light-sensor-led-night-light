# Light-Activated Night Light (Level 1)

A tiny embedded project: **one sensor in, one output out**.
An LDR (light sensor) is read twice a second. When the room gets dark, an LED turns on; when it gets bright, the LED turns off.

## What it does

| Part | Role | Pin |
|------|------|-----|
| LDR module (analog output) | Sensor (input) | A0 |
| LED + 220 ohm resistor | Output | D9 |
| Arduino Uno | Microcontroller | - |

## Wiring diagram

[![Wiring diagram](Wiring.png)](Wiring.png)

| From | To |
|------|----|
| LDR VCC | Arduino 5V |
| LDR GND | Arduino GND |
| LDR AO | Arduino A0 |
| Arduino D9 | 220 ohm resistor |
| 220 ohm resistor | LED anode (+, long leg) |
| LED cathode (-, short leg) | Arduino GND |

`diagram.json` is the same circuit in Wokwi's format.

## Simulation

![Simulation running](simulation.png)

## How to run

Run it online: [Open the project on Wokwi](https://wokwi.com/projects/481821458058416129)

**In the simulator (no hardware needed)**
1. Go to [wokwi.com](https://wokwi.com) and start a new **Arduino Uno** project.
2. Replace the contents of `sketch.ino` and `diagram.json` with the files from this repo.
3. Click **Start simulation**.
4. Click the light sensor and change its **Lux** slider. Dim it: the LED turns on. Brighten it: the LED turns off.
5. Open the Serial Monitor to see the readings.

## How it works and design decisions

- **Sensible read interval:** the sensor is read every 500 ms. Light changes slowly, so reading faster would only waste power and flood the serial output.
- **No `delay()`:** timing uses `millis()`, so the loop is never blocked and more features can be added later.
- **Hysteresis:** the reading goes up as the room gets darker. The LED turns ON when the reading goes above 600 and turns OFF when it drops below 500. Using two thresholds with a gap between them stops the LED flickering when the light level sits near a single cutoff.
- **Dark = higher reading** for this LDR module. If your module is the opposite, flip the two comparisons in `sketch.ino`.
- **220 ohm resistor** limits LED current to a safe level (about 10-15 mA at 5 V).

## Files

- `sketch.ino` - the firmware
- `diagram.json` - Wokwi circuit
- `wiring.png` - wiring diagram image
- `simulation.png` - simulation image
- `README.md` - this file

## Possible next steps

- Use PWM on D9 to make the LED fade in brighter as the room gets darker.
- Average several sensor readings to reduce noise.
- Test the circuit on real hardware and compare the readings with the simulator.
