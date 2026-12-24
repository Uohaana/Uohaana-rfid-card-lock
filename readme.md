# RFID Card Lock

## What is this project?

This project was created for my apartment.

## How does it work?

This is a hardware project that uses an RFID card to unlock the door. When a valid card is detected, the green LED lights up and the servo opens the lock. After ten seconds, the servo returns to its original position and locks the door, the green LED turns off, and the red LED lights up.

![How it works](how-it-works.png)

## How did I make this project?

### Hardware

I used the following hardware parts:

- 2 × ESP32-C3 Super Mini boards
- 2 × 0.96-inch OLED displays
- 1 × MAX30102 sensor
- 2 × small perf boards
- 2 × 2-pin push buttons
- 2 × passive buzzers
- 2 × red LEDs
- 2 × 100-ohm resistors

### Software, code, and libraries

I used:

- PlatformIO
- SPI
- MFRC522
- ESP32Servo

## How can I try this project?

You can try it yourself by building it using this diagram:

### Wiring diagram

![Wiring diagram](esp32_c3_rfid_servo_wiring.png)

### Code

The device can be programmed using [`main.cpp`](main.cpp).

### Found a bug?

If you find a bug, contact me at [yohananashaat@gmail.com](mailto:yohananashaat@gmail.com) or 
Check out [my portfolio](https://uu-portfolio.vercel.app) for more details.
