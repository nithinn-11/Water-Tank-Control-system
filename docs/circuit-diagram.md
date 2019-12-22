# Circuit Diagram

## Wiring table

| Module | Module pin | Arduino Uno pin | Notes |
|--------|-----------|-----------------|-------|
| HC-SR04 ultrasonic | VCC | 5V | 5 V supply |
| HC-SR04 ultrasonic | TRIG | D2 | trigger output |
| HC-SR04 ultrasonic | ECHO | D3 | echo input |
| HC-SR04 ultrasonic | GND | GND | common ground |
| I2C LCD (PCF8574) | VCC | 5V | 5 V supply |
| I2C LCD (PCF8574) | GND | GND | common ground |
| I2C LCD (PCF8574) | SDA | A4 | I2C data |
| I2C LCD (PCF8574) | SCL | A5 | I2C clock |
| Set/Calibrate button | leg 1 | D10 | other leg to GND (uses internal pull-up) |
| Mode switch | leg 1 | D11 | other leg to GND (HIGH = AUTO, LOW = MANUAL) |
| Relay module | IN | D13 | active LOW |
| Relay module | VCC | 5V | |
| Relay module | GND | GND | |
| Water pump | via relay COM/NO | external supply | isolated from Arduino |

## Schematic (ASCII)

```
                      +-----------------------------+
                      |        Arduino Uno          |
                      |                             |
   HC-SR04            |                             |         I2C 16x2 LCD
 +---------+          |                             |        +-----------+
 | VCC  o--+---- 5V --| 5V                      A4 |--- SDA -| SDA       |
 | TRIG o--+--------- | D2                      A5 |--- SCL -| SCL       |
 | ECHO o--+--------- | D3                      5V |--- VCC -| VCC       |
 | GND  o--+---- GND -| GND                    GND |--- GND -| GND       |
 +---------+          |                             |        +-----------+
                      |                             |
   Set button         |                             |     Relay module
 GND --[ /  ]-------- | D10                     D13 |----- IN --+-------+
                      |                             |           | RELAY |--> PUMP
   Mode switch        |                             |    5V --- VCC     |    (external
 GND --[ /  ]-------- | D11                     GND |--- GND -- GND     |     supply)
                      |                             |           +-------+
                      +-----------------------------+
```

## Signal-flow view (rendered on GitHub)

```mermaid
flowchart LR
    US[HC-SR04\nUltrasonic] -- TRIG/ECHO\nD2/D3 --> MCU
    BTN[Set button\nD10] --> MCU
    SW[Mode switch\nD11] --> MCU
    MCU[Arduino Uno\nATmega328P]
    MCU -- I2C\nSDA/SCL --> LCD[16x2 LCD]
    MCU -- D13 --> RLY[Relay]
    RLY --> PUMP[(Water Pump)]
```

> The pump and its supply are switched only through the relay contacts so
> mains/high-current wiring never touches the Arduino.
