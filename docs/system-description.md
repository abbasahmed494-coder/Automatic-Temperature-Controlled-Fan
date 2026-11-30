# System Description

## Purpose

The Automatic Temperature-Controlled Fan monitors temperature with a TMP36 analog sensor and commands a DC fan through an output driver. The Arduino Uno performs temperature conversion, threshold decisions, PWM mapping, and serial reporting.

## Functional sequence

1. The TMP36 produces an analog voltage proportional to temperature.
2. Arduino Uno samples the sensor on `A0`.
3. The program converts the ADC count to voltage using `5.0 V / 1023.0`, then applies the TMP36 conversion: `(VOUT - 0.5) * 100`.
4. Hysteresis logic starts the fan at `30.0°C` or above and stops it at `28.0°C` or below. Between 28°C and 30°C, the previous fan state is retained.
5. When the fan is running, the program constrains temperature to 30–40°C and maps that range to PWM 100–255 on `D10`. When stopped, PWM is 0.
6. The program reports temperature, fan state, and PWM command over Serial at 9600 baud, then delays for one second.

## Interface summary

| Interface | Direction | Description |
|---|---|---|
| TMP36 `VOUT` → `A0` | Input | Analog temperature signal |
| `D10` → motor driver | Output | PWM command for fan power stage |
| Serial TX | Output | Temperature, fan state, and PWM value at 9600 baud |

## Design assumptions

- The code assumes an Arduino Uno with a nominal 5 V ADC reference.
- The sensor is a TMP36, not an LM35 or another analog sensor; their conversion formulas differ.
- The fan is switched by an external driver stage. The Arduino pin must not supply motor current.
- A common ground is required between the Arduino and the external fan-driver supply.
- The diagram supplied with the project is included as a wiring reference. Verify the actual component pinout, driver ratings, resistor, diode, and supply before powering the circuit.

## Outputs and observability

The program exposes three values in each serial line: calculated temperature in °C, logical fan state (`ON`/`OFF`), and PWM command (`0`–`255`). PWM is not a tachometer reading and does not confirm actual fan RPM.
