# Multi-Lane Traffic Light Controller

Two-lane traffic signal controller on Arduino UNO, built as a finite state machine and timed by the Timer1 hardware interrupt. Simulated in Wokwi.

## Hardware (simulated)
Arduino UNO, 6 LEDs (2 red, 2 yellow, 2 green), 6 x 220 ohm resistors

## Pin connections
| Lane A | Pin | Lane B | Pin |
|---|---|---|---|
| Red | D2 | Red | D5 |
| Yellow | D3 | Yellow | D6 |
| Green | D4 | Green | D7 |

## How it works
- **Timer1 (CTC mode, prescaler 1024, OCR1A = 15624)** fires an interrupt once per second (16 MHz / 1024 / 15625 = 1 Hz).
- The ISR only sets a flag. The main loop counts seconds and changes state, so it never blocks on `delay()`.
- **States:** A green (8 s) -> A yellow (3 s) -> B green (8 s) -> B yellow (3 s) -> repeat. The other lane is red in every state, so both lanes are never green together.

## Run it
Open the Wokwi project, replace `sketch.ino` with `TrafficLightController.ino` and `diagram.json` with the one in this folder, then press Start.

## Status
State sequence and timing checked with a PC simulation of the state machine. Wokwi run:

