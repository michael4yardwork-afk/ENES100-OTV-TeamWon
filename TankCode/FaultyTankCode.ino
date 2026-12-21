#include "Arduino.h"
#include "Tank.h"
#include "Enes100.h"
#include <math.h>


// ===== Motor pins =====
#define PIN_MOTOR_1_FORWARD 11
#define PIN_MOTOR_1_REVERSE 10
#define PIN_MOTOR_2_FORWARD 9
#define PIN_MOTOR_2_REVERSE 8
#define PIN_MOTOR_3_FORWARD 4
#define PIN_MOTOR_3_REVERSE 5
#define PIN_MOTOR_4_FORWARD 2
#define PIN_MOTOR_4_REVERSE 3


// ===== Sensor pins =====
#define PIN_BUMP_FRONT 32
#define PIN_BUMP_REAR 33
#define PIN_US_FRONT_TRIG 18
#define PIN_US_FRONT_ECHO 19
#define PIN_US_REAR_TRIG 27
#define PIN_US_REAR_ECHO 26
#define PIN_IR_1 15
#define PIN_IR_2 17
#define PIN_IR_3 14
#define PIN_IR_4 16


// ===== Vision system pins =====
#define PIN_WIFI_TX 52
#define PIN_WIFI_RX 50


// ===== Team / vision settings (EDIT THESE) =====
#define TEAM_NAME "Your Team Name"   // Must match your team name in the Vision System
#define TEAM_TYPE DATA               // DATA, HYDROGEN, MATERIAL, FIRE, WATER, or SEED
#define MARKER_ID 3                  // ArUco marker number on your tank
#define ROOM_NUMBER 1120             // 1116, 1120, or 1201


// ===== Motor settings =====
int driveSpeed = 200;  // 0-255
int turnSpeed = 150;   // 0-255


// Change to -1 if the turns go the wrong way.
int turnDirection = 1;


// Timed movement settings.
// These are approximate; without vision feedback,
// distance and angle cannot be measured accurately.
unsigned long driveTimeMs = 1000;
unsigned long turnTimeMs = 500;
unsigned long pauseMs = 300;


// ===== Heading-turn settings =====
float headingToleranceRad = 5.0 * DEG_TO_RAD;  // "close enough" window (+/-)
int turnMaxPWM = 160;                          // fastest turning speed
int turnMinPWM = 90;                           // slowest speed that still moves the rover
float slowZoneRad = 40.0 * DEG_TO_RAD;         // start slowing down inside this error
unsigned long turnTimeoutMs = 8000;            // give up after this long
unsigned long settleMs = 150;                  // pause to let the rover stop before re-checking


// ===== Function declarations =====
void setMotor(int forwardPin, int reversePin, int speed);
void setLeftSide(int speed);
void setRightSide(int speed);
void stopRover();
void motorsForward();
void motorsBackward();
void motorsSpinLeft();
void motorsSpinRight();
void spinAtSpeed(int signedPWM);


void driveForwardTimed(unsigned long durationMs);
void driveBackwardTimed(unsigned long durationMs);
void turnLeftTimed(unsigned long durationMs);
void turnRightTimed(unsigned long durationMs);
void movementPatternBottom();
void movementPatternTop();


float angleError(float target, float current);
bool turnToHeading(float targetTheta);


// ===== SETUP =====
void setup() {
  pinMode(PIN_MOTOR_1_FORWARD, OUTPUT);
  pinMode(PIN_MOTOR_1_REVERSE, OUTPUT);
  pinMode(PIN_MOTOR_2_FORWARD, OUTPUT);
  pinMode(PIN_MOTOR_2_REVERSE, OUTPUT);
  pinMode(PIN_MOTOR_3_FORWARD, OUTPUT);
  pinMode(PIN_MOTOR_3_REVERSE, OUTPUT);
  pinMode(PIN_MOTOR_4_FORWARD, OUTPUT);
  pinMode(PIN_MOTOR_4_REVERSE, OUTPUT);


  pinMode(PIN_BUMP_FRONT, INPUT);
  pinMode(PIN_BUMP_REAR, INPUT);
  pinMode(PIN_US_FRONT_TRIG, OUTPUT);
  pinMode(PIN_US_FRONT_ECHO, INPUT);
  pinMode(PIN_US_REAR_TRIG, OUTPUT);
  pinMode(PIN_US_REAR_ECHO, INPUT);
  pinMode(PIN_IR_1, INPUT);
  pinMode(PIN_IR_2, INPUT);
  pinMode(PIN_IR_3, INPUT);
  pinMode(PIN_IR_4, INPUT);


  stopRover();


  // Connect to the Vision System (blocks until connected).
  // Arduino Mega + ESP8266: TX pin 52, RX pin 50.
  Enes100.begin(TEAM_NAME, TEAM_TYPE, MARKER_ID, ROOM_NUMBER, PIN_WIFI_TX, PIN_WIFI_RX);
  Enes100.println("Connected to Vision System");


  // Start moving without waiting for serial output.
  //Start = 1 is the top position, while start = 0 is the bottom
  delay(1000);
  float start;
  // vvv Checks to see if we start on the top or bottom:
  if (Enes100.getY()<1){
    start = 1;
  }
  else{
    start = 0;
  }
  //Code below actually moves the OTV by calling the functions
  if (start==1) {
    movementPatternTop();
  }
  else {
    movementPatternBottom();
  }


  // ----- Heading turn examples (uncomment to test) -----
  // Headings are in radians: 0 = facing +x, PI/2 = facing +y,
  // PI or -PI = facing -x, -PI/2 = facing -y.
  // turnToHeading(0);
  // delay(500);
  // turnToHeading(PI / 2);
  // delay(500);
  // turnToHeading(90 * DEG_TO_RAD);   // degrees via DEG_TO_RAD
}


// ===== LOOP =====
void loop() {
  // Do nothing after the sequence completes.
  stopRover();
  delay(100);
}


// ===== HEADING CONTROL (uses Vision System) =====


// Smallest signed difference (target - current), wrapped to [-PI, PI].
// Positive result = target is counter-clockwise (to the left) of current.
float angleError(float target, float current) {
  float err = target - current;
  while (err > PI) err -= 2.0 * PI;
  while (err < -PI) err += 2.0 * PI;
  return err;
}


// Spin in place. Positive = counter-clockwise (left), negative = clockwise (right).
void spinAtSpeed(int signedPWM) {
  setLeftSide(-signedPWM * turnDirection);
  setRightSide(signedPWM * turnDirection);
}


// Turns the rover in place until it faces targetTheta (radians, -PI to PI).
// Returns true if it reached the heading, false if it timed out.
bool turnToHeading(float targetTheta) {
  while (targetTheta > PI) targetTheta -= 2.0 * PI;
  while (targetTheta < -PI) targetTheta += 2.0 * PI;


  unsigned long startTime = millis();


  while (millis() - startTime < turnTimeoutMs) {
    // If the marker isn't seen, don't turn blind - stop and wait.
    if (!Enes100.isVisible()) {
      stopRover();
      delay(50);
      continue;
    }


    float err = angleError(targetTheta, Enes100.getTheta());


    if (fabs(err) <= headingToleranceRad) {
      // Looks aligned. Stop, let the rover settle, and confirm.
      stopRover();
      delay(settleMs);


      if (Enes100.isVisible()) {
        float checkErr = angleError(targetTheta, Enes100.getTheta());
        if (fabs(checkErr) <= headingToleranceRad) {
          return true;
        }
      }
      continue;  // Overshot or drifted - keep correcting
    }


    // Proportional speed: fast when far, slow when close.
    int pwm;
    if (fabs(err) >= slowZoneRad) {
      pwm = turnMaxPWM;
    } else {
      pwm = turnMinPWM + (int)((turnMaxPWM - turnMinPWM) * (fabs(err) / slowZoneRad));
    }


    // err > 0 -> turn left (CCW); err < 0 -> turn right (CW)
    if (err > 0) {
      spinAtSpeed(pwm);
    } else {
      spinAtSpeed(-pwm);
    }


    delay(20);  // Give the Vision System time to send new data
  }


  stopRover();
  Enes100.println("turnToHeading timed out");
  return false;
}


// ===== TIMED MOVEMENT =====


void driveForwardTimed(unsigned long durationMs) {
  motorsForward();
  delay(durationMs);
  stopRover();
  delay(pauseMs);
}


void driveBackwardTimed(unsigned long durationMs) {
  motorsBackward();
  delay(durationMs);
  stopRover();
  delay(pauseMs);
}


void turnLeftTimed(unsigned long durationMs) {
  motorsSpinLeft();
  delay(durationMs);
  stopRover();
  delay(pauseMs);
}


void turnRightTimed(unsigned long durationMs) {
  motorsSpinRight();
  delay(durationMs);
  stopRover();
  delay(pauseMs);
}


// ===== MOTOR CONTROL =====


void setMotor(int forwardPin, int reversePin, int speed) {
  speed = constrain(speed, -255, 255);


  if (speed > 0) {
    analogWrite(forwardPin, speed);
    analogWrite(reversePin, 0);
  } else if (speed < 0) {
    analogWrite(forwardPin, 0);
    analogWrite(reversePin, -speed);
  } else {
    analogWrite(forwardPin, 0);
    analogWrite(reversePin, 0);
  }
}


// Assumes motors 1 and 2 are on the left,
// motors 3 and 4 are on the right.
void setLeftSide(int speed) {
  setMotor(PIN_MOTOR_1_FORWARD, PIN_MOTOR_1_REVERSE, speed);
  setMotor(PIN_MOTOR_2_FORWARD, PIN_MOTOR_2_REVERSE, speed);
}


void setRightSide(int speed) {
  setMotor(PIN_MOTOR_3_FORWARD, PIN_MOTOR_3_REVERSE, speed);
  setMotor(PIN_MOTOR_4_FORWARD, PIN_MOTOR_4_REVERSE, speed);
}


void stopRover() {
  setLeftSide(0);
  setRightSide(0);
}


void motorsForward() {
  setLeftSide(driveSpeed);
  setRightSide(driveSpeed);
}


void motorsBackward() {
  setLeftSide(-driveSpeed);
  setRightSide(-driveSpeed);
}


void motorsSpinLeft() {
  setLeftSide(-turnSpeed * turnDirection);
  setRightSide(turnSpeed * turnDirection);
}


void motorsSpinRight() {
  setLeftSide(turnSpeed * turnDirection);
  setRightSide(-turnSpeed * turnDirection);
}


//Below is the important part: The function that actually drives the movement and the
// ===== MOVEMENT SEQUENCE ===== (THIS IS NOT AN EXAMPLE ANYMORE)
//If we start on the bottom:
void movementPatternBottom() {
  turnToHeading(3.1415926/2);
  while (Enes100.getY()<1.5){
    driveForwardTimed(500);
  }
  //Perform mission here
  driveBackwardTimed(1000);
  turnRightTimed(410);
  //Faces the wall
  //Below is movement pattern to get flush with wall
   while (Enes100.getTheta()<0){
    float increment = 1;
    driveForwardTimed(500); //Change this value to change the radius of the turning circle
    float turningParallelToWallTime = 110* (1/increment); //Change the first number depending on how much it actually turns, and remember that 205 ~ 90 degrees on big wheeled tank
    //This means that if we do half of 205 * (1/increment), it will approach a 90 degree turn each iteration, but we want to go a little over that, so a little over the 50% of the amount of seconds it takes to make a 90 degree turn should be perfect
    //Below
    turnLeftTimed(turningParallelToWallTime);
  }
  turnToHeading(0);//Makes sure that the OTV is perfectly straight after turning pattern


  //Go past obstacles to the end
  while (Enes100.getX()<4){
    driveForwardTimed(2000); //This value doesn't really matter, but a higher number might make movement smoother since loop wont iterate as often
    //<<<<This is where we would put a distance sensor powered mechanism to make sure that the OTV moves straight
  }
  stopRover();
}
//If we start on the TOP:
void movementPatternTop() {
  turnToHeading(-3.1415926/2);
  while (Enes100.getY()>.5){ //This is an estimate that the pylon is at y=.5, bu i still need to check this in person
    driveForwardTimed(500);
  }
  //Perform mission here
  driveBackwardTimed(1000); //Back up to give space to turn
  turnRightTimed(410); //I'm gonna replace this with turnToHeading, but I wanted to see how it does first
  //Faces the wall
  //Below is movement pattern to get flush with wall
   while (Enes100.getTheta()<0){
    float increment = 1;
    driveForwardTimed(500); //Change this value to change the radius of the turning circle
    float turningParallelToWallTime = 110* (1/increment); //Change the first number depending on how much it actually turns, and remember that 205 ~ 90 degrees on big wheeled tank
    //This means that if we do half of 205 * (1/increment), it will approach a 90 degree turn each iteration, but we want to go a little over that, so a little over the 50% of the amount of seconds it takes to make a 90 degree turn should be perfect
    //Below
    turnRightTimed(turningParallelToWallTime);
  }
  turnToHeading(0);//Makes sure that the OTV is perfectly straight after turning pattern


  //Go past obstacles to the end
  while (Enes100.getX()<3){
    driveForwardTimed(2000);
  }
  turnRightTimed(205);
  while (Enes100.getY()>.5){
    driveForwardTimed(2000);
  }
  turnLeftTimed(205);
    while (Enes100.getX()<4){
    driveForwardTimed(2000);
  }
  stopRover();
  }
//}