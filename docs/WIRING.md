# 🔌 Wiring Guide — Obstacle Avoiding Robot

This document describes all electrical connections required for the robot using:

- **Arduino Uno/Nano**
- **L298N Motor Driver**
- **HC-SR04 Ultrasonic Sensor**
- Optional: **SG90 Servo** (for future scanning upgrade)

This wiring layout follows the exact configuration used in your working robot.

---

# 1. Power Connections ⚡

## L298N Power Input
| L298N Pin | Connected To | Notes |
|-----------|--------------|-------|
| **12V / +** | External battery (7.4–8V) | Your setup: 7.8V pack |
| **GND** | Battery GND | Must be shared with Arduino GND |
| **5V OUT** | *Not used* | Do **not** power Arduino from this pin |

## Arduino Power Input
| Arduino Pin | Source |
|-------------|--------|
| **VIN** | Powered from L298N 12V input (via battery) |
| **GND** | Common ground with L298N |

⚠️ **Important:**  
Your configuration uses the battery → L298N → VIN on Arduino. This is correct and safe.

---

# 2. Motor Driver (L298N ↔ Arduino) 🔧

| L298N Pin | Arduino Pin | Motor |
|-----------|-------------|--------|
| ENA | **9** | Left motor PWM |
| IN1 | **8** | Left motor direction |
| IN2 | **7** | Left motor direction |
| ENB | **3** | Right motor PWM |
| IN3 | **5** | Right motor direction |
| IN4 | **4** | Right motor direction |

### Motor Outputs
| L298N Output | Connected To |
|--------------|-------------|
| OUT1 / OUT2 | Left DC Motor |
| OUT3 / OUT4 | Right DC Motor |

---

# 3. Ultrasonic Sensor (HC-SR04) 🛰️

| HC-SR04 Pin | Arduino Pin | Notes |
|-------------|--------------|-------|
| VCC | **5V** | Powered from Arduino 5V |
| GND | **GND** | Common ground |
| TRIG | **10** | Output from Arduino |
| ECHO | **11** | Input to Arduino |

⚠️ HC-SR04 works safely with Arduino 5V logic.  
⚠️ Distance measurement uses pulseIn(ECHO).

---

# 4. Optional Servo (SG90) — FOR FUTURE USE 🔄

You already prepared wiring to support it.

| Servo Wire | Arduino Pin | Notes |
|------------|-------------|-------|
| **Signal (Yellow/Orange)** | **D6** | PWM pin |
| **VCC (Red)** | **5V** | Use Arduino 5V |
| **GND (Brown/Black)** | **GND** | Shared ground |

⚠️ SG90 draws little current, safe to power from Arduino 5V.

---

# 5. Wiring Diagram (Text-Based) 🖼️

External Battery (7.8V)
│
▼
┌──────────┐
│ L298N │
│ │
│ 12V ◀── Battery +
│ GND ◀── Battery -
│ 5V OUT (unused)
│
│ ENA ────── D9
│ IN1 ────── D8
│ IN2 ────── D7
│ ENB ────── D3
│ IN3 ────── D5
│ IN4 ────── D4
│
│ OUT1/OUT2 ── Left Motor
│ OUT3/OUT4 ── Right Motor
└──────────┘

┌──────────┐
│ Arduino │
│ │
│ VIN ◀── from L298N battery input
│ GND ◀── shared GND
│ 5V ─── HC-SR04 VCC
│ D10 ─── HC-SR04 TRIG
│ D11 ─── HC-SR04 ECHO
│ D6 ─── Servo Signal (optional)
└──────────┘

yaml
Copy code

---

# 6. Notes & Best Practices 🧠

### ✔ Common Ground Is Critical
Arduino GND, L298N GND, ultrasonic GND, and servo GND must be connected together.

### ✔ Avoid powering Arduino from L298N 5V
L298N’s 5V regulator is weak and overheats easily.

### ✔ Servo + HC-SR04 load
Both are safe on Arduino 5V.

### ✔ Motor noise
Keep motor wires twisted or short to reduce EMI.

---

# 7. Troubleshooting 🔍

| Issue | Likely Cause | Fix |
|-------|--------------|-----|
| Motors weak or resetting Arduino | Ground loop / low battery | Reconnect GND, charge battery |
| Robot turns randomly | HC-SR04 noise | Add delayMicroseconds(2) (already done) |
| Servo jitter (future) | Power noise | Add 100–220 µF capacitor on 5V–GND |

---

# 8. License

MIT License — free to use and modify.
