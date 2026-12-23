# Board bring-up notes (Stage 1)

Notes from getting a board to talk to the laptop. Kept because the same symptoms come back on every fresh board and the same checks settle them.

## Which board

Two kinds of board are in the box:

- An older **30-pin** board (ZY-ESP32 module markings) that already appears as a COM port on the laptop. This is the one being used for bring-up.
- Several **38-pin** boards that have not yet produced a usable COM port.

The 30-pin board does not fit the purple expansion base, which is laid out for 38 pins. It runs from its own micro-USB cable, sitting on the desk.

A 38-pin ESP32 is 25.4 mm wide, so it does not straddle a standard breadboard's centre channel either. The expansion base is the correct mount for the 38-pin boards, and the base is a passive breakout, not a second controller.

## Power: one source only

The single most damaging mistake available here is feeding the base over USB while the dev board's own USB port is also connected. Two 5 V regulators end up on the same rail, they fight, and the board resets in a loop. The symptom looks like three or four LED blinks and then darkness.

Rule: one 5 V source at a time. For flashing that means the cable in the dev board's own port, with nothing feeding the base. The base can sit under the board unpowered.

## The LEDs on the board, and what they mean

- The **red** LED next to the USB end is the power indicator, wired to the 3.3 V rail. It does not blink, whatever sketch is loaded. Steady means the rail is up.
- A brief flicker at the instant of plugging in is the decoupling capacitors charging. That is normal.
- The LED a blink sketch drives is on **GPIO 2**, a separate small blue LED on these boards.
- Red LED flickering continuously instead of settling means the board is resetting in a loop, which points at the cable or the USB port not supplying enough current. The Serial Monitor at 115200 would show brownout messages repeating.

An LED is not proof that the chip is running. Boot text on the Serial Monitor at 115200 is.

## The COM port problem

Symptom: the port shows in Device Manager, then the board's LED behaviour changes and the port disappears.

Order of checks:

1. Watch Device Manager while gently lifting and lowering the cable at the plug. If the port comes and goes, the fault is the cable or the micro-USB socket on the board. The socket is the most common physical failure on these boards, and a stiff cable levers it off its pads.
2. Confirm the port is present with the board alone, cable in, nothing feeding the base.
3. Try a different cable, then a different USB port, before suspecting the board.

## Upload procedure

1. Tools > Board > ESP32 Dev Module, Tools > Port > the COM port.
2. Upload.
3. If it fails with a connect or timeout error: hold **BOOT**, tap **EN**, release **BOOT**, then upload again. Plenty of these clones do not auto-reset, so the upload fails while the port is perfectly healthy.

## Open at the time of writing

The old 30-pin board is the one being used. Whether a Day 1 sketch has uploaded successfully is not yet confirmed. The new 38-pin boards wait until there is a reason to need more than one.
