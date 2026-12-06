# Real-Time Multisensor Room Monitoring System

## Project Overview

The Real-Time Multisensor Room Monitoring System is an ESP32-based room monitoring project developed using C++, ESP-IDF, and native FreeRTOS APIs. It is designed for simulation using the Wokwi platform.

The system monitors environmental conditions and room activity using a DHT22 temperature and humidity sensor, a photoresistor (LDR), and a PIR motion sensor. Users can navigate the displayed information using a rotary encoder, while an SSD1306 OLED presents the monitoring data.

The application is organized into separate FreeRTOS tasks for sensor acquisition, alarm handling, motion monitoring, display management, and user input. Queues, an event group, and a mutex support communication and coordination between tasks.

The system includes temperature-based alarm handling, an ACTIVE/INACTIVE room state mechanism, and periodic sensor acquisition. The project also includes native unit tests for selected hardware-independent logic.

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

- Understand how to develop an ESP32 application using C++, ESP-IDF, and native FreeRTOS APIs.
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
