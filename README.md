# Smart People Counting and Distance Monitoring System

## Project Overview
This project uses an ESP32 development board and an HC-SR04 ultrasonic sensor to detect passing objects, count each detection, and measure the distance.

A hand is used as a substitute for a person in this prototype.

## Components Required
- ESP32 DevKit V1 (ESP-WROOM-32)
- HC-SR04 Ultrasonic Sensor
- Jumper Wires

## Features
- Automatic object detection
- People counting (one hand = one person)
- Real-time distance measurement
- Detection status monitoring
- Serial Monitor output

## Working Principle
The HC-SR04 ultrasonic sensor measures the distance between itself and an object using ultrasonic waves.

When a hand enters the predefined detection range, the ESP32 registers one detection and increments the counter. A detection lock prevents repeated counting while the hand remains in front of the sensor.

## Hardware Connections
| HC-SR04 | ESP32 |
|---|---|
| VCC | VIN / 5V |
| GND | GND |
| TRIG | GPIO 5 |
| ECHO | GPIO 18 (through voltage divider) |

**Note:** The HC-SR04 Echo output is typically 5V. Use a voltage divider to reduce it to a safe 3.3V level for the ESP32.

## Software
- Arduino IDE
- ESP32 Board Package
- Embedded C/C++ (Arduino framework)

## Project Status
Prototype development.

## Future Improvements
- Display the count on an OLED screen.
- Add Wi-Fi-based monitoring.
- Store counting data online.
- Improve detection accuracy.

## Author
Add your name here.
