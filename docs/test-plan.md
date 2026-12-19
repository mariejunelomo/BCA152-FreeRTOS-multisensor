# Test Plan

Real-Time Multisensor Room Monitoring System (BCA152 Laboratory Activity 1).

The functional tests were run in the Wokwi simulator for VS Code using the circuit in `diagram.json`, and were demonstrated to the course instructor. Sensor values were changed with the Wokwi component controls. These are simulation results, not physical hardware results.

## 1. Automated tests

| ID | Test | Command | Expected result | Result |
|---|---|---|---|---|
| A1 | Firmware build | `pio run -e esp32dev` | `firmware.bin` and `firmware.elf` created in `.pio/build/esp32dev/` | Passed |
| A2 | Unit tests | `pio test -e native` | 13 test cases pass (`test_alarm`, `test_display_navigation`, `test_system_state`) | Passed: 13 of 13 ([screenshot](images/unit-test-results.png)) |
| A3 | Static code analysis | `pio check` | No high or medium findings | Passed: 0 high, 0 medium, 11 low ([screenshot](images/static-analysis-results.png)) |

## 2. Sensor and display tests (Wokwi)

| ID | Test | Steps | Expected result | Result |
|---|---|---|---|---|
| S1 | Temperature | Select the temperature mode and change the DHT22 temperature | OLED shows the new value within about 2 s | Passed |
| S2 | Humidity | Select the humidity mode and change the DHT22 humidity | OLED shows the new value within about 2 s | Passed |
| S3 | Light level | Select the light mode and move the LDR level | OLED light percentage changes | Passed |
| S4 | Motion status | Select the motion mode and trigger the PIR sensor | OLED shows that motion is detected | Passed |
| S5 | Navigation forward | Turn the encoder clockwise through all modes | TEMPERATURE, HUMIDITY, LIGHT, MOTION, then back to TEMPERATURE | Passed |
| S6 | Navigation reverse | Turn the encoder counter-clockwise | Modes go in reverse order with wraparound | Passed |

## 3. Alarm tests (Wokwi)

| ID | Test | Steps | Expected result | Result |
|---|---|---|---|---|
| L1 | Low temperature | Set the DHT22 temperature below 18 °C | Buzzer turns on | Passed |
| L2 | High temperature | Set the DHT22 temperature above 30 °C | Buzzer turns on | Passed |
| L3 | Normal range | Set the temperature between 18 °C and 30 °C | Buzzer turns off | Passed |

## 4. State machine tests (Wokwi)

| ID | Test | Steps | Expected result | Result |
|---|---|---|---|---|
| M1 | Start state | Start the simulation | System starts ACTIVE with the OLED on | Passed |
| M2 | Inactivity timeout | Leave the PIR without motion for 15 s | System changes to INACTIVE and the OLED turns off | Passed |
| M3 | Wake on motion | Trigger the PIR while INACTIVE | System returns to ACTIVE and the OLED turns on | Passed |
