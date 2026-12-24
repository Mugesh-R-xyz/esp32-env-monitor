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

## How the sketch uses these numbers

Each channel is mapped linearly from its dry count to its wet count and reported as a percentage, clamped at both ends. The constants live at the top of `firmware/day2_analog_sensors/day2_analog_sensors.ino` and are named `SOIL_A_DRY` and so on.

A percentage here means "how far from dry towards wet", not soil water content in any physical unit. Two points do not give a real moisture curve, and the resistive probes drift as they corrode. It is a usable relative reading and nothing more.

One consequence of the clamp: a soil channel that has lost its probe reads 0, which is past the wet end, so it reports 100% and looks like wet soil. The percentage alone cannot tell a very wet probe from a disconnected one. The Day 4 state machine needs to treat a pinned reading as a fault, the same way the LDR's stuck-at-0 is being treated here.

## Open: the LDR on GPIO 32

Reads 0 with the LDR fitted, 0 with it covered, and 0 with the pin empty. Pulling the LDR off the pin changes the reading, so GPIO 32 itself is not shorted. The fault is on the LDR side: two legs on the same point, a dead part, or a leg not actually making contact.

The separating test is a 220 ohm resistor across GPIO 32 and GND. Against the internal pull-up of roughly 45 k it should read in the low tens, not 0. If 220 ohm gives a real number and the LDR gives 0, the LDR is under 220 ohms and is shorted or dead.

Parked rather than dropped. Light level is the least important channel here, and the pin is set up in the sketch with reporting switched off.

## Open: the base's supply jumper

The expansion base has a 5V / 3.3V selection jumper. Its position was never confirmed by eye, and the sensor modules are being fed from the 3V3 rail either way. Treat the base's output voltage as unconfirmed until the jumper has actually been looked at. Feeding 5 V into a sensor module that expects 3.3 V, or into a GPIO, is how pins die.

## Next

- Re-measure the rain channel dry, on a dry board, with the sensor confirmed wired.
- Settle the LDR with the 220 ohm test, or leave it parked and move to Day 3.
- Day 4 thresholds get set from the rows above, with the raw count each threshold was chosen from written down beside it.
