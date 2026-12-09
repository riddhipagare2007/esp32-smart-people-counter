// 4DOF Pick & Place Robotic Arm
// Base=3, Shoulder=5, Elbow=6, Gripper=9
// Power servos from EXTERNAL 5V supply, share GND with Arduino!

#include <Servo.h>

Servo base;      // pin 3
Servo shoulder;  // pin 5
Servo elbow;     // pin 6
Servo gripper;   // pin 9

// ------ PIN DEFINITIONS ------
#define BASE_PIN     3
#define SHOULDER_PIN 5
#define ELBOW_PIN    6
#define GRIPPER_PIN  9

// ------ CALIBRATION ANGLES (adjust these!) ------
int baseRest     = 90;
int shoulderRest = 90;
int elbowRest    = 90;
int gripperOpen  = 100;   // ~1 cm opening

// Pick position (above the paper ball)
int basePick     = 60;
int shoulderPick = 130;
int elbowPick    = 50;
int gripperClose = 130;   // tight enough to hold ball (adjust!)

// Place position (drop zone)
int basePlace     = 135;
int shoulderPlace = 120;
int elbowPlace    = 60;

int cycleCount = 0;       // counts completed pick-place cycles
const int MAX_CYCLES = 5; // stop after 5

void setup() {
  base.attach(BASE_PIN);
  shoulder.attach(SHOULDER_PIN);
  elbow.attach(ELBOW_PIN);
  gripper.attach(GRIPPER_PIN);

  goToPose(baseRest, shoulderRest, elbowRest, gripperOpen, 25); // slow start
  delay(1000);
}

void loop() {
  if (cycleCount >= MAX_CYCLES) {
    return;  // all done — arm stops and stays in rest position
  }

  pickAndPlace();
  cycleCount++;
  delay(2000); // pause between cycles
}

void goToPose(int b, int s, int e, int g, int stepDelay) {
  while (base.read()     != b ||
         shoulder.read() != s ||
         elbow.read()    != e ||
         gripper.read()  != g) {

    moveToward(base,     b);
    moveToward(shoulder, s);
    moveToward(elbow,    e);
    moveToward(gripper,  g);
    delay(stepDelay);
  }
}

void moveToward(Servo &sv, int target) {
  int pos = sv.read();
  if (pos < target)      sv.write(pos + 1);
  else if (pos > target) sv.write(pos - 1);
}

void pickAndPlace() {
  // 1. Move above the ball, gripper open
  goToPose(basePick, shoulderPick, elbowPick, gripperOpen, 30);
  delay(800);

  // 2. Close gripper on the ball
  goToPose(basePick, shoulderPick, elbowPick, gripperClose, 25);
  delay(800);

  // 3. Lift up
  goToPose(basePick, shoulderRest, elbowRest, gripperClose, 30);
  delay(800);

  // 4. Rotate to drop zone
  goToPose(basePlace, shoulderPlace, elbowPlace, gripperClose, 30);
  delay(800);

  // 5. Open gripper — drop the ball
  goToPose(basePlace, shoulderPlace, elbowPlace, gripperOpen, 25);
  delay(800);

  // 6. Return to rest
  goToPose(baseRest, shoulderRest, elbowRest, gripperOpen, 30);
  delay(800);
}