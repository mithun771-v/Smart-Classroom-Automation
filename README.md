# Smart-Classroom-Automation
ESP32-Based Smart Classroom Fan And Light Automation
Smart Classroom Fan and Light Automation

1. Introduction

Smart Classroom Fan and Light Automation is an ESP32-C3-based project designed to automate classroom fans and lights. The main aim of this project is to reduce electricity wastage and create a comfortable learning environment.

2. Problem Statement

In traditional classrooms, fans and lights are operated manually. Sometimes, electrical appliances remain ON even when they are not required. This leads to unnecessary electricity consumption.

Our project provides an automated solution to this problem.

3. Objectives

- To automate classroom fan and light operations.
- To reduce unnecessary electricity consumption.
- To detect human movement inside the classroom.
- To monitor temperature and humidity.
- To detect surrounding light intensity.
- To improve classroom comfort and energy efficiency.

4. Hardware Components

1. ESP32-C3 Super Mini
2. DHT11 Temperature and Humidity Sensor
3. PIR Motion Sensor
4. LDR Light Sensor
5. Two-Channel 5V Relay Module
6. 5V DC Fan
7. 5V LED Light
8. Breadboard and Jumper Wires
9. 5V Power Supply

5. Working Principle

The ESP32-C3 acts as the main controller of the system.

The PIR sensor detects human movement inside the classroom.

The LDR sensor measures the surrounding light intensity and helps control the classroom light.

The DHT11 sensor measures temperature and humidity. Based on the programmed temperature conditions, the fan is controlled automatically.

The relay module acts as an electronic switch to control the fan and light.

6. Features

- Automatic fan control.
- Automatic light control.
- Human motion detection.
- Temperature and humidity monitoring.
- Light intensity detection.
- Reduced manual operation.
- Energy-efficient classroom automation.

7. Software Requirements

- Arduino IDE
- ESP32 Board Package
- Embedded C / Arduino Programming

8. Applications

- Smart classrooms
- Schools and colleges
- Offices
- Meeting rooms
- Smart buildings

9. Advantages

- Helps reduce electricity wastage.
- Provides automatic appliance control.
- Reduces manual switching.
- Improves classroom convenience.
- Supports energy-efficient environments.

10. Future Enhancements

- Mobile application integration.
- Real-time monitoring through IoT.
- Maintenance notifications.
- Cloud-based data monitoring.
- Advanced energy consumption tracking.

11. Conclusion

The Smart Classroom Fan and Light Automation project demonstrates how embedded systems and sensors can be used to create a smart classroom environment. By automating fans and lights, this system helps improve convenience and supports efficient electricity usage.

12. Project Repository

This repository contains the Arduino source code and project documentation for the Smart Classroom Fan and Light Automation system.

Controller: ESP32-C3 Super Mini
Programming Platform: Arduino IDE
Project Domain: Embedded Systems and Automation



13. Hardware Prototype

The following image shows our Smart Classroom Fan and Light Automation hardware prototype.

The prototype consists of an ESP32-C3 controller, sensors, a relay module, a DC fan and an LED light. These components work together to demonstrate automatic classroom appliance control.

Project Hardware Setup

"Smart Classroom Automation Hardware" (project-hardware.jpg)
