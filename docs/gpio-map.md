# GPIO map

The pin map is forced by one ESP32 constraint, so the reasoning comes first.

## The constraint: ADC2 stops working when Wi-Fi starts

The classic ESP32 has two analog-to-digital converters. ADC1 is on GPIO 32, 33, 34, 35, 36 and 39. ADC2 is on GPIO 0, 2, 4, 12, 13, 14, 15, 25, 26 and 27.

ADC2 is shared with the Wi-Fi radio. Once Wi-Fi is running, ADC2 readings return garbage or fail outright. This project needs Wi-Fi for the dashboard and has five analog sensors, so every analog input has to come from ADC1.

ADC1 gives exactly six pins, which fits five sensors with one to spare:

| Sensor | GPIO |
| --- | --- |
| LDR | 32 |
| Soil A | 33 |
| Soil B | 34 |
| Rain | 35 |
| MQ-2 A0 | 36 |
| Spare | 39 |

That is the whole analog budget. Nothing else in the project may take an ADC1 pin.

## Pins that cannot be used

| Pins | Reason |
| --- | --- |
| GPIO 6 to 11 | Connected to the SPI flash chip. Using them stops the board booting |
| GPIO 0, 2, 5, 12, 15 | Strapping pins. Their level at reset selects the boot mode, so a sensor pulling one of them changes how the board starts |
| GPIO 34, 35, 36, 39 | Input only. No output, no internal pull-up, no internal pull-down. Fine for analog inputs, useless for an LED or a pull-up divider |
| GPIO 1, 3 | UART0 TX and RX, used by the USB serial link and the Serial Monitor |
| GPIO 16, 17 | Not available on boards with PSRAM, and needed by some modules. Left free |
| GPIO 20 | Does not exist on the classic ESP32 module |

## Full allocation

| Function | GPIO | Direction | Reasoning |
| --- | --- | --- | --- |
| Green LED | 25 | digital out | Free digital pin, driven through 220 ohm |
| Red LED | 26 | digital out | Free digital pin, driven through 220 ohm |
| Buzzer | 27 | digital out, `tone()` | Free digital pin with PWM capability. Passive buzzer needs a square wave, not a DC level |
| LDR | 32 | analog in, `INPUT_PULLUP` | ADC1, and one of only two ADC1 pins with an internal pull-up, which replaces the missing divider resistor |
| Soil A | 33 | analog in | ADC1, has a pull-up if the sensor type ever needs one |
| Soil B | 34 | analog in | ADC1, input only is fine for a sensor output |
| Rain | 35 | analog in | ADC1, input only is fine |
| MQ-2 A0 | 36 | analog in | ADC1, input only is fine. The module's own comparator drives its D0 pin, which is not used |
| Spare | 39 | analog in | ADC1, kept free for a calibration or a sixth sensor |
| MPU6050 SDA | 21 | I2C | Default ESP32 I2C data pin, 3.3 V. Answered at 0x68 on the I2C scan |
| MPU6050 SCL | 22 | I2C | Default ESP32 I2C clock pin. Both are on the edge of the base opposite the analog pins |
| SPI SCK | 18 | SPI clock | VSPI clock, shared by RC522 and nRF24L01 when they are added |
| SPI MISO | 19 | SPI data in | VSPI MISO, shared |
| SPI MOSI | 23 | SPI data out | VSPI MOSI, shared |
| RC522 CS | not assigned | digital out | Assigned in the RFID stage, away from boot and flash pins |
| RC522 RST | not assigned | digital out | Same |
| nRF24L01 CS | not assigned | digital out | Parked with the module |

Two devices on one SPI bus is normal: SCK, MISO and MOSI are shared, and each device gets its own chip-select line. Only one chip select is active at a time.

## Labels versus numbers

The 30-pin and 38-pin boards print different labels next to the same physical pins. On many 38-pin clones the label "D25" is not GPIO 25, and "D4" is not necessarily GPIO 4 in the way the silkscreen suggests.

Rule for this project: **always wire by GPIO number**, checked against the pinout for the exact board in hand, never by the letter or digit printed on the header. When a new module is added, the GPIO number goes into this table first and the wire follows the table.

### The expansion base's own labels

The purple base carries its own silkscreen, and it does not run in numerical order. The right edge reads, top to bottom:

```
5V  CMD  SD3  SD2  P13  P12  P14  P27  P26  P25  P33  P32  P35  P34  SVN  SVP  EN
```

Two things in that line cost time on Day 2 and are worth knowing before wiring again:

- The four analog pins sit next to each other but out of numerical order. Going down the edge you meet **P33, then P32, then P35, then P34**. The soil probe that belongs on GPIO 34 is the fourth of the four, not the second.
- **SVN and SVP are GPIO 39 and GPIO 36**, the last two ADC1 pins. They are not a separate numbering scheme and they are not spare pins; they are the spare analog channel and the MQ-2 channel in the table above.
- **P21 and P22 are not in that run at all.** The I2C pair is on the opposite edge of the base, so it has to be found by label over there rather than by counting down from the analog pins. P27, P26 and P25 are in the right-edge run and are the LED and buzzer pins.

Nothing on the base is a second controller. It is a passive breakout with several rows of sockets per side, so it can take two board widths. Only one row lines up with the board's pins; the others are dead air, which means a pin can look fully seated while touching nothing. Seat the board firmly in one row and read the labels next to it.

## Electrical notes

- Every GPIO is 3.3 V logic and is not 5 V tolerant. A 5 V signal on a GPIO damages the pin, sometimes the chip.
- A GPIO can source or sink about 40 mA absolute maximum, and the whole chip has a lower combined limit. The 220 ohm LED resistors keep each LED at about 6 mA.
- Sensor modules powered from the 3V3 pin share that regulator's budget. The MQ-2 heater is the one module that cannot live there.
- Take a module's supply from the base's dedicated **3V3** pin, in the small three-pin header next to 5V and GND. That pin is 3.3 V whatever the supply jumper does. The red rail's voltage depends on a jumper position nobody has confirmed by eye, so it is not a supply to hang a sensor on.
- One 5 V source at a time. USB into the expansion base while the dev board's own USB port is also connected puts two regulators on the same rail.
