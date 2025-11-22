Arduino Obstacle-Avoiding Robot 🚗🟦

An autonomous obstacle-avoiding robot built using Arduino Uno, HC-SR04 ultrasonic sensor, and L298N dual H-bridge motor driver.
This is the first stable and fully working version of the robot, featuring:

Smooth acceleration ramp

Active braking (reverse pulse)

Automatic alternating turns

Simple distance-based logic

Clean, modular Arduino code

📂 Repository Structure
arduinoObstacleAvoidingRobot/
│
├── code/
│   └── sketch.ino          # Main Arduino code
│
├── docs/
│   └── WIRING.md           # Wiring diagrams + power notes
│
├── schematics/             # (Optional) Put diagrams or photos here
│
├── LICENSE                 # MIT License
└── README.md               # This file

🛠️ Hardware Used
Component	Quantity	Notes
Arduino Uno	1	Main controller
L298N Motor Driver	1	Drives both DC motors
HC-SR04 Ultrasonic Sensor	1	Distance measurement
DC Motors + Wheels	2	Connected to L298N
External Battery (7.8–12V)	1	Powers L298N + Arduino VIN
Jumper Wires	—	Standard male–male

📌 The ultrasonic sensor is powered from Arduino 5V, not from the L298N.

📌 Motors are powered from the external battery through L298N 12V input.

⚡ Power & Wiring Summary

A detailed wiring guide is in:
👉 docs/WIRING.md

Main points:

Battery → L298N “12V” input

L298N 5V regulator → Arduino VIN

L298N OUT1/OUT2 → Left Motor

L298N OUT3/OUT4 → Right Motor

Trig → D10

Echo → D11 (with timeout)

All grounds MUST be connected together

🚀 Features
✔ Smooth Acceleration Ramp

Prevents sudden jerks and motor overcurrent.

✔ Active Braking

A short reverse pulse stops momentum quickly:

backward(160);
delay(250);
stopMotors();

✔ Automatic Alternating Turns

When an obstacle is detected, the robot turns right or left alternately to avoid getting stuck.

✔ Distance-Based Obstacle Detection

Using HC-SR04 with a 20 ms timeout for safety.

✔ Clean, Modular Code

Motor logic is abstracted into helper functions (forward(), backward(), turnLeft() etc.)

📌 How It Works

Robot reads distance using HC-SR04.

If distance is greater than 30 cm, robot accelerates smoothly.

If distance becomes < 30 cm, robot:

active brakes

turns (right or left, alternating)

resets speed ramp

Loop repeats every 80 ms (non-blocking timing).

🧪 Serial Monitor Output

The program prints live distance readings over Serial:

Distance: 45 cm
Distance: 48 cm
Distance: 32 cm
Distance: 18 cm  <-- obstacle detected

▶️ Getting Started
1) Clone the repo
git clone https://github.com/<your-username>/arduinoObstacleAvoidingRobot.git
cd arduinoObstacleAvoidingRobot

2) Open the Arduino sketch
code/sketch.ino

3) Select your board & port

Tools → Board → Arduino Uno

Tools → Port → /dev/cu.usbmodem…

4) Upload → Run

Place robot on floor and turn on the battery pack.

📷 Photos, Diagrams & Videos

Place any images or videos inside:

schematics/


Then you can embed them inside the README like:

![Robot Photo](schematics/robot.jpg)

📝 License

This project is licensed under the MIT License.
See LICENSE for details.

👤 Author

Victor Manuel Tapias Serna
Electrical Engineer & Robotics Enthusiast
GitHub: https://github.com/vicman7