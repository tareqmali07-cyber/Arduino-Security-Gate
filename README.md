# 🔒 Arduino Security Gate System

An embedded security gate system built with **Arduino Uno**. The system features user authentication via a 4x4 Keypad, visual and audible status feedback, automated gate operation using a Servo motor, and a security lockout mechanism after multiple failed password attempts.

## 🎬 Project Demo

![System Demo](schematics/demo.gif)

---

## 📌 Features

* **PIN Authentication**: 4-digit PIN entry with input masking (`****`).
* **Automated Servo Gate**: Rotates 90° upon entering the correct PIN and automatically closes after 5 seconds.
* **Security Lockout Mechanism**: After **3 consecutive failed attempts**, the system locks down for **15 seconds** with visual (LED) and audible (Buzzer) alarm indicators.
* **Interactive Display**: Real-time status updates provided on a 16x2 I2C LCD screen.
* **Keypad Controls**:
  * `0-9`: Digit input
  * `#`: Submit PIN
  * `*`: Clear/Reset input

> The PIN in the sketch (`1234`) is a demo value stored in the code. Change it before using the project.

---

## 🛠️ Hardware Requirements

| Component | Quantity | Notes |
| :--- | :--- | :--- |
| **Arduino Uno** | 1 | Microcontroller Board |
| **4x4 Matrix Keypad** | 1 | User Input Interface |
| **LCD 16x2 (with I2C Module)** | 1 | Display Output (`0x27` address) |
| **SG90 Servo Motor** | 1 | Gate Actuator |
| **Red LED** | 1 | Error & Lockout Indicator |
| **Green LED** | 1 | Access Granted Indicator |
| **Active Buzzer** | 1 | Audible Feedback & Alarm |
| **220Ω Resistors** | 2 | Current Limiters for LEDs |
| **Breadboard & Jumper Wires** | — | Circuit Connections |

---

## 🔌 Circuit Pinout Connections

### **1. Keypad 4x4**
* **Rows (1 - 4)** → Arduino Pins **`6`, `7`, `8`, `9`**
* **Columns (1 - 4)** → Arduino Pins **`10`, `11`, `12`, `13`**

### **2. I2C LCD 16x2**
* **VCC** → **`5V`**
* **GND** → **`GND`**
* **SDA** → Analog Pin **`A4`**
* **SCL** → Analog Pin **`A5`**

### **3. Actuators & Indicators**
* **Servo Motor (Signal)** → Digital Pin **`5`**
* **Red LED** → Digital Pin **`2`** (via 220Ω resistor)
* **Green LED** → Digital Pin **`3`** (via 220Ω resistor)
* **Active Buzzer** → Digital Pin **`4`**

---

## 📐 Circuit Diagrams & Setup

| 2D Schematic (Tinkercad) | Real Hardware Setup |
| :---: | :---: |
| ![2D Circuit](schematics/circuit_diagram.jpg) | ![Real Setup](schematics/circuit_real.jpeg) |

* 📄 Download Bill of Materials: [components.csv](schematics/components.csv)
* 🌐 Live Simulation: [Tinkercad](https://www.tinkercad.com/things/9ikzgrcffHO-arduino-security-gate) 

---

## 📂 Project Structure

```text
Arduino-Security-Gate/
├── .gitignore
├── README.md
├── src/
│   └── main/
│       └── main.ino
└── schematics/
    ├── circuit_diagram.jpg
    ├── circuit_real.jpeg
    ├── components.csv
    ├── demo.gif
    ├── demo.mp4
    └── simulation_link.txt
```
---

## 🚀 How to Run & Setup

1. **Hardware Assembly**: Connect all hardware components according to the **Circuit Pinout Connections** table above.
2. **Install Required Libraries**: Open **Arduino IDE**, navigate to **Tools > Manage Libraries**, and install the following:
   * `Keypad` (by Mark Stanley, Alexander Brevig)
   * `LiquidCrystal_I2C` (by Frank de Brabander)
3. **Upload Code**:
   * Connect your Arduino Uno board to your computer via USB.
   * Open `src/main/main.ino` in Arduino IDE.
   * Select **Arduino Uno** and your corresponding **COM Port** under **Tools**.
   * Click **Upload**.
4. **Tinkercad Simulation**: You can test and inspect the live circuit online in [Tinkercad](https://www.tinkercad.com/things/9ikzgrcffHO-arduino-security-gate).

---

## 💻 Source Code

The full sketch is in [`src/main/main.ino`](src/main/main.ino).
