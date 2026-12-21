

// we want to connect the actuator and magnetic sensor to the arduino and implement code in
//turning with left speed = 230, right speed = 250, , 1380s, 90 degrees with 4 turn accuracy
//move forward, left, 180, right, 250
#include "Enes100.h"


// L298N motor driver pins


const int ENA = 5;
const int IN1 = 2;
const int IN2 = 4;


const int ENB = 6;
const int IN3 = 10;
const int IN4 = 11;


int LEFT_SPEED = 180; 
int RIGHT_SPEED = 250;


unsigned long duration;
int start;
int mission;
float radian;


int arucoId = 97;


void setup() {


 Serial.begin(9600);


 pinMode(ENA, OUTPUT);
 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);


 pinMode(ENB, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);


 stopMotors();


 Serial.println("Connecting to ENES100...");


 Enes100.begin("Team Won", DATA, 97, 1116);


 delay(200);


 Serial.println("Waiting for ArUco marker...");


 while (!Enes100.isVisible()) {
   Serial.println("ArUco marker not visible");
   delay(500);
 }


 Serial.println("ArUco marker detected!");


 // Determine starting position
 if (Enes100.getX() < 1) {
   start = 0;
 }
 else {
   start = 1;
 }


 // Starting position 0
 if (start == 0) {


   mission = 1;




   // Current orientation
   float theta = Enes100.getTheta();


   // Target: 90 degrees = PI/2 radians
   float target = PI / 2;


   float difference = target - theta;


   // Normalize to shortest rotation
   while (difference > PI) {
     difference -= 2 * PI;
   }


   while (difference < -PI) {
     difference += 2 * PI;
   }


   radian = abs(difference);
   duration = 878 * radian;


   // Positive difference = counterclockwise
   // Negative difference = clockwise
   if (difference < 0) {
     turnRight(duration, 230, 250);
   }
   else if (difference > 0) {
     turnLeft(duration, 230, 250);
   }
   moveForward(5500, 180, 250);


   // Mission code goes here


  // moveBackward(5000, 180, 250);




   //turnRight(1980, 230, 250);




   //moveForward(10000, 180, 250);


 }


 else {
   Serial.println("Start 1 detected - no movement programmed");
 }


} // End setup




void loop() {


}




// Move forward
void moveForward(int duration, int LEFT_SPEED, int RIGHT_SPEED) {


 digitalWrite(IN1, HIGH);
 digitalWrite(IN2, LOW);


 digitalWrite(IN3, HIGH);
 digitalWrite(IN4, LOW);


 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);


 delay(duration);


 stopMotors();
}




// Move backward
void moveBackward(int duration, int LEFT_SPEED, int RIGHT_SPEED) {


 digitalWrite(IN1, LOW);
 digitalWrite(IN2, HIGH);


 digitalWrite(IN3, LOW);
 digitalWrite(IN4, HIGH);


 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);


 delay(duration);


 stopMotors();
}




// Turn right
void turnRight(int duration, int LEFT_SPEED, int RIGHT_SPEED) {


 digitalWrite(IN1, LOW);
 digitalWrite(IN2, HIGH);


 digitalWrite(IN3, HIGH);
 digitalWrite(IN4, LOW);


 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);


 delay(duration);


 stopMotors();
}




// Turn left
void turnLeft(int duration, int LEFT_SPEED, int RIGHT_SPEED) {


 digitalWrite(IN1, HIGH);
 digitalWrite(IN2, LOW);


 digitalWrite(IN3, LOW);
 digitalWrite(IN4, HIGH);


 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);


 delay(duration);


 stopMotors();
}




// Stop motors
void stopMotors() {


 analogWrite(ENA, 0);
 analogWrite(ENB, 0);
}




void findPylon() {


}