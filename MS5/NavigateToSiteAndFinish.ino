#include "Enes100.h"   // lets us talk to the vision system


#define PIN_WIFI_TX 52
#define PIN_WIFI_RX 50


// L298N motor driver pins


const int ENA = 5;   // Left motor speed
const int IN1 = 2;   // Left motor direction
const int IN2 = 4;   // Left motor direction


const int ENB = 6;   // Right motor speed
const int IN3 = 10;  // Right motor direction
const int IN4 = 11;  // Right motor direction


const int MOTOR_SPEED = 200;


int arucoId = 97;   // <<< YOUR ID HERE (replace 0 with your marker number)


void setup() {
 // Connect to the vision system (team name, mission, marker ID, room, wifi pins)
  Enes100.begin("Team Won", DATA, 97, 1116, PIN_WIFI_TX, PIN_WIFI_RX);


  delay(200);   // let the connection settle
  Enes100.println("Connected to the Vision System");


  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);


  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  if (Enes100.getY()<1){
    // 1. Turn left for 2.5 seconds
    turnLeft();
    delay(2500);


  // 2. Drive straight for 8 seconds
    moveForward();
    delay(8000);


  // 3. Turn right for 2.5 seconds
    turnRight();
    delay(2500);


  // 4. Drive straight for 30 seconds
    moveForward();
    delay(30000);


  // 5. Stop both motors
    stopMotors();
}
  else{
  // 1. Turn left for 2.5 seconds
    turnRight();
    delay(2500);


  // 2. Drive straight for 8 seconds
    moveForward();
    delay(8000);


  // 3. Turn right for 2.5 seconds
    turnLeft();
    delay(2500);


  // 4. Drive straight for 30 seconds
    moveForward();
    delay(30000);


  // 5. Stop both motors
    stopMotors();
}
}


void loop() {
  // Nothing else happens.
}


// Drive both motors forward
void moveForward() {


  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);


  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);


  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}


// Turn left by reversing the left motor
// and moving the right motor forward
void turnLeft() {


  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);


  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);


  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}


// Turn right by moving the left motor forward
// and reversing the right motor
void turnRight() {


  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);


  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);


  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}


// Stop both motors
void stopMotors() {


  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}