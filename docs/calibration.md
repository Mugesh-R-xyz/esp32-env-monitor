# Calibration log

Every measured number the project depends on, with the conditions it was measured under. A threshold that cannot be traced back to a row here is a guess.

## Session 1: soil and rain, 24 Dec 2026

**Setup:** ESP32 Dev Module, 38-pin board, seated in the purple expansion base. Upload over the dev board's own USB port, port COM4. Arduino IDE, ESP32 Dev Module, Serial Monitor at 115200. All sensor modules fed from the base's 3V3 rail.

**Method:** raw `analogRead` counts from the Day 2 sketch, averaged over eight samples. Dry means the probe or board sitting in room air, untouched. Wet means the probe held in a glass of water, or the rain board's traces bridged with a wet finger.

| Channel | GPIO | Dry | Wet | Swing | Direction |
| --- | --- | --- | --- | --- | --- |
| Soil A | 33 | 4035 | 2705 | 1330 | falls when wet |
| Soil B | 34 | 4095 | 2465 | 1630 | falls when wet |
| Rain | 35 | about 1550 | about 3950 | 2400 | rises when wet |
| LDR | 32 | 0 | 0 | 0 | none |

Notes on the numbers:

- Soil B sits at the top of the range when dry, 4095, so it cannot report anything drier than that. Not a fault, it just means dry soil pins the reading and the channel goes blind to further drying.
- Soil A and Soil B differ by 60 counts dry and 240 wet. Same part, different unit. Each channel keeps its own pair.
- The rain channel's dry figure is the least trustworthy in the table. It comes from the run before the sensors were confirmed wired, so it may be a floating pin rather than a real dry reading. Re-measure on a dry board before setting a Day 4 threshold from it.
- Readings wander by 20 to 40 counts from sample to sample with nothing touching them. That is the ADC, not the sensor. Average before comparing against a threshold.

## Session 2: MPU6050, 24 Dec 2026

**Setup:** the same 38-pin board in the expansion base, same port and Serial Monitor as session 1. MPU6050 VCC from the base's dedicated 3V3 pin, GND to GND, SDA to GPIO 21, SCL to GPIO 22, AD0 left alone so the address stays 0x68. The module sat flat on the desk, then in the hand.

**Method:** the I2C scanner found one device, at 0x68. The tilt and vibration sketch then printed a line five times a second: tilt in degrees, a vibration figure in g, and the magnitude of the three raw gyroscope counts.

| Quantity | Board still and flat | During the test | Unit |
| --- | --- | --- | --- |
| Tilt X / Tilt Y | within a few degrees of 0 | past 100 while shaken, back to 0 when still | degrees |
| VIB | 0.07 to 0.08 | 0.25 to 0.8 while shaken, 1.020 at the peak | g, distance from 1 g |
| GYRO | 500 to 1000 | 12,000 to 33,000 | raw counts, magnitude of the three axes |

Notes on the numbers:

- VIB at rest is not zero. 0.07 to 0.08 is the sensor's own offset plus whatever the desk is doing, and it is the floor any tap threshold has to clear. A tap that does not push VIB past about 0.1 cannot be told apart from a still board.
- 1.020 is 2 g. The total acceleration reached twice gravity during the shake, which is what a hand shake should produce.
- GYRO at rest is 500 to 1000 raw counts, roughly 4 to 8 deg/s, and it is not rotation. Every cheap MPU6050 has a fixed offset on each axis. The sketch averages 200 samples at startup with the board still, prints the offset, and subtracts it from every reading after that. Day 4 has to threshold the corrected value; an uncorrected gyro never sits still.
- Tilt is accelerometer-only, so it is only meaningful on a still board. While the board was being shaken the sketch printed TILT_X 140.4, an angle nothing physical produced. Day 4 should not raise a tilt alarm during a vibration event.

## How the sketch uses these numbers

Each channel is mapped linearly from its dry count to its wet count and reported as a percentage, clamped at both ends. The constants live at the top of `firmware/day2_analog_sensors/day2_analog_sensors.ino` and are named `SOIL_A_DRY` and so on.

A percentage here means "how far from dry towards wet", not soil water content in any physical unit. Two points do not give a real moisture curve, and the resistive probes drift as they corrode. It is a usable relative reading and nothing more.

One consequence of the clamp: a soil channel that has lost its probe reads 0, which is past the wet end, so it reports 100% and looks like wet soil. The percentage alone cannot tell a very wet probe from a disconnected one. The Day 4 state machine needs to treat a pinned reading as a fault, the same way the LDR's stuck-at-0 is being treated here.

The MPU6050 sketch maps nothing to a percentage. It converts raw counts to g and to degrees at fixed full-scale ranges, and it treats the gyroscope's resting offset as a measured constant rather than as a property of the sensor. The two numbers Day 4 needs from session 2 are the VIB floor, about 0.08, and the fact that the gyro reading is only usable after its bias has been removed.

## Open: the LDR on GPIO 32

Reads 0 with the LDR fitted, 0 with it covered, and 0 with the pin empty. Pulling the LDR off the pin changes the reading, so GPIO 32 itself is not shorted. The fault is on the LDR side: two legs on the same point, a dead part, or a leg not actually making contact.

The separating test is a 220 ohm resistor across GPIO 32 and GND. Against the internal pull-up of roughly 45 k it should read in the low tens, not 0. If 220 ohm gives a real number and the LDR gives 0, the LDR is under 220 ohms and is shorted or dead.

Parked rather than dropped. Light level is the least important channel here, and the pin is set up in the sketch with reporting switched off.

## Open: the base's supply jumper

The expansion base has a 5V / 3.3V selection jumper. Its position was never confirmed by eye, and the sensor modules are being fed from the 3V3 rail either way. Treat the base's output voltage as unconfirmed until the jumper has actually been looked at. Feeding 5 V into a sensor module that expects 3.3 V, or into a GPIO, is how pins die.

## Next

- Re-measure the rain channel dry, on a dry board, with the sensor confirmed wired.
- Settle the LDR with the 220 ohm test, or leave it parked.
- Day 4 thresholds get set from the rows above, with the raw count each threshold was chosen from written down beside it. The vibration threshold has to clear the 0.08 resting floor, and the gyro threshold belongs on the bias-corrected figure.
- Re-run the gyro bias measurement whenever the board moves to a different surface or a different supply, since the offset is not a constant.
