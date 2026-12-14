# 8-bit R-2R Ladder DAC (Arduino Uno, Tinkercad)

An 8-bit digital-to-analog converter built from an R-2R resistor ladder and driven by an Arduino Uno. It was built and tested in the Tinkercad Circuits simulator. The circuit follows the standard R-2R ladder design; I built it, ran the tests below and checked the results against theory.

![Circuit](circuit.png)

## How it works
- Arduino pins D2 (LSB, bit 0) to D9 (MSB, bit 7) drive the 8 inputs of the ladder.
- The ladder uses R = 10 kOhm and 2R = 20 kOhm resistors, so each bit contributes half as much as the bit above it.
- Output voltage: `Vout = Vref * code / 256`, with Vref = 5 V.
- Resolution: 5 V / 256 = about 19.5 mV per step.
- Maximum output is 255/256 of Vref, about 4.98 V, not a full 5 V.

## Files
- `r2r_dac.ino` - Arduino code. `RAMP = false` outputs one fixed code, `RAMP = true` sweeps 0 to 255 repeatedly.
- `circuit.png` - Tinkercad circuit
- `ramp.png` - oscilloscope trace of the ramp
- `code0.png`, `code64.png`, `code128.png`, `code192.png`, `code255.png` - multimeter readings for each fixed code

## Test 1: fixed codes (multimeter)

| Code | Expected (V) | Measured (V) |
|------|--------------|--------------|
| 0    | 0.00         | 0.00         |
| 64   | 1.25         | 1.25         |
| 128  | 2.50         | 2.50         |
| 192  | 3.75         | 3.74         |
| 255  | 4.98         | 4.98         |

The measured values match `Vout = 5 * code / 256`. Screenshots of each reading are in the files listed above.

## Test 2: ramp (oscilloscope)
With `RAMP = true` the output rises in a straight line from 0 V to about 5 V and resets to 0 V, repeating. The even rise shows the steps are uniform.

![Ramp output](ramp.png)

## Limitations and next steps
- Tested in simulation only, with ideal resistors. In real hardware, resistor tolerance (especially on the MSB) limits accuracy.
- The ladder has high output impedance, so a load pulls the voltage down. An op-amp buffer at the output would fix this; adding and testing it is the next step.

## Tools
Tinkercad Circuits, Arduino Uno R3
