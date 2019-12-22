# Water Tank — Smart Level Controller

An Arduino-based automatic water tank monitoring and pump control system. An
ultrasonic sensor measures the water level without any contact, a 16x2 I2C LCD
shows the live status, and a relay drives the pump automatically (with a manual
override). The empty-tank calibration is stored in EEPROM so it survives power
loss.

## Features

- **Contactless level sensing** with an HC-SR04 ultrasonic module.
- **Live 0–100 % readout** on a 16x2 I2C LCD.
- **Automatic pump control with hysteresis** — starts at ≤ 30 %, stops at ≥ 99 %
  so the pump never chatters near a threshold.
- **Manual override mode** — toggle the pump by hand with a single button.
- **One-touch field calibration** saved to **EEPROM** (persists across reboots).
- **Fail-safe sensing** — an ultrasonic timeout is treated as an empty tank
  instead of a false reading.

## How it works

The sensor sits at the top of the tank and measures the air gap to the water
surface. A short gap means a full tank, a large gap means an empty tank:

```
fill % = (emptyDistance − measuredDistance) / emptyDistance × 100
```

`emptyDistance` is set once during calibration and remembered in EEPROM.

## Protocols & interfaces used

| Protocol / interface | Where | Purpose |
|----------------------|-------|---------|
| **I²C (TWI)** | `Wire.h`, `LiquidCrystal_I2C` | Arduino ↔ LCD over SDA/SCL (2 wires) |
| **Ultrasonic time-of-flight** | `pulseIn()` on TRIG/ECHO | Distance measurement |
| **EEPROM (non-volatile storage)** | `EEPROM.read/update` | Persist calibration |
| **Digital GPIO** | buttons + relay | Mode/calibrate input, pump switching |

## Hardware / Bill of Materials

| # | Component | Qty |
|---|-----------|-----|
| 1 | Arduino Uno / Nano (ATmega328P) | 1 |
| 2 | HC-SR04 ultrasonic sensor | 1 |
| 3 | 16x2 I2C LCD (PCF8574 backpack, addr 0x27) | 1 |
| 4 | Single-channel relay module (5 V) | 1 |
| 5 | Push button (Set / calibrate) | 1 |
| 6 | Toggle switch (AUTO / MANUAL) | 1 |
| 7 | Water pump + isolated supply | 1 |
| 8 | Jumper wires, breadboard | — |

See [`docs/circuit-diagram.md`](docs/circuit-diagram.md) for full wiring.

## Repository layout

```
Water-Tank/
├── src/
│   └── WaterTank.ino            # main firmware
├── lib/
│   └── LiquidCrystal_I2C/       # I2C LCD driver (dependency)
├── docs/
│   ├── circuit-diagram.md       # wiring table + schematic
│   └── flowchart.md             # working flow chart
├── LICENSE
└── README.md
```

## Getting started

1. Install the **Arduino IDE**.
2. Copy the `lib/LiquidCrystal_I2C` folder into your Arduino `libraries`
   directory (or install "LiquidCrystal I2C" from the Library Manager).
3. Open `src/WaterTank.ino`.
4. Wire the board per [`docs/circuit-diagram.md`](docs/circuit-diagram.md).
5. Select your board/port and upload.

## Calibration & use

1. Set the mode switch to **AUTO**.
2. With the tank **empty**, press the **Set** button once — the current air-gap
   distance is stored as the empty reference (in EEPROM).
3. In **AUTO** the pump runs automatically using that reference.
4. Flip the switch to **MANUAL** to control the pump directly with the button.

## Pin map

| Function | Pin |
|----------|-----|
| Ultrasonic TRIG | D2 |
| Ultrasonic ECHO | D3 |
| Set / calibrate button | D10 |
| Mode switch (HIGH=AUTO) | D11 |
| Relay (active LOW) | D13 |
| LCD SDA / SCL | A4 / A5 |

## License

Released under the [MIT License](LICENSE). The bundled `LiquidCrystal_I2C`
library is based on work by DFRobot and retains its original license.
