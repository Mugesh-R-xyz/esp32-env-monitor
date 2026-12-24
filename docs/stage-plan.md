# Stage plan

Six working sessions. Each one ends with a test that either passes or does not, and the next stage does not start until the current one does. This is the plan agreed after the feasibility check; the stages map onto the seven stages of the original brief at the bottom.

## Day 1: LEDs and passive buzzer

- Wire the green LED to GPIO 25, the red LED to GPIO 26, the buzzer to GPIO 27, each LED through its own 220 ohm resistor.
- Flash the Day 1 sketch in `firmware/day1_leds_buzzer/`.
- **Exit criterion:** the Serial Monitor shows NORMAL, WARNING and FAULT cycling, the green and red LEDs alternate every two seconds, and the buzzer gives an audible half-second tone in the FAULT phase. If the buzzer only clicks, it is an active buzzer and the sketch needs a level change instead of `tone()`.

## Day 2: light, soil and rain

- LDR between GPIO 32 and GND, `INPUT_PULLUP`.
- Soil sensors on GPIO 33 and GPIO 34, signal to the pin, module powered from 3V3, grounds joined.
- Rain module AO to GPIO 35.
- Sketch prints raw counts and a mapped percentage for all four channels every second.
- **Exit criterion:** covering the LDR drops its reading sharply, a probe in water raises the soil reading, water on the rain board raises its reading, and the numbers return when the stimulus is removed. Record dry-air and wet values for each channel as the first calibration row.

**Outcome, 24 Dec 2026.** Three of four channels passed and were measured. The exit criterion had one thing backwards: a soil probe in water *lowers* its reading, it does not raise it. The rain board does rise when wet. Corrected readings are in `docs/calibration.md` and the firmware is in `firmware/day2_analog_sensors/`.

The LDR did not come up. GPIO 32 reads 0 uncovered, 0 covered and 0 with the pin empty, and the reading changes when the LDR is pulled off, so the pin is fine and the fault is on the LDR side. Parked as an open item rather than dropped, and the sketch has the channel set up with reporting switched off. Light level is the least important channel in the project, so this does not hold up Day 3.

## Day 3: MPU6050 over I2C

- SDA to GPIO 21, SCL to GPIO 22, VCC to 3V3, GND to GND.
- Sketch reads WHO_AM_I, then accelerometer and gyroscope, then computes tilt angles and a vibration magnitude.
- **Exit criterion:** WHO_AM_I returns 0x68, tilt follows the board being tipped, and tapping the table produces a vibration spike above the resting noise.

**Outcome, 24 Dec 2026.** The sensor answered the I2C scan at 0x68, with SDA on GPIO 21 and SCL on GPIO 22 and VCC taken from the base's dedicated 3V3 pin rather than the jumper-selected red rail. The tilt and vibration sketch then ran: tilt settles within a few degrees of zero with the board flat, follows the board when it is tipped, and holds when it is held at an angle. A tap pushes the vibration reading past 0.1 against a resting 0.07 to 0.08, and a hard shake reaches 1.020, which is 2 g.

The exit criterion is met with one difference: the address was confirmed by the scanner rather than by a WHO_AM_I read inside the running sketch. The committed sketch now reads WHO_AM_I at startup as well, and refuses to run if it is not 0x68.

Two things carry into Day 4. The gyroscope sits at 500 to 1000 raw counts with the board still, not at zero, so the sketch measures that offset at startup and subtracts it; the corrected value is what a threshold belongs on. And the tilt angles are only valid on a still board, since the shake test drove them past 100 degrees with no physical angle behind it. The baselines are in `docs/calibration.md`, and the firmware is in `firmware/day3_i2c_scanner/` and `firmware/day3_mpu6050/`.

## Day 4: MQ-2, thresholds and the alert state machine

- MQ-2 A0 to GPIO 36, module powered from 3V3 for now. Warm-up of a few minutes before readings mean anything.
- Combine all channels into one state machine: NORMAL, WARNING, FAULT.
- **Exit criterion:** a lighter or an alcohol wipe near the sensor drives the gas channel up and the red LED and buzzer respond, and the state returns to NORMAL when the air clears. Thresholds recorded with the raw values they were set from.

## Day 5: Wi-Fi dashboard

- ESP32 joins the local Wi-Fi and serves a page with the current readings, the alert state and the time of the last event.
- **Exit criterion:** a phone on the same network loads the page and shows readings that change when a sensor is touched.

## Day 6: integration, testing and documentation

- One sketch with everything, a 24-hour run log, a calibration table per channel, a wiring diagram, an architecture diagram and the write-up.
- **Exit criterion:** the system runs unattended, logs an alert event with a timestamp, and every claim in the write-up traces to a recorded reading.

## Mapping to the original brief

| Brief stage | Covered by |
| --- | --- |
| 1. Hardware verification | Stage 1 notes, `board-bringup.md`, `gpio-map.md`, `feasibility.md` |
| 2. Sensor integration | Day 2 and Day 3 |
| 3. Embedded processing | Day 3 and Day 4, filtering and thresholds |
| 4. Alert system | Day 1 and Day 4, the three states |
| 5. Wireless communication (nRF24L01) | Out of scope, one module only. Wi-Fi replaces it |
| 6. IoT dashboard | Day 5 |
| 7. Final integration and testing | Day 6 |
