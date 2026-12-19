# BCA152 - Real-Time Multisensor Room Monitoring System

<p align="center">
  <img alt="ESP32" src="https://img.shields.io/badge/ESP32-DevKit_C_V4-red">
  <img alt="ESP-IDF" src="https://img.shields.io/badge/ESP--IDF-6.0.1-red">
  <img alt="FreeRTOS" src="https://img.shields.io/badge/FreeRTOS-native_APIs-brightgreen">
  <img alt="PlatformIO" src="https://img.shields.io/badge/PlatformIO-project-orange">
  <img alt="C" src="https://img.shields.io/badge/language-C-blue">
  <img alt="Wokwi" src="https://img.shields.io/badge/Wokwi-simulated-blueviolet">
  <img alt="Unit tests" src="https://img.shields.io/badge/unit_tests-13_passing-brightgreen">
  <img alt="Cppcheck" src="https://img.shields.io/badge/cppcheck-0_high_%7C_0_medium-brightgreen">
</p>

[Overview](#project-overview) · [Architecture](#system-architecture) · [Tasks](#task-design) · [Communication](#inter-task-communication) · [State Machine](#state-machine) · [Build](#building-the-project) · [Tests](#unit-testing) · [Verification](#functional-verification) · [Decisions](#engineering-decisions) · [Limits](#limitations)

## Project Overview

The Real-Time Multisensor Room Monitoring System is an ESP32-based room monitoring project developed using C, ESP-IDF, and native FreeRTOS APIs. It is designed for simulation using the Wokwi platform.

The system monitors environmental conditions and room activity using a DHT22 temperature and humidity sensor, a photoresistor (LDR), and a PIR motion sensor. Users can navigate the displayed information using a rotary encoder, while an SSD1306 OLED presents the monitoring data.

The application is organized into separate FreeRTOS tasks for sensor acquisition, alarm handling, motion monitoring, display management, and user input. Queues, an event group, and a mutex support communication and coordination between tasks.

The system includes temperature-based alarm handling, an ACTIVE/INACTIVE room state mechanism, and periodic sensor acquisition. The project also includes native unit tests for selected hardware-independent logic.

This project was developed for BCA152 Laboratory Activity 1. Development, simulation testing, and documentation were performed incrementally using Git and GitHub.

## Features

- **Temperature Monitoring:** Reads temperature from the DHT22 sensor and displays the value in degrees Celsius.
- **Humidity Monitoring:** Reads relative humidity from the DHT22 sensor and displays the percentage.
- **Light-Level Monitoring:** Reads the photoresistor (LDR) and displays the converted light level as a percentage from 0% to 100%.
- **Motion Detection:** Uses a PIR sensor to detect room activity.
- **Room Activity States:** Maintains ACTIVE and INACTIVE states, with a 15-second inactivity timeout. Detected motion returns the system to ACTIVE.
- **OLED Display:** Uses an SSD1306 OLED to present temperature, humidity, light level, and motion information.
- **Rotary Encoder Navigation:** Allows users to switch between the four display modes.
- **Temperature Alarm:** Activates the buzzer when the temperature is below 18 degrees C or above 30 degrees C.
- **FreeRTOS Multitasking:** Separates sensor acquisition, alarm handling, motion monitoring, display management, and user input into five tasks.
- **Inter-Task Communication:** Uses FreeRTOS queues, an event group, and a mutex to coordinate tasks and protect shared serial output.
- **Native Unit Tests:** Tests hardware-independent alarm logic, display navigation, and system-state behavior.

## Learning Objectives

- Understand how to develop an ESP32 application using C, ESP-IDF, and native FreeRTOS APIs.
- Apply multitasking by dividing the monitoring system into independent tasks with appropriate responsibilities and priorities.
- Use FreeRTOS queues to exchange sensor readings, display selections, motion information, and system states between tasks.
- Apply mutexes to protect shared resources and event groups to communicate system events.
- Implement periodic sensor acquisition and task scheduling using FreeRTOS timing functions.
- Design a state machine that manages ACTIVE and INACTIVE room states based on motion detection and inactivity timeout.
- Integrate simulated sensors and output devices, including the DHT22, LDR, PIR sensor, rotary encoder, SSD1306 OLED, and buzzer.
- Develop hardware-independent logic and verify it through native unit testing with the Unity test framework.
- Use static code analysis to identify and assess potential code issues.
- Understand the importance of testing, synchronization, modular design, and task scheduling in real-time embedded systems.

## System Architecture

The Real-Time Multisensor Room Monitoring System follows a modular, task-based architecture using an ESP32 and native FreeRTOS APIs. Each task performs a specific responsibility, while FreeRTOS communication objects coordinate data exchange and system events.

### Architecture Overview

The system receives environmental readings from the DHT22 and LDR sensors and detects room activity through the PIR sensor. The rotary encoder provides user input for navigating the OLED display modes.

The `SensorTask` periodically reads temperature, humidity, and light-level data. It sends separate copies of the sensor readings to the display and alarm queues. The `MotionTask` monitors the PIR sensor and manages the ACTIVE and INACTIVE room states. The `InputTask` reads rotary encoder input and sends display-mode selections to the `DisplayTask`.

The `DisplayTask` controls the SSD1306 OLED and displays the selected monitoring information. It also responds to system-state changes by turning the display off when the system becomes INACTIVE and turning it on when the system becomes ACTIVE. The `AlarmTask` receives sensor readings independently and controls the buzzer according to the temperature thresholds.

### System Communication

The application uses the following FreeRTOS communication objects:

- **Sensor Queue (`sensorQueue`):** Transfers sensor readings from `SensorTask` to `DisplayTask`.
- **Alarm Queue (`alarmQueue`):** Transfers sensor readings from `SensorTask` to `AlarmTask`.
- **Display Mode Queue (`displayModeQueue`):** Transfers rotary encoder selections from `InputTask` to `DisplayTask`.
- **Motion Queue (`motionQueue`):** Transfers PIR motion status from `MotionTask` to `DisplayTask`.
- **System State Queue (`stateQueue`):** Transfers ACTIVE and INACTIVE state changes from `MotionTask` to `DisplayTask`.
- **System Event Group (`systemEventGroup`):** Maintains the `EVENT_ACTIVE`, `EVENT_MOTION`, and `EVENT_ALARM` event flags.
- **Serial Mutex (`serialMutex`):** Protects shared serial output by ensuring that tasks using `safe_printf()` access the serial output one at a time.

### Output Control

The OLED displays temperature, humidity, light level, or motion information according to the selected display mode. The buzzer activates when the temperature is below 18 degrees C or above 30 degrees C. Invalid temperature readings do not trigger an alarm.

The system starts in the ACTIVE state. If no motion is detected for 15 seconds, `MotionTask` changes the system state to INACTIVE. When motion is detected again, the system returns to ACTIVE.

### Architecture Diagrams

**System Block Diagram**

![System Block Diagram](docs/architecture/system-block-diagram.png)

**Wokwi Wiring Diagram**

![Wokwi Wiring Diagram](docs/architecture/hardware-wiring-diagram.png)

**FreeRTOS Task Architecture**

![FreeRTOS Task Architecture](docs/architecture/freertos-task-architecture.png)

**Data Flow Diagram**

![Data Flow Diagram](docs/architecture/data-flow-diagram.png)

More details are in the [architecture documentation](docs/architecture/README.md).

## FreeRTOS Architecture

The system uses FreeRTOS multitasking to divide its operations into five independent tasks. Each task has a specific responsibility, allowing sensor acquisition, alarm handling, motion detection, display management, and user input to operate independently.

### Task Scheduling

The application uses FreeRTOS priority-based task scheduling. The five tasks are assigned priorities from 1 to 3, with priority 3 being the highest among the tasks in this project.

- **Priority 3 - MotionTask and InputTask:** These tasks handle motion detection and rotary encoder input, which require responsive input processing.
- **Priority 2 - SensorTask and AlarmTask:** These tasks handle periodic sensor acquisition and temperature-based alarm control.
- **Priority 1 - DisplayTask:** This task manages OLED updates and displays the latest monitoring information.

Tasks that wait for data or events can enter the Blocked state, allowing other ready tasks to execute instead of continuously consuming processing time.

### Periodic Execution

The `SensorTask` uses `vTaskDelayUntil()` with a 2,000-millisecond interval to maintain a regular sensor sampling period.

Unlike a simple relative delay using `vTaskDelay()`, `vTaskDelayUntil()` schedules the next execution based on the previous wake-up time. This helps maintain a more consistent periodic execution interval and reduces timing drift caused by task execution time.

Other tasks use queue operations and delays to wait for incoming data or control their polling intervals.

### Task Coordination

The tasks communicate through FreeRTOS queues and an event group. A mutex protects shared serial output when multiple tasks use the `safe_printf()` function.

The `AlarmTask` waits for sensor data using `xQueueReceive()` with `portMAX_DELAY`. This allows it to remain blocked until new data is available instead of continuously checking the queue.

The `DisplayTask` is the sole owner of the OLED display, preventing multiple tasks from directly controlling the same display resource.

## Hardware / Simulated Components

The project uses an ESP32 DevKit C V4 and peripheral components configured in the Wokwi simulator. The simulation represents a multisensor room monitoring system without requiring a physical hardware setup.

### Main Controller

- **ESP32 DevKit C V4:** Serves as the main controller and runs the application using ESP-IDF and native FreeRTOS APIs.

### Sensors and Input Components

- **DHT22 Temperature and Humidity Sensor:** Measures room temperature and relative humidity. The `SensorTask` reads and processes the sensor data.
- **Photoresistor (LDR):** Measures changes in light intensity through an analog input. The system converts the ADC reading into a light-level percentage from 0 to 100; this is not a calibrated lux measurement.
- **PIR Motion Sensor:** Detects movement in the monitored area. The `MotionTask` uses its output to manage the ACTIVE and INACTIVE system states.
- **KY-040 Rotary Encoder:** Provides user input for navigating the OLED display modes. The `InputTask` detects rotation direction and updates the selected mode.

### Display and Output Components

- **SSD1306 OLED Display:** A 128 × 64 display that presents temperature, humidity, light level, and motion information. It communicates with the ESP32 through I²C and is controlled exclusively by the `DisplayTask`.
- **Buzzer:** Provides an audible temperature alert. The `AlarmTask` activates it when the temperature is below 18 degrees C or above 30 degrees C. Invalid temperature readings do not activate the alarm.

### Simulation Environment

The circuit is configured in `diagram.json` and is intended to run in the Wokwi simulator. The project uses simulated sensor inputs and output components for functional testing. The results should not be interpreted as verification on a physical ESP32 board or physical sensors.

## Pin Configuration

The following table lists the GPIO connections between the ESP32 DevKit C V4 and the simulated components in Wokwi.

| Component | Pin / Signal | ESP32 GPIO |
|---|---|---|
| DHT22 | Data | GPIO4 |
| LDR | Analog Output (AO) | GPIO34 |
| SSD1306 OLED | SDA | GPIO21 |
| SSD1306 OLED | SCL | GPIO22 |
| KY-040 Rotary Encoder | CLK | GPIO32 |
| KY-040 Rotary Encoder | DT | GPIO33 |
| KY-040 Rotary Encoder | SW | GPIO25 |
| PIR Motion Sensor | OUT | GPIO27 |
| Buzzer | Signal | GPIO26 |

The OLED display uses the I2C communication interface. The LDR uses an analog input, while the DHT22, encoder, PIR sensor, and buzzer use their assigned digital GPIO connections.

## Task Design

The application uses five FreeRTOS tasks. Each task has a dedicated responsibility and communicates with other tasks through queues, an event group, or protected serial output.

### Task Configuration

| Task | Responsibility | Trigger / Period | Priority | Stack Parameter | Communication |
|---|---|---|---:|---:|---|
| `SensorTask` | Reads temperature, humidity, and light-level data. | Every 2 seconds using `vTaskDelayUntil()` | 2 | 4096 | Sends readings to `sensorQueue` and `alarmQueue`. |
| `AlarmTask` | Evaluates temperature readings and controls the buzzer. | Waits for sensor data from `alarmQueue`. | 2 | 3072 | Receives from `alarmQueue` and updates `EVENT_ALARM`. |
| `MotionTask` | Monitors PIR input and manages ACTIVE and INACTIVE states. | Polls motion input with a 100 ms loop delay. | 3 | 4096 | Updates `motionQueue`, `stateQueue`, and system event flags. |
| `DisplayTask` | Manages the OLED and displays the selected monitoring information. | Processes incoming queue data and uses timed waits and delays. | 1 | 4096 | Receives sensor readings, display modes, motion status, and system state. |
| `InputTask` | Reads rotary encoder input and selects the display mode. | Polls every 10 ms, with an additional 20 ms delay after encoder input. | 3 | 4096 | Sends display selections through `displayModeQueue`. |

### Task Priority Justification

The project uses three priority levels, with priority 3 being the highest assigned priority.

- **Priority 3 - MotionTask and InputTask:** These tasks handle motion detection and rotary encoder input, where timely response to changes is important.
- **Priority 2 - SensorTask and AlarmTask:** These tasks handle periodic sensor acquisition and temperature-based alarm processing.
- **Priority 1 - DisplayTask:** The display task has the lowest priority because OLED updates are less time-critical than sensor acquisition, motion detection, and user input.

### Task Blocking and Scheduling

Tasks use delays and queue operations to avoid continuously consuming processing time.

- `SensorTask` uses `vTaskDelayUntil()` to maintain its 2-second sampling interval.
- `AlarmTask` uses `xQueueReceive()` with `portMAX_DELAY` and remains blocked until sensor data becomes available.
- `MotionTask` and `InputTask` use timed delays between polling operations.
- `DisplayTask` uses queue operations and timed delays while processing display updates.

The task creation settings are defined in `src/main.c`.

## Inter-Task Communication

The application uses FreeRTOS queues, an event group, and a mutex to coordinate communication between tasks and protect shared serial output.

### Queue Communication

The system creates five queues with different capacities and data types.

| Queue | Length | Data Type | Sender | Receiver | Purpose |
|---|---:|---|---|---|---|
| `sensorQueue` | 5 | `SensorData` | `SensorTask` | `DisplayTask` | Transfers temperature, humidity, and light-level readings for display. |
| `alarmQueue` | 5 | `SensorData` | `SensorTask` | `AlarmTask` | Transfers sensor readings for temperature alarm evaluation. |
| `displayModeQueue` | 1 | `DisplayMode` | `InputTask` | `DisplayTask` | Transfers the selected OLED display mode. |
| `motionQueue` | 1 | `bool` | `MotionTask` | `DisplayTask` | Transfers the current motion detection status. |
| `stateQueue` | 1 | `SystemState` | `MotionTask` | `DisplayTask` | Notifies the display task of ACTIVE and INACTIVE state changes. |

The sensor and alarm queues each have a capacity of five items. The display mode, motion, and system state queues each have a capacity of one item because they communicate the latest selection or status.

### Event Group

The `systemEventGroup` contains three event bits used to represent system conditions:

| Event Bit | Definition | Purpose |
|---|---|---|
| BIT0 | `EVENT_ACTIVE` | Represents the ACTIVE system state. |
| BIT1 | `EVENT_MOTION` | Represents detected motion. |
| BIT2 | `EVENT_ALARM` | Represents an active temperature alarm. |

Tasks set or clear these event bits as the corresponding system conditions change. The `DisplayTask` uses event information when managing the OLED display.

### Mutex Protection

The application uses `serialMutex` to protect shared serial output from simultaneous access by multiple tasks.

The `safe_printf()` function in `src/rtos_objects.c` takes the mutex before calling `vprintf()` and releases it afterward. This prevents serial messages from different tasks from being written at the same time and becoming interleaved.

The mutex is created in `src/main.c` before tasks and other initialization messages use `safe_printf()`.

### Initialization and Error Handling

The queues, event group, and mutex are initialized in `src/main.c`. The application checks whether each object was successfully created. If an object cannot be created, initialization stops instead of continuing with an invalid handle.

The communication object declarations are defined in `include/rtos_objects.h`.

## State Machine

The system uses a two-state mechanism to represent room activity. The states are `ACTIVE` and `INACTIVE`, and transitions are managed by the `MotionTask` using PIR sensor readings and an inactivity timeout.

### System States

| State | Description | System Behavior |
|---|---|---|
| `ACTIVE` | The system is monitoring an active room. | The OLED display is powered on and displays the selected monitoring information. |
| `INACTIVE` | No motion has been detected for 15 seconds. | The OLED display is cleared and powered off. |

The system starts in the `ACTIVE` state when `MotionTask` begins execution.

### State Transitions

The system follows these transition rules:

- **ACTIVE to INACTIVE:** When no motion is detected and 15 seconds have elapsed since the last detected motion, the system changes to `INACTIVE`.
- **INACTIVE to ACTIVE:** When the PIR sensor detects motion while the system is `INACTIVE`, the system returns to `ACTIVE`.

The `MotionTask` checks the PIR sensor every 100 milliseconds. It uses the FreeRTOS tick count to determine whether the 15-second inactivity timeout has elapsed.

### State Communication

When a state transition occurs, `MotionTask` sends the updated state through `stateQueue` using `xQueueOverwrite()`. It also updates the `EVENT_ACTIVE` bit in `systemEventGroup`.

The current motion detection status is sent separately through `motionQueue`, while `EVENT_MOTION` is set or cleared according to the PIR sensor reading.

The `DisplayTask` receives state updates and controls the OLED display accordingly. It powers on the display in the `ACTIVE` state and clears and powers it off in the `INACTIVE` state.

The state evaluation logic is implemented in `src/system_state.c`, while the PIR monitoring and state transitions are handled in `src/motion.c`.

## Repository Structure

```text
BCA152-FreeRTOS-multisensor/
├── .vscode/
│   └── extensions.json
├── docs/
│   ├── architecture/   # Architecture diagrams and documentation
│   │   ├── data-flow-diagram.png
│   │   ├── freertos-task-architecture.png
│   │   ├── hardware-wiring-diagram.png
│   │   ├── README.md
│   │   └── system-block-diagram.png
│   ├── images/         # Unit test and static analysis screenshots
│   │   ├── static-analysis-results.png
│   │   └── unit-test-results.png
│   └── test-plan.md    # Functional test plan and results
├── include/            # Header files and shared declarations
│   ├── alarm.h
│   ├── display.h
│   ├── display_mode.h
│   ├── input.h
│   ├── motion.h
│   ├── README
│   ├── rtos_objects.h
│   ├── sensors.h
│   └── system_state.h
├── lib/                # PlatformIO library folder (unused)
│   └── README
├── src/
│   ├── alarm.c         # AlarmTask: buzzer control
│   ├── alarm_logic.c   # Temperature thresholds (unit tested)
│   ├── CMakeLists.txt
│   ├── display.c       # DisplayTask: SSD1306 OLED
│   ├── display_mode.c  # Display mode navigation (unit tested)
│   ├── input.c         # InputTask: rotary encoder
│   ├── main.c          # app_main(): RTOS objects and task creation
│   ├── motion.c        # MotionTask: PIR and 15 s timeout
│   ├── rtos_objects.c  # Queues, event group, mutex, safe_printf()
│   ├── sensors.c       # SensorTask: DHT22 and LDR
│   └── system_state.c  # ACTIVE / INACTIVE logic (unit tested)
├── test/               # Native Unity unit tests
│   ├── test_alarm/
│   │   └── test_alarm.c
│   ├── test_display_navigation/
│   │   └── test_display_navigation.c
│   ├── test_system_state/
│   │   └── test_system_state.c
│   └── README
├── .gitignore
├── CMakeLists.txt
├── diagram.json        # Wokwi circuit
├── platformio.ini      # esp32dev and native environments, cppcheck
├── README.md
├── sdkconfig.esp32dev  # ESP-IDF configuration
└── wokwi.toml          # Wokwi firmware and ELF paths
```

Hardware-independent logic (`alarm_logic.c`, `display_mode.c`, `system_state.c`) is kept separate from the FreeRTOS tasks so it can be unit tested on the PC.

## Getting Started

### Prerequisites

Install the following software before working with the project:

| Software | Configuration |
|---|---|
| Visual Studio Code | Development environment |
| PlatformIO IDE extension | Build, unit tests, and static analysis |
| ESP-IDF | v6.0.1 (installed by PlatformIO) |
| Board profile | `esp32dev` (ESP32 DevKit C V4) |
| Wokwi Simulator extension | Runs the ESP32 circuit in `diagram.json` |
| GCC (MinGW-w64 on Windows) | Builds the `native` unit tests |
| Git and GitHub | Version control |

### Clone the Repository

Open a terminal and clone the project:

```bash
git clone https://github.com/mariejunelomo/BCA152-FreeRTOS-multisensor.git
```

Open the cloned BCA152-FreeRTOS-multisensor folder in Visual Studio Code.

### Open the PlatformIO Project

After opening the project folder, allow PlatformIO to recognize the `platformio.ini` configuration. The ESP32 environment is named `esp32dev` and uses the ESP-IDF framework. PlatformIO may download the required platform and framework packages during the first build.

The project also includes a `native` environment for running hardware-independent unit tests on the computer.

## Building the Project

The project uses PlatformIO Core with the ESP-IDF framework. Open a terminal in the project root directory before running the following commands.

### Build the ESP32 Firmware

Compile the firmware for the ESP32 DevKit C V4 using the `esp32dev` environment:

```bash
pio run -e esp32dev
```

PlatformIO generates the firmware binary and ELF file in `.pio/build/esp32dev/`. These files are referenced by the Wokwi configuration.

### Run Native Unit Tests

The project provides a separate `native` environment for testing hardware-independent application logic on the computer:

```bash
pio test -e native
```

The native environment uses the Unity test framework and builds the alarm logic, display navigation, and system-state modules without requiring ESP32 hardware.

### Run Static Code Analysis

Run the configured Cppcheck analysis using:

```bash
pio check
```

Review the reported findings and their interpretation in the Static Code Analysis section.

## Running the Wokwi Simulation

The project uses the Wokwi Simulator extension for Visual Studio Code to simulate the ESP32 circuit and its connected components.

### Start the Simulation

1. Open the project folder in Visual Studio Code.
2. Make sure the Wokwi Simulator extension is installed.
3. Build the ESP32 firmware using the `esp32dev` environment:

```bash
pio run -e esp32dev
```

4. Confirm that the firmware binary and ELF file are generated in `.pio/build/esp32dev/`.
5. Open `diagram.json` and use the Wokwi extension to start the simulation.

The `wokwi.toml` configuration identifies the firmware binary and ELF file used by the simulator.

### Simulation Scope

The Wokwi circuit represents the ESP32 DevKit C V4 and the configured sensors and output components. Sensor inputs and component behavior are simulated. Simulation results must not be presented as physical hardware verification.

Functional test results should be documented in the Functional Verification section only after the corresponding behavior has been observed in the simulator.

## Unit Testing

The project includes native unit tests using the Unity test framework. These tests run on the development computer and cover hardware-independent application logic without requiring an ESP32 board or Wokwi simulation.

### Test Modules

| Test Module | Coverage | Test Cases |
|---|---|---:|
| `test_alarm` | Temperature alarm thresholds, including boundary values | 5 |
| `test_display_navigation` | Forward and reverse display navigation, including wraparound | 4 |
| `test_system_state` | ACTIVE and INACTIVE state transitions | 4 |
| **Total** | | **13** |

### Run the Tests

Run the native test environment from the project root:

```bash
pio test -e native
```

The native environment builds the hardware-independent alarm logic, display navigation, and system-state modules using the Unity test framework.

### Test Results

The native unit-test execution completed successfully: **13 of 13 test cases passed**. All three test modules (`test_alarm`, `test_display_navigation`, and `test_system_state`) reported a PASSED status.

![Unit test results](docs/images/unit-test-results.png)

*Figure: Output of `pio test -e native` showing all 13 Unity test cases passing.*

These results verify the selected application logic on the host computer. They do not verify sensor readings, FreeRTOS task scheduling, peripheral communication, or complete system behavior in Wokwi or on physical hardware.

## Static Code Analysis

The project uses Cppcheck through PlatformIO to identify potential source-code issues. Run the analysis with:

```bash
pio check
```

### Analysis Results

| Environment | Status | High | Medium | Low |
|---|---|---:|---:|---:|
| `esp32dev` | PASSED | 0 | 0 | 0 |
| `native` | PASSED | 0 | 0 | 11 |
| **Total** | **2 succeeded** | **0** | **0** | **11** |

![Static code analysis results](docs/images/static-analysis-results.png)

*Figure: Output of `pio check` after the conversion to C: both environments passed with 0 high and 0 medium findings.*

### Findings and Interpretation

The ESP32 firmware environment reported no defects. The native environment reported 11 low-severity style findings, such as `unusedFunction`. These findings indicate that Cppcheck did not identify references to those functions within its analyzed source context. Some are firmware task entry points, while others are hardware-independent logic functions used by the unit tests.

No high- or medium-severity findings were reported. The analysis completed successfully in both environments. The low-severity findings are documented rather than treated as proof of runtime defects.

## Functional Verification

The system was tested in the Wokwi simulator using the circuit in `diagram.json`, and the simulation was demonstrated to the course instructor. Sensor values were changed through the Wokwi component controls, and results were observed on the simulated OLED, the buzzer, and the serial monitor. The full test steps are in the [test plan](docs/test-plan.md).

| Test | Expected result | Result |
|---|---|---|
| Firmware build | `pio run -e esp32dev` produces `firmware.bin` and `firmware.elf` for Wokwi | Passed |
| Temperature and humidity | OLED shows the DHT22 values and follows changes made in Wokwi | Passed in Wokwi |
| Light level | OLED light percentage changes when the LDR level is changed | Passed in Wokwi |
| Motion display | Motion mode shows whether the PIR sensor detects movement | Passed in Wokwi |
| Display navigation | Turning the encoder cycles through the four modes in both directions, with wraparound | Passed in Wokwi |
| Temperature alarm | Buzzer turns on below 18 °C or above 30 °C and off inside the range | Passed in Wokwi |
| ACTIVE to INACTIVE | After 15 seconds without motion, the OLED is cleared and turned off | Passed in Wokwi |
| INACTIVE to ACTIVE | Motion turns the OLED back on with the selected mode | Passed in Wokwi |
| Unit tests | `pio test -e native` | Passed: 13 of 13 |
| Static analysis | `pio check` | Passed: 0 high, 0 medium |

These results were observed in simulation. They are not verification on a physical ESP32 board or physical sensors.

## Engineering Decisions

- **Native ESP-IDF and FreeRTOS APIs in C:** The project uses ESP-IDF directly instead of the Arduino framework, so tasks, queues, the event group, and the mutex are created with the native FreeRTOS APIs.
- **Separate alarm queue:** `SensorTask` sends each reading to both `sensorQueue` and `alarmQueue`. The alarm therefore does not depend on `DisplayTask`, which has the lowest priority.
- **Periodic sampling with `vTaskDelayUntil()`:** Sensor readings stay evenly spaced at 2 seconds, without drift from the time spent reading the sensors.
- **Latest-value queues:** The display mode, motion status, and system state queues hold one item and are written with `xQueueOverwrite()`, so the receiver always gets the newest value instead of an old backlog.
- **Non-blocking sensor sends:** `SensorTask` sends readings with a zero timeout, so a full queue never delays sensor sampling.
- **Single owner for the OLED:** Only `DisplayTask` talks to the SSD1306, which avoids two tasks using the I2C bus at the same time.
- **Protected serial output:** `safe_printf()` takes `serialMutex` before printing, so messages from different tasks are not interleaved.
- **Testable logic modules:** Alarm thresholds, display navigation, and state evaluation live in `alarm_logic.c`, `display_mode.c`, and `system_state.c`, which have no hardware dependencies and are unit tested on the PC.
- **Invalid readings do not trigger the alarm:** A failed DHT22 read marks the temperature as invalid, and the alarm ignores it.
- **Drivers written with ESP-IDF APIs:** The DHT22 is read with a timing-based GPIO routine, the LDR with the ADC oneshot driver, and the SSD1306 with the ESP-IDF I2C driver, without external display or sensor libraries.
- **Polled encoder:** `InputTask` checks the encoder every 10 ms instead of using interrupts, which keeps the input handling simple.
- **Written in C:** The firmware and the unit tests are written in C (`.c` files), matching the C examples in the ESP-IDF documentation. The display modes use a plain C `enum` (`DISPLAY_MODE_TEMPERATURE` to `DISPLAY_MODE_MOTION`).
- **Wokwi simulation:** The circuit is simulated in Wokwi so the whole system can be tested without physical components.

## Limitations

- All functional testing was done in the Wokwi simulator. The system has not been verified on a physical ESP32 board or physical sensors.
- The light level is a relative percentage from the ADC reading, not a calibrated lux value.
- The alarm thresholds (18 °C and 30 °C) and the 15-second inactivity timeout are fixed in the source code.
- The encoder is polled every 10 ms, so very fast rotation may miss steps.
- The encoder push button (SW, GPIO25) is wired and configured as an input but is not used by the application.
- A sensor reading is dropped if `sensorQueue` or `alarmQueue` is full when it is sent.
- Unit tests cover only the hardware-independent logic, not the sensor drivers, the OLED driver, or task timing.
- The `native` static analysis environment reports 11 low-severity style findings, which are documented rather than fixed.
- Readings are only shown on the OLED and the serial monitor; they are not logged or sent over a network.

## Future Improvements

- Build the circuit with physical components and repeat the functional tests on real hardware.
- Use the encoder push button to change settings such as the alarm thresholds or the inactivity timeout.
- Read the encoder with GPIO interrupts so that no steps are missed.
- Calibrate the light sensor to report approximate lux values.
- Add humidity and light-level alarms.
- Send readings over Wi-Fi to a dashboard or an MQTT broker and keep a history of the data.
- Extend the unit tests to the sensor data conversion and queue handling.

## References and Acknowledgments

### References

- [ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/)
- [FreeRTOS Documentation](https://www.freertos.org/Documentation/00-Overview)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [PlatformIO Unit Testing](https://docs.platformio.org/en/latest/advanced/unit-testing/index.html)
- [PlatformIO Static Code Analysis](https://docs.platformio.org/en/latest/advanced/static-code-analysis/index.html)
- [Wokwi ESP32 Simulator Documentation](https://docs.wokwi.com/)
- DHT22 temperature and humidity sensor datasheet
- SSD1306 OLED controller datasheet

### Acknowledgments

- Course instructor: Asst. Prof. Paul Rodolf P. Castor, M.Sc., for the laboratory activity requirements and the required README structure
- Claude (an AI assistant by Anthropic) was used to help draft parts of this README and its diagrams

### Group Members

- Marie June Lomo
- Kate Alexia Pansoy
- Ivan Lindel Hayahay

Section B186

## Live Demonstration

The system was demonstrated in the Wokwi simulator.

1. Build the firmware with `pio run -e esp32dev` and start the simulation from `diagram.json`.
2. Show the initialization messages for the queues, event group, and mutex in the serial monitor.
3. Turn the rotary encoder to move through the temperature, humidity, light, and motion display modes.
4. Change the DHT22 temperature below 18 °C and above 30 °C to show the buzzer alarm, then return it to the normal range.
5. Change the LDR light level and show the light percentage on the OLED.
6. Stop the PIR motion and wait 15 seconds to show the OLED turning off (INACTIVE).
7. Trigger motion again to show the OLED turning back on (ACTIVE).

Supporting evidence is available in the [test plan](docs/test-plan.md) and the [architecture documentation](docs/architecture/README.md).

## Project Status

Implementation, simulation testing, and documentation are complete, subject to the documented limitations.
