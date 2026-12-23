# Feasibility analysis

**Verdict:** the project is buildable with the parts on hand. No purchase is required to reach a working demo. Three compromises are recorded below and one item (a breadboard) would make assembly much easier, but none of them blocks the build.

## Inventory check

| Part | Interface | Operating voltage | Verdict |
| --- | --- | --- | --- |
| ESP32-WROOM-32 dev board | 3.3 V GPIO, 5 V USB input | 3.3 V logic | Works. ADC2 is unusable once Wi-Fi starts, see `gpio-map.md` |
| ESP32 expansion base | passive breakout, no chip | 5 V or 3.3 V in | Works as a mount. It is not a second controller |
| Soil moisture sensor x2 | analog out, plus a comparator on the module | 3.3 V | Works. Resistive probes corrode if left powered in wet soil |
| Rain sensor module | analog AO, digital DO | 3.3 V | Works |
| MQ-2 module | analog A0, digital D0 | heater draws roughly 150 mA at 5 V | Works, with the voltage compromise below |
| MPU6050 | I2C, address 0x68 | 3.3 V (the module has its own regulator and level shifting) | Works |
| Bare 2-pin LDR | resistive | n/a | Works with the internal pull-up below |
| Passive buzzer | needs a square wave, `tone()` | 3.3 V | Works |
| Green LED, red LED, 2 x 220 ohm | digital out | 3.3 V | Works, about 6 mA per LED |
| nRF24L01, one module only | SPI | 3.3 V | Cannot form a link alone. Parked |
| RC522, keypad, key switch, metal detector, RFID cards | various | 3.3 V | Out of scope for this project, kept for later |
| Humidifier modules, pan-tilt brackets | need a driver, need servos | n/a | Out of scope, incomplete as hardware |

## The three compromises

### 1. The bare LDR needs a divider, and the ESP32 supplies it

An LDR is a resistor, so it has to be one half of a voltage divider before an ADC can read it. There is no 10 k resistor in the box, so the divider uses the ESP32's internal pull-up, which is roughly 45 k.

Wiring: bare LDR between **GPIO 32** and **GND**, pin mode `INPUT_PULLUP`. Light falls on the LDR, its resistance drops, and the ADC reading drops with it. The reading is nonlinear and temperature sensitive, so it is good for a bright / dark threshold and not for lux.

This has to be GPIO 32 or 33. GPIO 34, 35, 36 and 39 are input-only and have no internal pull-ups at all, so the divider would not exist there.

### 2. The MQ-2 runs at 3.3 V, and that costs sensitivity

At 5 V the MQ-2 analog output can reach about 4.5 V. Feeding that into a 3.3 V pin damages the pin, and there is no resistor pair in the box to build a divider.

The choice made for now is to run the module from 3.3 V. The heater runs cooler than designed, so the sensor is less sensitive and slower to respond, and the output is not a calibrated ppm figure. That is written into the project documentation as a stated limitation rather than hidden.

A proper fix later needs two resistors for a divider (or a level shifter) and 5 V from VIN. At 5 V the heater also pulls about 150 mA, which is most of a laptop USB port's spare capacity.

### 3. The nRF24L01 is parked

One module cannot make a link. Two are needed, one transmitter and one receiver, plus a 10 uF capacitor across the module's supply pins because these boards brown out on current spikes. Wi-Fi covers the dashboard requirement, so the wireless extension is out of scope until a second module exists.

## Assembly without a breadboard

The parts list has male-to-female jumpers and no breadboard, and a 38-pin ESP32 is 25.4 mm wide, so it does not straddle a standard breadboard's centre channel anyway.

Practical approach, in this order:

1. Solder the 220 ohm resistor to the LED anode leg, so each LED becomes one rigid piece with a free leg at each end.
2. Bridge from the ESP32 pin with a jumper.
3. Twist and test the circuit before soldering anything meant to be permanent.
4. Never solder a module in place before its stage has been tested.

## Risks worth tracking

| Risk | Effect | Mitigation |
| --- | --- | --- |
| MQ-2 at 3.3 V | Under-temperature heater, low and slow readings | Trend only, documented limitation, divider later |
| LDR on internal pull-up | Nonlinear, drifts with temperature | Threshold use only, calibrate the threshold on the day |
| ADC noise on the ESP32 | Jittery readings | Average several samples, keep analog wires short, avoid Wi-Fi transmit bursts while sampling |
| Two 5 V sources at once | Regulators fight, board resets in a loop | One source only, never USB into the base and the board together |
| Resistive soil probes | Corrosion and drift within days | Power the probe only while sampling, dry the probes after use |
| USB port current | Brownout with Wi-Fi peaks plus a 5 V MQ-2 heater | Single supply, powered hub or the 3.3 V adapter module later |

## What would still need buying, none of it blocking

- A breadboard and male-to-male jumpers. The only genuinely missing item.
- A resistor assortment: 10 k for a proper LDR divider, two matched resistors for an MQ-2 divider.
- A 10 uF capacitor if the nRF24L01 is ever revived.
