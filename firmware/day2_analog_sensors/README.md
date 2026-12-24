# Day 2: light, soil and rain

The analog stage. Four channels on the ESP32's ADC1: two soil probes, the rain board and the LDR. Three of the four came up and were measured. The fourth, the LDR, is parked as an open item.

## Wiring

| Part | Connection |
| --- | --- |
| Soil A | module signal to GPIO 33, VCC to 3V3, GND to GND |
| Soil B | module signal to GPIO 34, VCC to 3V3, GND to GND |
| Rain | module AO to GPIO 35, VCC to 3V3, GND to GND |
| LDR | one leg to GPIO 32, other leg to GND. `INPUT_PULLUP` supplies the other half of the divider |

All four are ADC1 pins, which is the only converter that keeps working once Wi-Fi starts. The reasoning is in `docs/gpio-map.md`.

Soil B, Rain and the LDR sit on GPIO 34, 35 and 32. On the expansion base those three are next to each other on the right edge but in the order P33, P32, P35, P34, so the socket you want is not the one the sequence suggests. Check the label next to the socket, not its position.

## Measured readings

Taken on the 38-pin board sitting in the expansion base, on 24 Dec 2026, with the module outputs on 3.3 V.

| Channel | GPIO | Dry | Wet | Direction |
| --- | --- | --- | --- | --- |
| Soil A | 33 | 4035 | 2705 | falls when wet |
| Soil B | 34 | 4095 | 2465 | falls when wet |
| Rain | 35 | about 1550 | about 3950 | rises when wet |
| LDR | 32 | 0 | 0 | no response at all |

Soil A and Soil B do not share numbers. Two probes of the same type never do, which is why each channel carries its own pair of constants in the sketch.

Rain running the opposite way to soil is normal for that module: its output climbs as the board gets wet. Note the direction now, so Day 4 does not end up with an inverted threshold.

The dry figure for the rain channel is the weakest number in the table. It was recorded in the run before the sensors were confirmed wired, so re-check it on a dry board before trusting the percentage it produces.

## The LDR, parked

GPIO 32 reads 0 in every condition: uncovered, covered with a hand, and with nothing plugged into the pin. The pin itself is healthy, because the reading changes when the LDR is pulled off it, which means something on the LDR side is holding the pin down.

Not yet ruled out: both LDR legs landed on the same point, a dead LDR, or a damaged leg. A 220 ohm resistor across GPIO 32 and GND is the test that separates them, since the internal pull-up should give a real number against 220 ohm.

It is parked, not dropped, and light is the least important channel in this project. The sketch leaves the pin set up with `REPORT_LDR = false`, so the channel is one constant away from coming back.

## What the sketch prints

One line a second:

    SOIL_A 4035 (0%)   SOIL_B 4095 (0%)   RAIN 1550 (0%)

Raw count first, then the percentage of the way from the dry reading to the wet reading. Each channel is the average of eight samples, because single readings jitter by 20 to 40 counts. The percentages are clamped to 0 and 100, so a probe in a glass of water pins at 100% rather than running past it. The clamp is worth knowing about: a soil probe that has fallen off reads 0, and 0 is past the wet end, so it reports 100% and looks like the best soil in the world. Day 4 has to treat a pinned reading as a fault, not as good news.

## Test

1. Upload with the board in the base, cable in the dev board's own USB port, board set to ESP32 Dev Module.
2. Open the Serial Monitor at 115200.
3. Cover the LDR with a hand. Nothing changes, because it is parked.
4. Push Soil A into a glass of water. The count falls towards 2705 and the percentage climbs towards 100.
5. Push Soil B into water. Same behaviour, different numbers.
6. Drip water across the rain board's traces. The count climbs towards 3950.
7. Take the stimulus away and watch the numbers come back. That is the exit criterion for this stage.

## Troubleshooting

| Symptom | Likely cause |
| --- | --- |
| A channel sits at exactly 4095 and never moves | The pin is not seeing the sensor output. Either the socket is empty or the wire is in a dead row of the base |
| A channel sits at exactly 0 and never moves | The pin is held at ground. On the LDR this was the actual fault. On a soil channel it shows as 100% wet, which is the wrong way round, so treat a pinned 0 as a fault rather than as wet soil |
| Two channels print identical numbers | Both wires are in the same rail, or one signal wire is in a ground socket |
| Numbers wander a few counts while nothing is happening | Normal ADC noise. The sketch averages it out |
| Numbers jump wildly | A signal wire is loose, or the module has no ground |
| Percentages stuck at 0 or 100 | The raw count is outside the dry and wet pair in the sketch, so re-measure that channel and update its constants |
