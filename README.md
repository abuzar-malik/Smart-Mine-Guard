# Smart Mine Guard

**ESP32-based wearable environmental monitoring prototype | B.Tech final-year project (2025–2026)**

![ESP32](https://img.shields.io/badge/ESP32-Embedded%20Systems-333333)
![Arduino](https://img.shields.io/badge/Arduino-C%2B%2B-00878F)
![Bluetooth](https://img.shields.io/badge/Bluetooth-Classic-0066CC)
![Status](https://img.shields.io/badge/Status-Academic%20Prototype-orange)

Smart Mine Guard is a helmet-mounted academic prototype that monitors temperature, humidity and relative air-quality sensor readings. It combines local LCD feedback, Bluetooth serial communication and an SOS-pattern buzzer to demonstrate environmental warning logic.

> **Safety notice:** This is a classroom prototype, not certified protective equipment or a calibrated gas detector. Do not use it in a real mine, explosive atmosphere, or to decide whether an environment is safe. The MQ-135 output is a relative index, not a gas-specific concentration in ppm.

## Project prototype

<img src="assets/prototype-front.png" alt="Original helmet prototype with LCD" width="400"> <img src="assets/prototype-top.png" alt="Original helmet prototype with electronics" width="400">

## Features

- ESP32-based sensor data acquisition and threshold-based alerts
- DHT11 temperature and relative humidity monitoring
- MQ-135 analog air-quality sensing (uncalibrated index)
- Live readings on a 16×2 I2C LCD
- Bluetooth Classic serial output to a compatible mobile terminal
- SOS buzzer pattern during threshold events
- Helmet-mounted hardware and adjustable torch

## System architecture

![Block diagram from the project report](assets/block-diagram.png)

The ESP32 reads the sensors, evaluates prototype thresholds, updates the LCD and transmits readings to a paired phone. The buzzer activates during alerts. The firmware waits two seconds between loops; the blocking SOS pattern adds delay during an alert.

## Hardware and software

| Component | Purpose |
| --- | --- |
| ESP32 development board | Main controller and Bluetooth Classic |
| MQ-135 | Analog air-quality signal |
| DHT11 | Temperature and humidity |
| 16×2 I2C LCD | Local display |
| Active buzzer | Audible alert |
| Zero PCB, jumper wires, regulated 5 V supply | Prototype assembly |
| Helmet and adjustable torch | Physical prototype |

Software: Arduino IDE, Arduino ESP32 board package, C/C++, `Wire`, `LiquidCrystal_I2C`, `DHT`, `BluetoothSerial`, and a compatible Bluetooth Classic serial terminal app (e.g. on Android).

## Firmware configuration

| Signal | ESP32 GPIO / setting |
| --- | --- |
| DHT11 data | GPIO13 |
| MQ-135 analog output | GPIO36 (ADC1) |
| Buzzer control | GPIO25 |
| LCD SDA / SCL | GPIO21 / GPIO22 (typical ESP32 defaults; verify board) |
| LCD I2C address | 0x27 |
| Bluetooth device name | SmartMineGuard |

[Original circuit illustration and hardware notes](docs/hardware.md). The illustration is historical, not a verified wiring schematic.

## Demonstration thresholds

| Parameter | Firmware trigger |
| --- | --- |
| Temperature | ≥ 40 °C |
| Relative humidity | ≥ 95% |
| MQ-135 index | ≥ 400 on a mapped 0–1000 scale |

These are demonstration parameters, not validated safety thresholds. The report's results narrative cites 90% humidity while its source code uses 95%; this repository retains the source code setting. The report also lists a DHT11 nominal upper humidity range of 90%, so reliable triggering at 95% is not established.

## Getting started

1. Install Arduino IDE and the `esp32` board package by Espressif Systems.
2. Install a compatible LiquidCrystal I2C library, DHT sensor library and its dependencies (e.g. Adafruit Unified Sensor when using Adafruit DHT).
3. Open `firmware/SmartMineGuard/SmartMineGuard.ino`.
4. Select the original ESP32 board with Bluetooth Classic support and its serial port.
5. Before powering hardware, check signal voltages, wiring and buzzer driver requirements in [hardware notes](docs/hardware.md). Use only a safe bench environment.
6. Verify/compile the sketch, then upload to the board if the bench hardware has been checked.
7. Pair the phone with `SmartMineGuard` and connect using a compatible Bluetooth Classic serial terminal. Observe display and messages in a safe environment; use simulated readings for alarm tests.

The sketch is adapted from Appendix A of the report; it has not been compiled or tested on physical hardware as part of this repository preparation. See [firmware notes](docs/firmware-notes.md) for changes.

## Reported test results

| Test | Reported observation | Evidence |
| --- | --- | --- |
| Normal conditions | Readings visible on phone and LCD | [Screenshot](assets/test-normal.png) |
| Elevated humidity | Warning shown in terminal | [Screenshot](assets/test-humidity.png) |
| Elevated temperature | Warning shown in terminal | [Screenshot](assets/test-temperature.png) |
| Elevated gas index | Theoretical output described in report | No photograph provided |

Screenshots are historical results from the original prototype, not a new validation of the adapted firmware. They use the report's original ppm-like labels, which do not represent calibrated gas measurements.

## Limitations and future improvements

- Limited sensor accuracy and Bluetooth range; no gas-specific identification.
- No verified industrial certification, fail-safe behavior or continuous operation validation.
- Future ideas: calibrated gas-specific sensors, LoRa communication, cloud data logging, wearable health monitoring, improved power supply and enclosure.

## Project team

- Shriraj Dhanraj Badgujar
- Abuzar Aasif Malik
- Danish Ashfaq Rangrez

**Guide:** Prof. Mahesh Manohar Bhat  
**Department:** Electronics and Telecommunication Engineering  
**Institute:** G H Raisoni College of Engineering and Management, Jalgaon  
**University:** Kavayitri Bahinabai Chaudhari North Maharashtra University, Jalgaon

## Documentation and permissions

Based on the Smart Mine Guard final-year project report, especially Chapters 3–5 and Appendix A (printed pages 32–48). Original project images and test screenshots are included for documentation. The full report and certificates are intentionally not bundled; publish them only after reviewing personal information and obtaining team/institute permission. No open-source license has been assigned; agree on licensing with the project team before releasing the code publicly.
