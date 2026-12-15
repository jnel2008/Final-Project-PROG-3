# Programming 3 (`243-CD3-HR`) — Smart Authentication System

> **Instructions for Students:** Rename this file to `README.md` in the root of your GitHub repository and replace all `[bracketed placeholders]` with your own project details. Keep it clean, accurate, and easy to read!

---

## 1. Student Information

| Field | Details |
| :--- | :--- |
| **Student Name** | `Jackson Nelson` |
| **Course & Semester** | Programming 3 (`243-CD3-HR`) — Fall 2026 |
| **Board & Framework** | ESP32-S3-DevKitC-1 (ESP-IDF in VS Code, C / FreeRTOS) |

---

## 2. Project Overview

*(Write 3–4 concise sentences describing what your system does: 4-digit keypad authentication, RGB LED indicators, shared I²C bus on GPIO 38/37 with MPU-6050 and 5 V LCD1602 using a 2N7000 MOSFET level shifter, and multi-file HAL firmware.)*

What this project is, is a small keypad based authentication system built on the ESP-32 S3. it features a 4x4 grid keypad, and LCD screen, an IMU, and an RGB LED. The project works by using I2C for communicating with devices (the LCD and the IMU), GPIO pins for controlling the LED and keypad, and uses 2 MOSFETs for converting 3.3V logic to 5V logic for the LCD screen. Based upon the users inputs

---

## 3. Hardware Components & GPIO Pinout

Fill in the exact GPIO pins you used on your ESP32-S3-DevKitC-1:

| Component | Pin / Signal | ESP32-S3 GPIO | Power / Notes |
| :--- | :--- | :--- | :--- |
| **Shared I²C Bus** | SDA (3.3 V side) | `GPIO 38` | Shared by MPU-6050 (`0x68`) & 2N7000 Level Shifter (`SDA_3V3`) |
| **Shared I²C Bus** | SCL (3.3 V side) | `GPIO 37` | Shared by MPU-6050 (`0x68`) & 2N7000 Level Shifter (`SCL_3V3`) |
| **MPU-6050 (I²C)** | VCC / GND | — | `3.3 V` / `GND` (Address: `0x68`, AD0 → GND) |
| **LCD1602 (I²C)** | VCC / GND / SDA_5V / SCL_5V | via 2N7000 | `5 V` / `GND` (Address: `0x27`) |
| **2N7000 Level Shifter** | 2× 2N7000 + 4× 10 kΩ | `GPIO 38 / 37` | Gate → `3.3 V`, Source → `3.3 V` side, Drain → `5 V` side |
| **RGB LED** | Red | `GPIO 4` | 220–330 Ω resistor (`Common Anode`) |
| **RGB LED** | Green | `GPIO 5` | 220–330 Ω resistor |
| **RGB LED** | Blue | `GPIO 5` | 220–330 Ω resistor |
| **4×4 Keypad** | Row 1 – Row 4 | `GPIO 17, 13, 8, 3]` | `configured to use pullup resistors` |
| **4×4 Keypad** | Col 1 – Col 4 | `GPIO 40, 9, 10, 11` | `configured to use pullup resistors` |

---

## 4. Firmware Architecture (Multi-File HAL)

Briefly list the `.h` and `.c` files inside your `main/` folder and what each module handles:

- `main/main.c` — `[e.g., System startup, main loop, PIN verification and state coordination]`
- `main/[keypad_hal.h / .c]` — `[e.g., 4x4 keypad GPIO initialization and key scanning]`
- `main/[i2c_devices.h / .c]` — `[e.g., Shared I2C init on GPIO 38/37, MPU-6050 reads, LCD1602 display helpers]`
- `main/[rgb_hal.h / .c]` — `[e.g., RGB LED color helper functions (Red, Green, Blue, Off)]`
- `main/CMakeLists.txt` — Registers all `.c` source files for ESP-IDF compilation.

---

## 5. Circuit Photo

> Upload a clear, well-lit photo of your wired breadboard (showing the ESP32-S3, 2N7000 level shifter, LCD1602, MPU-6050, RGB LED, and Keypad) into an `images/` folder in your repo and update the filename below.

![Breadboard Circuit](images/circuit.jpg)

---

## 6. How to Build & Flash

1. Open this project folder in **VS Code** with the **ESP-IDF Extension**.
2. Set target to **`esp32s3`**.
3. Run **Build**, **Flash**, and **Monitor** (`idf.py build flash monitor`).

---

## 7. Quick Test Summary & Reflection

- **Tests Passed:** ` 3 / 8 test cases passed — see Student Worksheet on Lea`
- **Biggest Challenge Solved:** `Not challenge solved, but challenges in troubleshooting the I2C issues with the circuit, see worksheet on Lea`
- **Key Takeaway:** `What the main thing i learned was how to use different devices across the same I2C bus on the ESP-32. Additionally, i also learned how to get other, non I2C devices to communicate with each other`
