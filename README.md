# M5NanoC6 PWM Controller

A PWM controller implementation for M5Stack NanoC6. Control fans or other devices via button operation or serial communication.

## Usage

### Button Operation

Pressing the button cycles through 5 duty cycle steps:

| Duty Cycle | Value (0-255) |
|------------|---------------|
| 0%         | 0             |
| 50%        | 128           |
| 63%        | 160           |
| 75%        | 192           |
| 100%       | 255           |

### Serial Communication

Send a duty cycle value (0-255) via serial port to set any arbitrary value.

```bash
echo "255" >! /dev/ttyACM0
```

## PWM Settings

- Frequency: 25kHz
- Resolution: 8bit (0-255)

## Pin Assignment

| Pin | Purpose | Type |
|-----|---------|------|
| G1  | Fan PWM output | Output |
| G2  | Fan RPM input | Input |
| G19 | EN (RGBPWR) | Output |
| G20 | WS2812 | Output |

## Dependencies

- [M5Unified](https://github.com/m5stack/M5Unified)
- [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel)
