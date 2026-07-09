# 📚 Smart Classroom Automation using Arduino UNO

An Arduino-based **Smart Classroom Automation System** that automatically counts students entering and exiting a classroom using dual IR sensors. The system controls classroom power through a relay and displays the current occupancy and power status on a 16×2 I2C LCD.

---

## 📌 Features

- ✅ Automatic student entry and exit counting
- ✅ Bidirectional detection using two IR sensors
- ✅ Real-time occupancy display on 16×2 I2C LCD
- ✅ Automatic power ON when at least one student is present
- ✅ Automatic power OFF after 10 seconds when the classroom becomes empty
- ✅ State-machine logic to prevent false counting
- ✅ Low-cost and energy-efficient classroom automation

---

## 🛠 Hardware Requirements

| Component | Quantity |
|-----------|----------|
| Arduino UNO | 1 |
| IR Obstacle Sensors | 2 |
| 16×2 I2C LCD Display | 1 |
| 5V Relay Module | 1 |
| Breadboard | 1 |
| Jumper Wires | As Required |
| USB Cable | 1 |

---

## 🔌 Circuit Connections

### IR Sensors

| Sensor | Arduino Pin |
|---------|-------------|
| Entry Sensor OUT | D10 |
| Exit Sensor OUT | D11 |
| VCC | 5V |
| GND | GND |

### Relay Module

| Relay Pin | Arduino |
|-----------|----------|
| IN | D4 |
| VCC | 5V |
| GND | GND |

### I2C LCD

| LCD Pin | Arduino UNO |
|----------|-------------|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

---

## ⚙ Working Principle

1. The Entry IR sensor detects a person entering.
2. The Exit IR sensor confirms the movement direction.
3. The student count increases by one.
4. The relay turns ON, supplying power to classroom equipment.
5. When a student exits, the count decreases.
6. If the count reaches zero, a 10-second timer starts.
7. After the timer expires, the relay turns OFF automatically to save energy.
8. The LCD continuously displays:
   - Current student count
   - Power status (ON/OFF)

---

## 🧠 Algorithm

```
Start

Initialize LCD, Relay and Sensors

Repeat Forever

    Read Entry Sensor
    Read Exit Sensor

    If Entry Sensor triggers first
        Wait for Exit Sensor
        Increment Count
        Turn Relay ON

    Else If Exit Sensor triggers first
        Wait for Entry Sensor
        Decrement Count

        If Count == 0
            Start 10-second Timer

    If Timer expires and Count == 0
        Turn Relay OFF

    Display Count and Power Status

End
```

---

## 📂 Project Structure

```
Smart-Classroom-Automation/
│
├── Smart_Classroom.ino
├── README.md
├── Circuit_Diagram.png
└── Images/
    ├── Working.jpg
    └── LCD_Output.jpg
```

---

## 📷 Circuit Diagram

> Add your circuit image here.

Example:

```
Images/Circuit_Diagram.png
```

---

## 📸 Project Output

- Student Count displayed on LCD
- Relay turns ON when students are present
- Relay turns OFF automatically after 10 seconds when the room is empty

---

## 💻 Software Used

- Arduino IDE
- Embedded C (Arduino)
- Wire Library
- LiquidCrystal_I2C Library

---

## 📚 Libraries Used

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
```

Install the **LiquidCrystal_I2C** library from the Arduino Library Manager before uploading the code.

---

## 🚀 Future Improvements

- IoT monitoring using ESP32
- Mobile application for occupancy tracking
- Firebase cloud database integration
- Attendance logging
- Buzzer for unauthorized entry detection
- Automatic fan/light speed control based on occupancy

---

## 🎯 Applications

- Smart Classrooms
- Libraries
- Offices
- Conference Rooms
- Laboratories
- Meeting Halls
- Energy Management Systems

---

## 👨‍💻 Author

**Gunjan Tajane**

Bachelor of Engineering (Electronics & Telecommunication)

Interested in Embedded Systems, IoT, and Electronics Design.

---

## ⭐ If you found this project useful

Please consider giving this repository a **Star ⭐**.
