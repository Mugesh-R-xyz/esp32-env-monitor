# Day 1: LEDs and passive buzzer

The first stage of the build. No sensors, no Wi-Fi. The only goal is to prove that the toolchain, the upload path and the output pins all work.

## Wiring

| Part | Connection |
| --- | --- |
| Green LED | GPIO 25, then 220 ohm, then anode (long leg). Cathode (short leg) to GND |
| Red LED | GPIO 26, then 220 ohm, then anode (long leg). Cathode (short leg) to GND |
| Passive buzzer | GPIO 27 to the positive leg, other leg to GND |

The resistor goes on the GPIO side, not the ground side. Electrically identical, but it still limits the current if the LED leg is shorted to ground.

## Why 220 ohm

The LED drops about 2 V. The GPIO supplies 3.3 V.

    (3.3 V - 2.0 V) / 220 ohm = about 6 mA

Bright enough to see indoors, and well under the roughly 40 mA a GPIO can deliver.

## Without a breadboard

Solder each 220 ohm resistor to its LED anode leg first. That turns each LED into one rigid piece with a free leg at each end, which can be bridged to the ESP32 header with a jumper. Twist and test before soldering anything meant to be permanent.

## Test

1. Upload the sketch with the board set to ESP32 Dev Module.
2. Open the Serial Monitor at 115200.
3. Expect the sequence to repeat: `NORMAL`, then `WARNING`, then `FAULT`.

Expected behaviour: green for two seconds, red for two seconds, a half-second 2 kHz beep with the red LED, then a short dark gap before it starts again.

## Troubleshooting

| Symptom | Likely cause |
| --- | --- |
| Buzzer clicks once and stays silent | Active buzzer, not passive. It needs a DC level rather than a square wave, so the sketch changes |
| Nothing lights | LED polarity. Long leg is the anode, short leg the cathode |
| One LED dead, other fine | A solder joint sitting on insulation instead of copper, or a resistor leg not actually in the header |
| Serial Monitor prints nothing | Wrong baud rate, or the wrong COM port |
| Upload fails with a connect error | Hold BOOT, tap EN, release BOOT, upload again |
| Board resets in a loop during upload | Power. Unplug the expansion base's supply and run from the dev board's own USB only |
