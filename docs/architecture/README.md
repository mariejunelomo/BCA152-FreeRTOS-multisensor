# Architecture Documentation

Real-Time Multisensor Room Monitoring System (BCA152 Laboratory Activity 1) on an ESP32 DevKit C V4 with ESP-IDF 6.0.1 and FreeRTOS, simulated in Wokwi.

| Diagram | File |
|---|---|
| System block diagram | [system-block-diagram.png](system-block-diagram.png) |
| Wokwi wiring diagram | [hardware-wiring-diagram.png](hardware-wiring-diagram.png) |
| FreeRTOS task architecture | [freertos-task-architecture.png](freertos-task-architecture.png) |
| Data-flow diagram | [data-flow-diagram.png](data-flow-diagram.png) |

## Pin mapping

| Device | Device pin | ESP32 pin | Note |
|---|---|---|---|
| DHT22 | SDA (data) | GPIO4 | Read with a timing-based GPIO routine |
| Photoresistor (LDR) | AO | GPIO34 | ADC1 channel 6, converted to 0-100 % |
| PIR motion sensor | OUT | GPIO27 | Digital input, polled every 100 ms |
| KY-040 rotary encoder | CLK | GPIO32 | Polled every 10 ms |
| KY-040 rotary encoder | DT | GPIO33 | Rotation direction |
| KY-040 rotary encoder | SW | GPIO25 | Configured as input, not used yet |
| SSD1306 OLED | SDA | GPIO21 | I2C, address 0x3C |
| SSD1306 OLED | SCL | GPIO22 | I2C clock |
| Buzzer | Pin 2 | GPIO26 | Pin 1 to GND |

All modules take VCC from the ESP32 3V3 pin and share its GND. The circuit is defined in `diagram.json`.

## FreeRTOS tasks

| Task | Stack | Priority | Role |
|---|---|---|---|
| `SensorTask` | 4096 | 2 | Reads the DHT22 and LDR every 2 s with `vTaskDelayUntil()` and sends each reading to `sensorQueue` and `alarmQueue` |
| `AlarmTask` | 3072 | 2 | Waits on `alarmQueue` and turns the buzzer on below 18 °C or above 30 °C |
| `MotionTask` | 4096 | 3 | Polls the PIR every 100 ms and switches between ACTIVE and INACTIVE after 15 s without motion |
| `DisplayTask` | 4096 | 1 | Sole owner of the OLED; shows the selected mode and turns the display off when INACTIVE |
| `InputTask` | 4096 | 3 | Polls the encoder every 10 ms and sends the selected display mode |

## Communication objects

| Object | Type | From | To |
|---|---|---|---|
| `sensorQueue` | Queue, 5 x `SensorData` | `SensorTask` | `DisplayTask` |
| `alarmQueue` | Queue, 5 x `SensorData` | `SensorTask` | `AlarmTask` |
| `displayModeQueue` | Queue, 1 x `DisplayMode` (overwrite) | `InputTask` | `DisplayTask` |
| `motionQueue` | Queue, 1 x `bool` (overwrite) | `MotionTask` | `DisplayTask` |
| `stateQueue` | Queue, 1 x `SystemState` (overwrite) | `MotionTask` | `DisplayTask` |
| `systemEventGroup` | Event group: `EVENT_ACTIVE`, `EVENT_MOTION`, `EVENT_ALARM` | `MotionTask`, `AlarmTask` | Any task |
| `serialMutex` | Mutex | All tasks through `safe_printf()` | Serial output |

## Display modes

The encoder moves through four modes in order, with wraparound in both directions: TEMPERATURE, HUMIDITY, LIGHT, MOTION.
