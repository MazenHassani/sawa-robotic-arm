/*Beginning of Auto generated code by Atmel studio */
#include <Arduino.h>
/*End of auto generated code by Atmel studio */

/*
 * SAWA Robotic Arm — TETRIX PRIZM Controller
 * ============================================
 * Controls a 3-axis arm using the PRIZM main controller and one DC Expansion Controller.
 *
 * TETRIX DC Expansion Controller — I2C Daisy Chain
 * -------------------------------------------------
 * Expansion controllers share the PRIZM expansion port over I2C. Each controller on
 * the chain must have a unique ID (1–4). The default ID for DC expansion controllers
 * is 1. Multiple controllers can be chained; power is daisy-chained via the red/black
 * motor power cable. Call DCController.controllerEnable(ID) once in setup() to
 * activate the controller at the given I2C address.
 *
 * PRIZM API — setMotorTarget(channel, speed, degrees)
 * ----------------------------------------------------
 *   channel : Motor output channel on the controller (1 or 2)
 *   speed   : Motor speed as a percentage (0 = stop, 100 = full speed)
 *             For PRIZM main controller the range is 0–1000 (raw encoder counts/s).
 *             For DC Expansion Controller the range is 0–100 (%).
 *   degrees : Target rotation in degrees from the current zero (encoder position).
 *             The motor runs until the encoder reaches this position, then holds.
 *             Positive = forward, negative = reverse.
 *
 * Expansion variant: DCController.setMotorTarget(controllerID, channel, speed, degrees)
 *   controllerID : I2C address/ID of the expansion controller (1–4)
 *   channel      : Motor output channel on that controller (1 or 2)
 *   speed        : Speed percentage (0–100)
 *   degrees      : Target rotation in degrees
 *
 * Serial Commands (9600 baud)
 * ---------------------------
 *   h  — Move all joints to HOME position
 *   p  — Move to PICK position (reach down to pick an object)
 *   d  — Move to PLACE/DROP position (swing out and extend)
 *   ?  — Print this help message
 */

#include <PRIZM.h>  // TETRIX PRIZM library

//Beginning of Auto generated function prototypes by Atmel Studio
//End of Auto generated function prototypes by Atmel Studio

// ---------------------------------------------------------------------------
// Motor channel IDs
// Main controller channels (PRIZM onboard motor ports 1–2)
#define BASE_MOTOR      2   // Base rotation motor     — PRIZM port 2
#define SHOULDER_MOTOR  1   // Shoulder joint motor    — PRIZM port 1

// DC Expansion Controller (I2C ID = 1) channels
#define ELBOW_MOTOR     1   // Elbow joint motor       — Expansion port 1

// DC Expansion Controller I2C address/ID
#define EXPANSION_ID    1

// ---------------------------------------------------------------------------
// Motor speed settings
#define BASE_SPEED      1000  // Main controller speed (encoder units/s)
#define JOINT_SPEED     200   // Shoulder/Elbow speed  (encoder units/s)

// ---------------------------------------------------------------------------
// Target positions in degrees (encoder-relative from zero/home)
// HOME — all joints retracted to resting position
#define HOME_POS         0    // Degrees: all joints at zero / home

// PICK — arm reaches forward and down to grab an object
#define PICK_BASE        0    // Base: centred (no rotation)
#define PICK_SHOULDER  120    // Shoulder: extended forward
#define PICK_ELBOW     180    // Elbow: bent down to reach object

// PLACE/DROP — arm rotates to drop zone and extends
#define PLACE_BASE      90    // Base: rotated 90° to drop zone
#define PLACE_SHOULDER  60    // Shoulder: partially raised
#define PLACE_ELBOW     90    // Elbow: partially extended

// ---------------------------------------------------------------------------
PRIZM      mainController;
EXPANSION  DCController;

// ---------------------------------------------------------------------------
// Helper: move all three joints to the specified positions and wait for motion
void moveArm(int baseDeg, int shoulderDeg, int elbowDeg) {
    // setMotorTarget(channel, speed, degrees)
    mainController.setMotorTarget(BASE_MOTOR,     BASE_SPEED,  baseDeg);
    mainController.setMotorTarget(SHOULDER_MOTOR, JOINT_SPEED, shoulderDeg);

    // DCController.setMotorTarget(controllerID, channel, speed, degrees)
    DCController.setMotorTarget(EXPANSION_ID, ELBOW_MOTOR, JOINT_SPEED, elbowDeg);

    delay(2000);  // Allow time for motors to reach target
}

// ---------------------------------------------------------------------------
void printHelp() {
    Serial.println(F("SAWA Robotic Arm — Serial Commands"));
    Serial.println(F("------------------------------------"));
    Serial.println(F("  h  : HOME   — all joints to zero position"));
    Serial.println(F("  p  : PICK   — reach forward/down to pick object"));
    Serial.println(F("  d  : DROP   — swing out and place/drop object"));
    Serial.println(F("  ?  : Print this help message"));
}

// ---------------------------------------------------------------------------
void setup() {
    Serial.begin(9600);
    mainController.PrizmBegin();

    // Enable the DC Expansion Controller at I2C address EXPANSION_ID (default = 1)
    DCController.controllerEnable(EXPANSION_ID);

    Serial.println(F("SAWA Robotic Arm ready. Send '?' for commands."));
}

// ---------------------------------------------------------------------------
void loop() {
    if (Serial.available() > 0) {
        char cmd = Serial.read();

        switch (cmd) {
            case 'h':
            case 'H':
                Serial.println(F("-> HOME position"));
                moveArm(HOME_POS, HOME_POS, HOME_POS);
                break;

            case 'p':
            case 'P':
                Serial.println(F("-> PICK position"));
                moveArm(PICK_BASE, PICK_SHOULDER, PICK_ELBOW);
                break;

            case 'd':
            case 'D':
                Serial.println(F("-> PLACE/DROP position"));
                moveArm(PLACE_BASE, PLACE_SHOULDER, PLACE_ELBOW);
                break;

            case '?':
                printHelp();
                break;

            // Ignore whitespace / newline chars from serial monitor
            case '\r':
            case '\n':
            case ' ':
                break;

            default:
                Serial.print(F("Unknown command: "));
                Serial.println(cmd);
                Serial.println(F("Send '?' for help."));
                break;
        }
    }
}
