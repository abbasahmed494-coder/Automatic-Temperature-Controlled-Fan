# Test Results and Verification Plan

**Status:** Expected behavior documented; no live hardware or simulator run was supplied with the source files. Record the actual observations and mark each case PASS/FAIL after testing.

## Test cases

| ID | Temperature condition | Expected fan state | Expected PWM | Verification notes |
|---|---|---|---:|---|
| TC-01 | Below 28°C at startup (e.g. 25°C) | OFF | 0 | Initial state is `false`; fan remains stopped. |
| TC-02 | Reaches exactly 30°C | ON | 100 | ON threshold is inclusive (`>= 30.0`). |
| TC-03 | 32°C while running | ON | 131 | Linear map from 30–40°C to PWM 100–255. |
| TC-04 | 35°C while running | ON | 177 | Check the Serial Monitor PWM value. |
| TC-05 | 40°C or above while running | ON | 255 | Mapping input is constrained at 40°C. |
| TC-06 | Cools to 29°C after fan has started | ON | 100 | Hysteresis retains ON state; speed mapping clamps below 30°C to PWM 100. |
| TC-07 | Reaches exactly 28°C | OFF | 0 | OFF threshold is inclusive (`<= 28.0`). |
| TC-08 | Temperature between 28°C and 30°C after fan has stopped | OFF | 0 | Hysteresis retains OFF state until 30°C is reached. |

## Expected serial format

```text
Automatic Temperature-Controlled Fan
Temperature: 25.0 C | Fan: OFF | PWM: 0
Temperature: 30.0 C | Fan: ON | PWM: 100
Temperature: 35.0 C | Fan: ON | PWM: 177
Temperature: 28.0 C | Fan: OFF | PWM: 0
```

The values above are illustrative examples of the program's output format and logic; they are not measured results. Exact temperatures depend on the sensor voltage, ADC reference, sensor accuracy, and test setup.

## Test procedure

1. Inspect the wiring and confirm the fan is driven through a suitable transistor/MOSFET stage, not directly by the Arduino I/O pin.
2. Build and upload the project to an Arduino Uno.
3. Open the Serial Monitor at 9600 baud.
4. Apply controlled temperatures or use a simulator that supports changing the TMP36 temperature.
5. Verify startup, ON threshold, hysteresis band, PWM scaling, and OFF threshold.
6. Record measured temperature, displayed fan state, PWM output, and PASS/FAIL for each test case.

## Actual test log

| Date | Environment (simulator / hardware) | Board / fan driver | Result / evidence link |
|---|---|---|---|
| Not yet recorded | Not yet tested | Not yet recorded | Add screenshots or a short capture after verification. |
