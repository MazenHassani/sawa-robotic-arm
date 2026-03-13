# SAWA — Robotic Arm

A 3-axis robotic arm controlled by a TETRIX PRIZM controller with a DC Motor Expansion module.

Uses TETRIX DC motors for base rotation, shoulder, and elbow joints. The expansion controller adds extra motor channels via I2C daisy chain.

**Built:** 2018

---

## Repository Layout

```
SAWARoboticARM/
  DC_Expansion_Example_1/
    Sketch.cpp        — Main Arduino sketch (arm control + serial interface)
  ArduinoCore/        — Arduino core with TETRIX PRIZM library
```

---

## Hardware

| Component | Details |
|-----------|---------|
| TETRIX PRIZM Main Controller | Onboard motor ports 1–2, encoder support |
| TETRIX DC Motor Expansion Controller | I2C ID = 1 (default), motor ports 1–2 |
| DC Motors × 3 | Base rotation, shoulder joint, elbow joint |
| Power | 12 V battery pack; power daisy-chained to expansion controller |

---

## Motor Channel Map

| Joint | Controller | Port | #define Constant |
|-------|------------|------|-----------------|
| Shoulder | PRIZM (main) | Port 1 | `SHOULDER_MOTOR` |
| Base rotation | PRIZM (main) | Port 2 | `BASE_MOTOR` |
| Elbow | DC Expansion (ID 1) | Port 1 | `ELBOW_MOTOR` |

---

## Wiring — PRIZM + DC Expansion Controller

```
 Battery Pack
     │
     ▼
 PRIZM Controller
  ├── Motor Port 1 ──► Shoulder motor
  ├── Motor Port 2 ──► Base rotation motor
  ├── Expansion Port ──► [I2C data cable] ──► DC Expansion Controller (ID 1)
  └── Motor Power Out ──► [Red/Black power cable] ──► DC Expansion Controller
                                                           │
                                                      Motor Port 1 ──► Elbow motor
```

**I2C Daisy Chain notes:**
- Each DC Expansion Controller needs a unique ID (1–4, default = 1).
- Controllers share the same expansion port data cable.
- Power must be separately daisy-chained via the red/black motor power cable.
- Call `DCController.controllerEnable(ID)` once in `setup()` to initialise each controller.

---

## PRIZM API Reference

### Main controller
```cpp
mainController.setMotorTarget(channel, speed, degrees);
//  channel : motor port on PRIZM (1 or 2)
//  speed   : encoder velocity in counts/s (0–1000)
//  degrees : target rotation in degrees from current zero (positive = forward)
```

### DC Expansion Controller
```cpp
DCController.setMotorTarget(controllerID, channel, speed, degrees);
//  controllerID : I2C address/ID of the expansion controller (1–4)
//  channel      : motor port on that controller (1 or 2)
//  speed        : speed as percentage (0–100)
//  degrees      : target rotation in degrees from current zero
```

---

## Predefined Positions

| Position | Base | Shoulder | Elbow | Purpose |
|----------|------|----------|-------|---------|
| HOME | 0° | 0° | 0° | All joints retracted to resting position |
| PICK | 0° | 120° | 180° | Arm reaches forward/down to grab an object |
| PLACE/DROP | 90° | 60° | 90° | Arm rotated to drop zone, object released |

---

## Serial Commands

Connect at **9600 baud** (e.g. Arduino Serial Monitor, line endings: Newline or None).

| Command | Action |
|---------|--------|
| `h` | Move to **HOME** position (all joints to 0°) |
| `p` | Move to **PICK** position |
| `d` | Move to **PLACE/DROP** position |
| `?` | Print help message |

Example session:
```
SAWA Robotic Arm ready. Send '?' for commands.
?
SAWA Robotic Arm — Serial Commands
------------------------------------
  h  : HOME   — all joints to zero position
  p  : PICK   — reach forward/down to pick object
  d  : DROP   — swing out and place/drop object
  ?  : Print this help message
p
-> PICK position
h
-> HOME position
```

---

## Building

Open `SAWARoboticARM/` in **Atmel Studio 7** (or later). The project targets Arduino Mega 2560 (PRIZM is Mega-based). Ensure the `PRIZM` library is present in `ArduinoCore/`.
