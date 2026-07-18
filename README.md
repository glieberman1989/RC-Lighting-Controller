# RC Lighting Controller

An Arduino-based landing-light controller for an RC aircraft. The controller
reads a standard PWM signal from an RC receiver and switches a pair of port and
starboard lights between off, alternating flash, and solid-on modes.

The sketch was written for an
[Adafruit Pro Trinket 5V](https://learn.adafruit.com/introducing-pro-trinket/pinouts)
and is used for a Carbon Cub lighting installation.

## Features

- Three lighting modes controlled from an RC transmitter
- Interrupt-based receiver pulse measurement
- Alternating port and starboard flash pattern
- Non-blocking flash timing using `millis()`
- Basic serial output for setup and troubleshooting
- Validation of incoming pulse widths from 900 to 2200 µs

## Operating modes

The selected mode depends on the PWM pulse width received on the control input.

| Receiver pulse width | Mode | Light behavior |
| --- | --- | --- |
| 1001–1449 µs | Off | Both lights off |
| 1501–1699 µs | Flashing | Port and starboard alternate every second |
| 1751–2099 µs | Solid | Both lights on |

Pulse widths outside these ranges do not select a new mode. The outputs
therefore remain in their previous state until a valid mode range is received.

## Hardware

- Adafruit Pro Trinket 5V
- RC receiver with a spare PWM channel
- Two suitable aircraft lights or LED circuits
- Appropriate switching hardware for the lights
- A regulated power source suitable for the controller and lights

> **Important:** Do not power high-current lights directly from the
> microcontroller pins. Use correctly rated MOSFETs or driver circuits, include
> any required current-limiting components, and connect the controller and RC
> receiver grounds together.

## Pin connections

| Pro Trinket pin | Connection | Purpose |
| --- | --- | --- |
| 3 | RC receiver signal | PWM control input / interrupt |
| 4 | Port light driver | Port light output |
| 8 | Starboard light driver | Starboard light output |
| GND | Receiver and driver ground | Common electrical ground |

The source comments also identify possible Arduino Uno assignments: pin 2 for
the receiver interrupt input, pin 8 for the port output, and pin 9 for the
starboard output. Update the pin definitions before using that board.

## Wiring overview

```text
RC receiver signal  ─────────────> Pro Trinket pin 3
RC receiver ground  ─────────────> Pro Trinket GND

Pro Trinket pin 4   ─────────────> Port light driver input
Pro Trinket pin 8   ─────────────> Starboard light driver input
Pro Trinket GND     ─────────────> Light-driver ground
```

Wire the lights and their power supply according to the requirements of the
selected driver circuit. Verify voltage, current, polarity, and grounding
before connecting power.

## Installation

1. Install the Arduino IDE and the board support needed for the Adafruit Pro
   Trinket 5V.
2. Open `CarbonCub_LandingLights_control.ino`.
3. Select the correct board, processor, and programmer settings.
4. Compile and upload the sketch.
5. Connect the receiver signal and light-driver inputs using the pin table
   above.
6. Assign the receiver channel to a three-position switch on the transmitter.
7. Confirm each mode with the aircraft safely restrained and the propulsion
   system disabled.

No third-party Arduino libraries are required.

## Transmitter setup

Configure the selected transmitter channel so its three positions produce pulse
widths inside the supported ranges:

- Low: approximately 1200 µs for **off**
- Middle: approximately 1600 µs for **flashing**
- High: approximately 1900 µs for **solid**

Use the transmitter's endpoint or travel adjustment if a switch position falls
into one of the gaps between valid ranges.

## Serial diagnostics

The sketch opens a serial connection at `9600` baud and reports the measured
pulse width and active mode. Serial output is useful while configuring channel
endpoints and confirming the receiver signal.

## How it works

An interrupt runs whenever the receiver input changes state. The rising edge
records the start time, and the falling edge calculates the pulse width. The
main loop safely copies that measurement and selects the corresponding lighting
mode.

In flashing mode, the controller alternates the two outputs once per second
without pausing receiver pulse measurement.

## Source

The controller firmware is contained in
[`CarbonCub_LandingLights_control.ino`](CarbonCub_LandingLights_control.ino).
