# ESP32 Smart Environmental Monitoring & Early Warning System

An ESP32 node that reads soil moisture at two points, rainfall, gas, light and motion, raises local alerts on a green LED, a red LED and a buzzer, and serves the live readings on a Wi-Fi dashboard. Built stage by stage as a second-year ECE project, starting from the parts already on hand.

## Status

Stage 1 (hardware verification and the Day 1 alert test) is in progress.

| Item | State |
| --- | --- |
| Day 1 firmware (green LED, red LED, passive buzzer) | Written, not yet confirmed running on hardware |
| Board bring-up | In progress on the older 30-pin board. The new 38-pin boards still have a USB / COM port problem |
| Sensor stages (Day 2 onwards) | Not started |

Nothing in the sensor stages has been wired yet. Treat everything below the Day 1 section as the intended design, not as measured fact.

## Hardware

On hand and in scope:

| Part | Interface | Supply | Used for |
| --- | --- | --- | --- |
| ESP32-WROOM-32 dev board, 38-pin (plus an older 30-pin board) | 3.3 V logic | 5 V over USB | Controller |
| ESP32 expansion base | passive breakout | 5 V or 3.3 V in | Mechanical mount only, not a second controller |
| 2 x soil moisture sensor | analog out | 3.3 V | Soil moisture at two points |
| Rain sensor module | analog out (AO), digital out (DO) | 3.3 V | Rain detection |
| MQ-2 gas sensor module | analog A0, digital D0 | heater wants 5 V | Smoke / gas trend |
| MPU6050 | I2C | 3.3 V | Tilt, vibration, movement |
| Bare 2-pin LDR | resistive | n/a | Light level |
| Passive buzzer | digital, square wave | 3.3 V | Audible warning |
| Green LED, red LED | digital | 3.3 V | Status and alarm |
| 2 x 220 ohm resistor | n/a | n/a | One per LED |
| Jumper wires (M-F) | n/a | n/a | Connections |

Parked for later or for other projects: RC522 RFID reader and cards, matrix keypad, key switch, metal detector, 3.3 V adapter modules, battery holder, humidifier modules, pan-tilt brackets, single nRF24L01 module. The nRF24L01 is parked because one module cannot form a link; Wi-Fi covers the dashboard.

## Pin map

All numbers are GPIO numbers, not silkscreen labels. The 30-pin and 38-pin boards print different labels for the same pins.

| Function | GPIO | Mode | Notes |
| --- | --- | --- | --- |
| Green LED | 25 | digital out | 220 ohm in series, anode to the resistor |
| Red LED | 26 | digital out | 220 ohm in series, anode to the resistor |
| Buzzer | 27 | digital out, `tone()` | Passive buzzer |
| LDR | 32 | analog in, `INPUT_PULLUP` | Bare LDR between GPIO 32 and GND, internal ~45 k pull-up is the divider |
| Soil A | 33 | analog in | |
| Soil B | 34 | analog in, input only | No internal pull-up |
| Rain | 35 | analog in, input only | No internal pull-up |
| MQ-2 A0 | 36 | analog in, input only | Module run at 3.3 V for now, see the feasibility notes |
| Spare analog | 39 | analog in, input only | No internal pull-up |
| MPU6050 SDA | 21 | I2C data | 3.3 V, address 0x68 |
| MPU6050 SCL | 22 | I2C clock | |
| SPI SCK | 18 | shared clock | RC522 and nRF24L01, when they are added |
| SPI MISO | 19 | shared data in | |
| SPI MOSI | 23 | shared data out | |
| RC522 CS, RST | not assigned yet | digital out | Chosen in the RFID stage, avoiding boot and flash pins |
| nRF24L01 CS | not assigned yet | digital out | Parked |

Why these pins, and which pins are forbidden, is in `docs/gpio-map.md`.

## Repository layout

```
README.md                     this file
docs/feasibility.md           whether the project works with the parts on hand, and the compromises
docs/gpio-map.md              pin allocation and the ADC2 / Wi-Fi reasoning
docs/stage-plan.md            the six-day build plan and its exit criteria
docs/board-bringup.md         Stage 1 board bring-up notes and the USB / COM port problem
firmware/day1_leds_buzzer/    Day 1 sketch and its wiring notes
```

## Building and flashing

1. Arduino IDE with the ESP32 board package by Espressif installed.
2. Tools > Board > ESP32 Arduino > **ESP32 Dev Module**.
3. Tools > Port > the COM port that appears when the board is plugged in.
4. Open the `.ino` file, then Upload.
5. If the upload fails with a connect error, hold **BOOT**, tap **EN**, release **BOOT**, then upload again. Many of these boards do not auto-reset.
6. Open the Serial Monitor at **115200**.

Power rule: exactly one 5 V source at a time. Never feed the expansion base over USB while the dev board's own USB port is also connected.

## Getting this into GitHub

The history is already committed. Create an empty repository on GitHub (no README, no .gitignore), then from inside this folder:

```bash
git remote add origin https://github.com/<your-username>/esp32-env-monitor.git
git branch -M main
git push -u origin main
```

## Known limitations

- The MQ-2 runs at 3.3 V for now, so its heater is under temperature and the readings are useful as a trend, not as calibrated ppm.
- The LDR uses the ESP32's internal pull-up instead of a 10 k resistor, so the light reading is nonlinear and only good for a bright / dark threshold.
- No breadboard, so the LED and buzzer circuits are soldered or twisted assemblies rather than a plug-in build.
- The nRF24L01 wireless extension is out of scope while there is only one module.
