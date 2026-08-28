# Smart IV Monitoring System

## Project Overview
The Smart IV Monitoring System is an IoT-based prototype designed to monitor the approximate level of an IV fluid container using a load-cell sensor and an ESP32. The system displays the monitored value on a local Wi-Fi dashboard and activates an alert when the configured threshold is reached.

## Important Safety Disclaimer
This is an educational prototype only. It is not a certified medical device and must not be used for clinical diagnosis, treatment, or unsupervised patient care.

## Features
- IV container weight monitoring
- Low-level threshold alert
- Local Wi-Fi dashboard
- Real-time data refresh
- Buzzer/alert output
- LED status indication

## Hardware Components
- ESP32 development board
- HX711 load-cell amplifier
- Load cell
- Buzzer
- LED
- Resistor
- Jumper wires
- Suitable power supply

## Project Structure
Smart-IV-System/
- Smart_IV_System.ino
- README.md
- circuit-details.md
- required libraries.txt

## How It Works
1. The load cell measures the load applied by the IV container.
2. The HX711 converts the load-cell signal into a digital value.
3. The ESP32 processes the reading.
4. The value is shown on a local web dashboard.
5. When the configured threshold is reached, the alert output and LED are activated.

## Setup
1. Install the ESP32 board package in Arduino IDE.
2. Connect the hardware according to `circuit-details.md`.
3. Enter your Wi-Fi name and password in the `.ino` file.
4. Calibrate the load cell and update `calibrationFactor`.
5. Adjust `lowThreshold` according to the prototype requirements.
6. Upload the program to the ESP32.
7. Open the IP address shown in Serial Monitor.

## Future Improvements
- Mobile application
- Cloud dashboard
- SMS/email alerts
- Battery backup
- Multiple IV monitoring
- Historical data logging

## Author
Rasmi Ranjan Sahoo

## License
Created for educational and research purposes.
