# SAWA - Robotic Arm

A 3-axis robotic arm controlled by TETRIX PRIZM controller with DC motor expansion module.

Uses TETRIX DC motors for base rotation, shoulder, and elbow joints. The expansion controller adds extra motor channels via I2C daisy chain.

**Built:** 2018

## What's in here
- `DC_Expansion_Example_1/` - Main Arduino sketch demonstrating arm control
- `ArduinoCore/` - Arduino core with TETRIX PRIZM library
- Atmel Studio project files

## Hardware
- TETRIX PRIZM main controller
- TETRIX DC Motor Expansion Controller (I2C address 1)
- 3 DC motors for base, shoulder, and elbow
