# Working Flow Chart

## Firmware operation

```mermaid
flowchart TD
    A([Power on]) --> B[Init I2C LCD, pins, relay OFF]
    B --> C[Read empty-tank calibration from EEPROM]
    C --> D{Valid value?}
    D -- No --> E[Use safe default depth limit]
    D -- Yes --> F[Keep stored value]
    E --> G
    F --> G[Enter main loop]

    G --> H[Trigger ultrasonic, measure air gap in cm]
    H --> I[Convert distance to fill level 0-100%]
    I --> J{Mode switch?}

    J -- AUTO --> K{Level <= 30%?}
    K -- Yes --> L[Pump ON]
    K -- No --> M{Level >= 99%?}
    M -- Yes --> N[Pump OFF]
    M -- No --> O[Keep pump state]

    J -- MANUAL --> P[Pump follows button toggle only]

    L --> Q[Read Set button]
    N --> Q
    O --> Q
    P --> Q

    Q --> R{Button pressed\nedge?}
    R -- AUTO --> S[Save current distance\nas empty ref to EEPROM]
    R -- MANUAL --> T[Toggle pump]
    R -- No --> U[Skip]

    S --> V[Drive relay + refresh LCD]
    T --> V
    U --> V
    V --> W[Wait ~400 ms]
    W --> G
```

## Level-to-pump decision (hysteresis)

```mermaid
stateDiagram-v2
    [*] --> PumpOff
    PumpOff --> PumpOn: level <= 30% (AUTO)\nor manual toggle
    PumpOn --> PumpOff: level >= 99% (AUTO)\nor manual toggle
```

The gap between the 30 % start point and the 99 % stop point is the
**hysteresis band** — it stops the pump from rapidly switching on and off
when the water sits near a single threshold.
