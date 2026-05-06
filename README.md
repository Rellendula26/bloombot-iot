# BloomBot IoT

An interactive IoT-powered robotic flower system built using Arduino, Blynk, servo motors, sensors, and wireless communication.

## Overview

BloomBot is a physical computing and embedded systems project that explores expressive robotics through motion, light, and remote interaction. The system allows users to wirelessly interact with a robotic flower that responds dynamically using servo-driven petal movement, LED signaling, and proximity sensing.

The project combines IoT infrastructure, embedded programming, actuator control, and sensor integration into a unified interactive hardware experience.

## Features

- WiFi-enabled IoT control using Blynk
- Servo-driven flower petal animations
- Real-time remote interaction
- LCD text display system
- Ultrasonic proximity sensing
- Morse-code LED communication
- Multi-servo synchronized movement
- Wireless hardware control pipeline

## Hardware

- Arduino UNO R4 WiFi
- Servo motors
- Ultrasonic distance sensor
- I2C LCD display
- LEDs
- Breadboard prototype system
- External power supply

## Software

- Arduino C++
- Blynk IoT platform
- WiFiS3 networking
- Servo control systems
- Sensor-based event logic
- LCD I2C communication

## System Architecture

The system operates through a wireless interaction pipeline:

1. User input is transmitted remotely through Blynk
2. Arduino processes incoming commands
3. Servo motors animate the flower petals
4. LCD displays messages/status updates
5. LEDs communicate through Morse-code signaling
6. Ultrasonic sensing enables environmental interaction

## Challenges

Some of the primary engineering challenges included:

- Stabilizing multi-servo power delivery
- Managing concurrent actuator behavior
- Debugging wireless IoT connectivity
- Handling TFT/LCD communication reliability
- Synchronizing physical motion with user interaction
- Managing real-time hardware state transitions

## Future Improvements

- Emotion-responsive motion behaviors
- AI-based sentiment analysis integration
- Battery-powered handheld enclosure
- Smoother servo interpolation
- Mobile app UI redesign
- Speech/audio interaction support
- 3D printed flower chassis
- Expanded environmental sensing

## Demo

(https://devpost.com/software/bloombot-8syfva?_gl=1*1vu6l1u*_gcl_au*MTU2NTIwNzE3NS4xNzc4MDQ4NTYz*_ga*Nzg2MTAwMjAwLjE3NzgwNDg1NjM.*_ga_0YHJK3Y10M*czE3NzgwNDg1NjIkbzEkZzAkdDE3NzgwNDg1NjIkajYwJGwwJGgw)
Associated Skit : https://www.youtube.com/watch?v=D3Kk4IFN1ps

## Author

Ritvik Ellendula
