# Automatic Temperature-Controlled Fan

An Arduino Uno project that reads room temperature from a TMP36 analog temperature sensor and controls a DC fan with PWM. The fan switches on at **30°C**, switches off at **28°C**, and varies its PWM command as temperature rises while the fan is running.

> **Portfolio note:** The wiring diagram in this repository is the diagram supplied for this project. The source code is based on the uploaded `main.cpp`; `#include <Arduino.h>` has been added because this project uses a PlatformIO `.cpp` source file.

## Features

- Reads the TMP36 sensor through analog input `A0`.
- Converts the 10-bit ADC reading to voltage using a nominal 5 V reference, then converts voltage to temperature using the TMP36 formula.
- Uses 2°C hysteresis: fan ON at or above 30°C; fan OFF at or below 28°C; between those thresholds, the previous fan state is retained.
- Outputs PWM on Arduino Uno pin `D10` (PWM command from 100 to 255 while running; 0 while stopped).
- Prints temperature, fan state, and PWM command to the Serial Monitor at 9600 baud once per second.

## Hardware

| Component | Role | Connection used by the code |
|---|---|---|
| Arduino Uno | Controller | 5 V logic and ADC reference assumed by the conversion |
| TMP36 analog temperature sensor | Temperature measurement | `VOUT` to `A0`; power and ground to the appropriate rails |
| DC fan / motor | Air movement | Driven through a suitable transistor or MOSFET driver controlled by `D10` |
| Breadboard and jumper wires | Prototyping | As shown in `docs/wiring-diagram.png` |
| Driver components | Motor switching and protection | Select for the fan's voltage and current; see safety note below |

### Pin map

| Arduino Uno pin | Signal | Purpose |
|---|---|---|
| `A0` | TMP36 `VOUT` | Analog temperature input |
| `D10` | Fan driver control | PWM fan-speed command |
| `5V` | Sensor supply / breadboard supply | As appropriate for the sensor and driver circuit |
| `GND` | Common ground | Sensor and driver reference |

### Important motor-driver note

Do **not** connect a DC fan or motor directly to an Arduino I/O pin. `D10` is a control signal, not a motor power output. Use a correctly rated logic-level MOSFET or transistor driver, an appropriate fan power supply, and a common ground with the Arduino. For a brushed DC motor, fit a flyback diode across the motor; follow the driver and fan datasheets. Check that the diagram's driver, base/gate resistor, diode, supply polarity, and current ratings are correct for the actual components before powering the circuit. The supplied diagram is a visual reference and does not identify every component value or rating.

## Control logic

1. Read `A0` with `analogRead()` (0–1023).
2. Calculate voltage as `ADC × 5.0 / 1023.0`.
3. Convert TMP36 output voltage to Celsius: `(voltage − 0.5) × 100`.
4. Set the fan state ON when temperature is `>= 30.0°C`.
5. Set the fan state OFF when temperature is `<= 28.0°C`.
6. While ON, map the temperature range 30–40°C to PWM 100–255. Values are constrained to that range. While OFF, PWM is 0.
7. Print the current reading and command to Serial Monitor, then wait one second.

The hysteresis band prevents rapid switching around a single threshold. Once the fan has started, it remains logically ON while the temperature is between 28°C and 30°C; it stops only when the temperature reaches 28°C or lower.

## Repository structure

```text
Automatic-Temperature-Controlled-Fan/
├── README.md
├── libraries.txt
├── platformio.ini
├── .gitignore
├── src/
│   └── main.cpp
├── docs/
│   ├── wiring-diagram.png
│   ├── system-architecture.png
│   ├── system-description.md
│   └── test-results.md
└── media/
    ├── circuit.png
    ├── dashboard.png
    └── demo.gif
```

## Build and upload with PlatformIO

1. Install Visual Studio Code and the PlatformIO IDE extension, or install PlatformIO Core.
2. Open this repository as a PlatformIO project.
3. Connect an Arduino Uno and select its serial port.
4. Build the project with `pio run`.
5. Upload with `pio run --target upload`.
6. Open the Serial Monitor with `pio device monitor` (the configured baud rate is **9600**).

No third-party Arduino libraries are required.

## Media and documentation

- [Wiring diagram](docs/wiring-diagram.png)
- [System architecture](docs/system-architecture.png)
- [System description](docs/system-description.md)
- [Test plan and expected results](docs/test-results.md)
- [Circuit image](media/circuit.png)
- [Illustrative serial dashboard](media/dashboard.png)
- [Conceptual demonstration animation](media/demo.gif)

The dashboard and GIF are portfolio illustrations, not screenshots or recordings of a live simulation. Test cases in `docs/test-results.md` describe expected behavior and should be marked as passed only after verification on the simulator or hardware.

## Limitations and possible improvements

- The conversion assumes a nominal 5.0 V ADC reference. Actual supply/reference variation affects measurement accuracy.
- The current code uses fixed thresholds and a simple linear PWM map; it does not implement calibrated sensor compensation, filtering, or fault detection.
- Fan RPM is not measured. PWM is a command value, not a measured speed.
- A four-wire PC fan may require a dedicated PWM interface and a different drive strategy; confirm the fan type before wiring.

## Author

Mechatronics Engineering | Embedded Systems | Automotive Engineering

GitHub: [abbasahmed494-coder](https://github.com/abbasahmed494-coder)
