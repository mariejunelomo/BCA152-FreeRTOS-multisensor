# Real-Time Multisensor Room Monitoring System

## Project Overview

The Real-Time Multisensor Room Monitoring System is an ESP32-based room monitoring project developed using C++, ESP-IDF, and native FreeRTOS APIs. It is designed for simulation using the Wokwi platform.

The system monitors environmental conditions and room activity using a DHT22 temperature and humidity sensor, a photoresistor (LDR), and a PIR motion sensor. Users can navigate the displayed information using a rotary encoder, while an SSD1306 OLED presents the monitoring data.

The application is organized into separate FreeRTOS tasks for sensor acquisition, alarm handling, motion monitoring, display management, and user input. Queues, an event group, and a mutex support communication and coordination between tasks.

The system includes temperature-based alarm handling, an ACTIVE/INACTIVE room state mechanism, and periodic sensor acquisition. The project also includes native unit tests for selected hardware-independent logic.
