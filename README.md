# Smart-MedBox-Arduino
A simulated Arduino-based medicine reminder system using an RTC module, LCD display, buzzer, and LEDs to provide timely medication alerts and user confirmation.

# 💊 Smart MedBox – Medicine Reminder System
## 📌 Project Overview
Smart MedBox is a simple medicine reminder system developed using Arduino UNO R3.
The main goal is to remind users when it is time to take their medication through visual and sound alerts.
## ⚙️ How It Works
- The RTC DS3231 keeps track of the current time.
- The LCD 16x2 displays the time and reminder information.
- When the scheduled reminder time arrives:
  - 🔴 The red LED turns ON.
  - The buzzer sounds to alert the user.
- When the user presses the **TAKEN** button:
  - The buzzer stops.
  - 🟢 The green LED turns ON as confirmation.
- Push buttons allow the user to adjust the reminder time.
## 🧰 Components Used
- Arduino UNO R3
- RTC DS3231
- LCD 16x2 with I2C
- KY-006 Passive Buzzer
- 2N3904 NPN Transistor
- 3 Push Buttons
- Red and Green LEDs
- Resistors
- Breadboard
- Jumper Wires
## 🛠️ Tools
- Arduino IDE
- Simscuit (Circuit Simulation)
## 🎯 What I Learned
- Arduino programming
- Working with RTC modules
- LCD interfacing using I2C
- Using push buttons and LEDs
- Controlling a buzzer
- Basic electronic circuit design and troubleshooting
## ⚠️ Note
This project was developed and tested through simulation. It is an educational prototype and not a certified medical device.
## 🚀 Future Improvements
- Add multiple medication reminders.
- Add Wi-Fi notifications.
- Improve the user interface.
---
**A learning project in Embedded Systems.**
