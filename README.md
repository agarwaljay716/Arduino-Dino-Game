# 🦖 Arduino Dino Game

A mini Chrome Dinosaur-inspired game built using Arduino Uno, a 16×2 I2C LCD and a push button.

## 🎮 Project Overview

This project recreates the classic Chrome Dino game on a small LCD display. The player controls a dinosaur that must jump over randomly generated cactus obstacles to survive and increase the score.

## 🛠️ Hardware Components
- Arduino Uno
- 16×2 I2C LCD
- Push Button
- Jumper Wires
- Breadboard

## ⚙️ Features
- Custom LCD characters for dinosaur and cactus
- Button-controlled jumping
- Random single, double and triple cactus obstacles
- Collision detection
- Score tracking
- Increasing game difficulty
- Game Over and restart functionality

## 🔌 Connections

| Component | Arduino Pin |
|---|---|
| LCD SDA | A4 |
| LCD SCL | A5 |
| LCD VCC | 5V |
| LCD GND | GND |
| Push Button | D2 and GND |

## 📚 Libraries Required
- Wire.h
- LiquidCrystal_I2C.h

## 🚀 Getting Started
1. Download or clone this repository.
2. Install the required LCD library.
3. Open `Dino.ino` in Arduino IDE.
4. Connect the components according to the wiring table.
5. Upload the code to Arduino Uno.
6. Press the button and start playing!

## 👨‍💻 Contributors
- Jay Agarwal
- Hardik Mishra

## 🙌 Acknowledgement
Special thanks to InnoGeeks for introducing us to the IoT domain and helping us learn practical electronics and hardware development.

## 📄 License
This project is available under the MIT License.
