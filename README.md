# ESP32 Smart Environmental Monitoring & Early Warning System

An ESP32 node that reads soil moisture at two points, rainfall, gas, light and motion, raises local alerts on a green LED, a red LED and a buzzer, and serves the live readings on a Wi-Fi dashboard. Built stage by stage as a second-year ECE project, starting from the parts already on hand.

## Status

Stage 2 (sensor integration) is under way. Soil, rain and the MPU6050 are wired, measured and calibrated. The LDR is parked with an open fault.

| Item | State |
| --- | --- |
| Day 1 firmware (green LED, red LED, passive buzzer) | Written, not yet confirmed running on hardware |
| Board bring-up | Working on a 38-pin board in the expansion base, port COM4. See `docs/board-bringup.md` |
| Day 2 analog sensors | Three of four channels measured. Soil A, Soil B and rain work, with dry and wet values recorded in `docs/calibration.md` |
| LDR on GPIO 32 | Parked. Reads 0 in every condition, so the fault is on the LDR side, not the pin |
| Day 3 MPU6050 | Working at 0x68 on GPIO 21 and 22. Tilt, vibration and gyro baselines recorded in `docs/calibration.md` |
| Sensor stages (Day 4 onwards) | Not started |

The soil, rain, LDR and MPU6050 wiring has been exercised on hardware, and the numbers in `docs/calibration.md` are measured rather than designed. The gas sensor, the thresholds and the dashboard are still intended design only.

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
| LDR | 32 | analog in, `INPUT_PULLUP` | Bare LDR between GPIO 32 and GND, internal ~45 k pull-up is the divider. **Not working yet, see the calibration log** |
| Soil A | 33 | analog in | Dry 4035, wet 2705 |
| Soil B | 34 | analog in, input only | No internal pull-up. Dry 4095, wet 2465 |
| Rain | 35 | analog in, input only | No internal pull-up. Dry about 1550, wet about 3950, rises when wet |
| MQ-2 A0 | 36 | analog in, input only | Module run at 3.3 V for now, see the feasibility notes |
| Spare analog | 39 | analog in, input only | No internal pull-up |
| MPU6050 SDA | 21 | I2C data | 3.3 V, address 0x68 confirmed on the I2C scan |
| MPU6050 SCL | 22 | I2C clock | Both pins sit on the edge of the base opposite the analog pins |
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
docs/calibration.md           measured readings per channel, and the open items behind them
firmware/day1_leds_buzzer/    Day 1 sketch and its wiring notes
firmware/day2_analog_sensors/ Day 2 sketch, wiring notes and the measured readings
firmware/day3_i2c_scanner/    Day 3 bus scan, used to prove a device is on the I2C bus
firmware/day3_mpu6050/      Day 3 tilt and vibration sketch, wiring notes and the baselines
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
- The LDR uses the ESP32's internal pull-up instead of a 10 k resistor, so the light reading is nonlinear and only good for a bright / dark threshold. It is also not working at all yet: GPIO 32 reads 0 in every condition and the fault is still open.
- The percentages the Day 2 sketch prints are two-point maps from one dry and one wet reading, not real moisture content. The soil probes also corrode and drift if they are left powered in wet soil.
- The Day 3 tilt angles come from the accelerometer alone, so they are only valid on a board that is being held still. Mid-shake the sketch printed 140 degrees that no physical angle produced.
- The Day 3 sketch measures the gyroscope's resting offset once, at startup, so the board has to sit still for about a second after reset. Move it in that window and the offset is wrong for the whole run.
- The base's 5V / 3.3V jumper position has never been confirmed by eye, so the base's output voltage is unverified.
- No breadboard, so the LED and buzzer circuits are soldered or twisted assemblies rather than a plug-in build.
- The nRF24L01 wireless extension is out of scope while there is only one module.
