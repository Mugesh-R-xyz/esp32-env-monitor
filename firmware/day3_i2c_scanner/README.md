# Day 3: I2C scanner

One job: prove a device is on the bus before any code tries to talk to it. Two I2C devices sit in this project's plan, the MPU6050 now and the RC522 later, and both start with this sketch.

## Wiring

| Part | Connection |
| --- | --- |
| MPU6050 VCC | 3V3 on the base's dedicated 3.3 V pin |
| MPU6050 GND | GND |
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |

The scanner does not care which device is on the bus. Any I2C part with SDA on 21 and SCL on 22 shows up.

## What it prints

```
I2C scan
Found 0x68
---
```

`---` every three seconds, with one `Found 0x..` line per device that acknowledges its address. `Nothing found` instead means no device answered at all.

## Reading the result

- **0x68**: the MPU6050 with AD0 low, which is the address the Day 3 sketch expects.
- **0x69**: the same sensor with AD0 pulled high.
- **0x3C or 0x3D**: a small OLED display, if one is ever added. Not part of this project yet.
- **Several addresses at once**: more than one device on the bus, which is normal. Each keeps its own address.

## Why it is kept

Because the same three-second check answers the first question every time a module misbehaves: is the part there at all? A sensor that never answers cannot be a code bug, and knowing that saves an evening of editing the wrong file. It costs nothing to keep, and it is the first thing to flash on a fresh board.

## If it prints Nothing found

1. Power. Measure the module's VCC to GND. The supply is the base's 3V3 pin, not the red rail.
2. Ground. A module with no shared ground cannot pull the bus low.
3. SDA and SCL swapped. The cheapest mistake and the most common one.
4. The socket. The base has several rows, and a pin can look seated while touching nothing.
5. Pull-ups. The MPU6050 module carries its own, so nothing has to be added here. A bare sensor on the bus would need them.
