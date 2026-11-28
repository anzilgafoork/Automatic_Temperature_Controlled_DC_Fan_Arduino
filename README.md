# Automatic Temperature-Controlled DC Fan Using Arduino UNO

Developed an **Automatic Temperature-Controlled DC Fan using Arduino UNO** as an electronics and embedded systems project to demonstrate the practical application of automation, temperature sensing, and motor control.

The project is designed to automatically control the speed or operation of a 5V DC fan based on the surrounding temperature. A DHT11 temperature and humidity sensor continuously monitors environmental conditions and sends real-time readings to the Arduino UNO. The Arduino processes the sensor data and compares the measured temperature with a predefined threshold. When the temperature exceeds the set limit, the system automatically activates the DC fan through a MOSFET motor driver. When the temperature falls below the threshold, the fan is switched off according to the programmed conditions.

An I2C LCD display is integrated into the system to provide real-time information, including temperature, humidity, and fan operating status. This makes the system user-friendly and allows the user to monitor environmental conditions without connecting the Arduino to a computer.

**Technologies and Components Used:**
- Arduino UNO – Main microcontroller.
- DHT11 Sensor – Temperature and humidity measurement.
- 5V DC Fan – Cooling mechanism.
- MOSFET – Electronic switching and motor control.
- I2C LCD – Real-time data display.
- Arduino IDE – Programming and code development.
- Embedded C/C++ – Programming language.

**Key Learning Outcomes:**

Through this project, I gained practical experience in Arduino programming, sensor interfacing, digital input/output operations, MOSFET-based motor control, LCD interfacing, circuit design, troubleshooting, and hardware integration. I also improved my understanding of how embedded systems interact with real-world sensors and electrical components to perform automated tasks.

**Project Objective:** To develop a simple, cost-effective, and automated cooling system that reduces the need for manual fan operation and demonstrates the fundamentals of smart temperature-based control systems.
