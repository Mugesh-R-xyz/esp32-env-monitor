# Day 3: MPU6050 over I2C

The motion stage. One sensor on the I2C bus, read three ways: tilt from the accelerometer, vibration from how far the total acceleration sits from 1 g, and rotation rate from the gyroscope. Two sketches, because the first job was proving the sensor was on the bus at all.

## Wiring

| Part | Connection |
| --- | --- |
| MPU6050 VCC | the base's dedicated **3V3** pin, in the small header next to 5V and GND |
| MPU6050 GND | GND |
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| AD0, XDA, XCL, INT | not connected |

The module is a GY-521. AD0 is pulled to ground on the board, so the address is 0x68 and nothing has to be set.

### Which 3V3

The base has a 3V3 pin in a small three-pin header near the top, beside 5V and GND. That pin is 3.3 V whatever the supply jumper does, and it is what this module runs from. The red rail is a different thing: its voltage depends on a jumper position nobody has confirmed by eye, so it is not a supply to hang a sensor on. Never the pin marked 5V.

P21 and P22 are on the edge of the base opposite the analog pins, not in the right-edge run the soil and rain sensors came from. Find them by label.

### Why 3.3 V when the module would survive 5 V

A GY-521 carries its own 3.3 V regulator and level shifters, so it is the one part here that a 5 V mistake would not kill. It gets 3.3 V anyway: the rest of the design is 3.3 V, and there is no reason to build a habit around the single forgiving part on the board.

## Step 1: find it before talking to it

`firmware/day3_i2c_scanner/` walks every address on the bus and prints the ones that answer. Run it first, every time a new I2C part is added. A device that never answers is a wiring problem, and no amount of code fixes that.

What it printed here:

```
I2C scan
Found 0x68
---
```

0x68 is the MPU6050 with AD0 low. Anything else, or `Nothing found`, means stop and check the four wires.

## Step 2: the tilt and vibration sketch

`day3_mpu6050.ino` checks WHO_AM_I, wakes the sensor, measures the gyroscope's resting offset, then prints a line five times a second.

At startup:

```
WHO_AM_I 0x68
Hold the board still, measuring the gyro offset
GYRO_BIAS -412.3 118.6 233.0  counts, subtracted from every reading
Day 3: MPU6050
```

The board has to sit still for that second. Move it during the measurement and the offset is wrong for the whole run.

Then, five lines a second:

```
TILT_X 0.9  TILT_Y -4.1  VIB 0.076  GYRO 1057.70  GYRO_C 24.30
```

That is a line from the run on 24 Dec, with the `GYRO_C` column the committed sketch adds. The tilt, vibration and raw gyro figures are the measured ones; the corrected figure beside them is illustrative. See "the two gyro numbers" below.

## Measured baselines

| Quantity | Board still and flat | During the test | Unit |
| --- | --- | --- | --- |
| Tilt X / Tilt Y | within a few degrees of 0 | past 100 while shaken, back to 0 when still | degrees |
| VIB | 0.07 to 0.08 | 0.25 to 0.8 while shaken, 1.020 at the peak | g, distance from 1 g |
| GYRO | 500 to 1000 | 12,000 to 33,000 | raw counts, magnitude of the three axes |

1.020 is 2 g: the total acceleration reached twice gravity during the shake. The rest of the numbers, and what they are for, are in `docs/calibration.md`.

## The two gyro numbers

`GYRO` is the magnitude of the three raw gyroscope counts, which is the figure the resting 500 to 1000 was measured as. `GYRO_C` is the same thing after the startup offset has been subtracted.

The raw number is not rotation. A cheap MPU6050 sits at a few hundred counts per axis with the board completely still, and that offset never goes away. A vibration check built on the raw figure would read 500 to 1000 as movement and fire on a board sitting on a desk. Day 4 thresholds the corrected number.

## Test

1. Run the scanner. Expect `Found 0x68`.
2. Upload `day3_mpu6050.ino` with the board still on the desk, and open the Serial Monitor at 115200.
3. Confirm `WHO_AM_I 0x68` and that the bias line prints.
4. Tip the board slowly. TILT_X and TILT_Y follow it.
5. Hold it at a steep angle and keep it still. Tilt holds instead of drifting back to zero.
6. Tap the desk next to the board. VIB jumps past 0.2 and settles back to about 0.08.
7. Shake it properly. GYRO climbs into the tens of thousands and VIB goes past 0.5.
8. Put it down flat. Everything returns to the resting numbers.

## Troubleshooting

| Symptom | Likely cause |
| --- | --- |
| Scanner prints `Nothing found` | SDA and SCL swapped, no shared ground, or the module has no power. Check the 3V3 pin first |
| Scanner finds 0x69 instead of 0x68 | AD0 is tied high somewhere. Lift that connection, or expect the other address |
| Sketch prints `Not an MPU6050 at 0x68` and stops | Something answered at that address but its WHO_AM_I is not 0x68, so it is a different device on the bus |
| The same line repeats and nothing changes | An I2C wire has come loose. The scanner is the quick check |
| `GYRO_C` sits well away from zero with the board still | The board was moved during the startup measurement. Reset it with the board still |
| Tilt numbers jump wildly | The board is moving. Accelerometer-only tilt is meaningless in motion |
| VIB never drops to 0.08 on the desk | The module is not flat on something solid, or the desk itself is buzzing from a fan or a laptop |

## Carry into Day 4

- The VIB floor is about 0.08. A threshold has to clear 0.1 or the alarm fires on a still board.
- Threshold `GYRO_C`, not `GYRO`. The raw figure is dominated by the offset.
- Tilt is only valid on a still board. During the shake test it printed 140 degrees that no physical angle produced, so it must not raise an alarm while the board is vibrating.
- Re-measure the gyro offset if the board moves to a different surface or a different supply. It drifts.
