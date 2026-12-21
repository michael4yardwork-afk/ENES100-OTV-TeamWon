



//turning with left speed = 230, right speed = 250, , 1380s, 90 degrees with 4 turn accuracy
//move forward, left, 180, right, 250


// IF THE WHEELS ARE SLOW, make sure that they are attached properly and if they are, run the program over again. the values for the speed of the wheels is not a mistake.


//SERVO OINS
//orange = +
//brown = -
//yellow = 12




// if 90 = 1380s, 1.138r per 1000s




//. 1.57.   =.  1
//. 1380       878ms
//878ms per 1 radian


#include <RunningMedian.h>
#include "Enes100.h"   // lets us talk to the vision system


const int SIGNAL_PIN = 13;
int sensorpin = 9;
int sensorval = 1;
bool magnetic = false;
const int trigPin = 7;
const int echoPin = 8;
bool obstacle = false;
bool r1obs1 = false;
bool r1obs2 = false;
bool r1obs3 = false;
bool r2obs1 = false;
bool r2obs2 = false;
bool r2obs3 = false;


const int ENA = 5;   // Left motor speed
const int IN1 = 2;   // Left motor direction
const int IN2 = 4;   // Left motor direction
const int ENB = 6;   // Right motor speed
const int IN3 = 10;  // Right motor direction
const int IN4 = 11;  // Right motor direction


int LEFT_SPEED = 180;
int RIGHT_SPEED = 250;
unsigned long duration;
int start;
int mission;
float radian;




int arucoId = 97;




void setup() {




 initializeMotors();
 connectEnes100();
 checkVisibility();
 assignStart();
 assignMission();
 assignObstacles();
 startNavigation();
 objectPositionEval();






}//end of setup


void loop() {
}


void initializeMotors() {




 pinMode(ENA, OUTPUT);
 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);




 pinMode(ENB, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);
 pinMode(sensorpin, INPUT);
 pinMode(SIGNAL_PIN, INPUT);
 pinMode(trigPin, OUTPUT);
 pinMode(echoPin, INPUT);
 stopMotors();
}
/////////////////////////////////////////////SETUP FUNCTIONS////////////////////////////////////////////////




void connectEnes100() {




 Serial.begin(9600);




 Enes100.begin("Team Won", DATA, 97, 1201);




 delay(200);   // let the connection settle
}








void checkVisibility() {




 while (!Enes100.isVisible()) {
   Serial.println("ArUco marker not visible");
   delay(500);
 }
}


void assignObstacles(){
 if (r1obs1 = false){
   r2obs1 = true;
 }
 if (r1obs2 = false){
   r2obs2 = true;
 }
 if (r1obs3 = false){
   r2obs3 = true;
 }
 }
void assignStart() {




 //Enes100.location.x
 if (Enes100.getY() < 1) {
   start = 0;
 }
 else {
   start = 1;
 }
}




void assignMission() {




 if (start == 0) {
   mission = 1;
 }
 else {
   mission = 0;
 }
}




////////////////////////////////////////////////NAVIGATION FUNCTIONS////////////////////////////////////////////////
void startNavigation() {
 if (start == 0) {
   turnToAngle(PI / 2);
   //if (Enes100.getTheta()!=1.57){
     //difference = PI / 2 - Enes100.getTheta()
     //turnL()
 
   moveForwardDistance(0.95, 180, 250);
   //moveForward(6200,180,250);
   // mission code
 }




 if (start == 1) {
   turnToAngle((3 * PI) / 2);
   moveForwardDistance(0.95, 180, 250);
   //moveForward(6200,180,250);
   // mission code
 }
}








void turnToAngle(float target) {




 float theta = Enes100.getTheta();
 float difference = target - theta;




 while (difference > PI) {
   difference -= 2 * PI;
 }




 while (difference < -PI) {
   difference += 2 * PI;
 }




 radian = abs(difference);
 duration = 878 * radian;




 if (difference < 0) {
   turnRight(duration, 230, 250);
 }
 else if (difference > 0) {
   turnLeft(duration, 230, 250);
 }
}


//Leaves pylon and evaluates all of the positions of the objects on the course one row at a time
void objectPositionEval() {
  r1obs1=false;
  r1obs2=false;
  r1obs3=false;
  r2obs1=false;
  r2obs2=false;
  r3obs3=false;
 if (start == 1) {
   moveBackwardDistance(0.1,180,180);
     turnLeft(1380,230,250);
     delay(2000);


     if (getDistance()<70){ // obstacle in front of pylon
       r1obs1 = true;
      }
      else if (getDistance()<190){
        r2obs1 = true;
      }
    turnLeft(1380,230,250);
    moveForwardDistance(0.4,180,250);
    turnRight(1380,230,250);
    delay(2000);
    if (getDistance()<70){// obstacle next to pylon
      r1obs2 = true;
    }
    else if (getDistance()<190){
        r2obs2 = true;
      }
    turnLeft(1380,230,250);
    moveForwardDistance(0.5,180,250);
    turnRight(1380,230,250);
    moveForwardDistance(0.6,180,250);
    turnRight(1380,230,250);
    moveForwardDistance(1,180,250);


    if (getDistance()<70){// furthest obstacle from pylon
      moveForward(0.6,180,250);
    }
    else if (getDistance()<190){
        r2obs3 = true;
      }
     }
 }


if (start == 0) {
   moveBackwardDistance(0.1,180,180);
     turnRight(1380,230,250);
     delay(2000);


     if (getDistance()<70){ // obstacle in front of pylon
       r1obs1 = true;
      }
      else if (getDistance()<190){
        r2obs1 = true;
      }
    turnRight(1380,230,250);
    moveForwardDistance(0.4,180,250);
    turnLeft(1380,230,250);
    delay(2000);
    if (getDistance()<70){// obstacle next to pylon
      r1obs2 = true;
    }
    else if (getDistance()<190){
        r2obs2 = true;
      }
    turnRight(1380,230,250);
    moveForwardDistance(0.5,180,250);
    turnLeft(1380,230,250);
    moveForwardDistance(0.6,180,250);
    turnLeft(1380,230,250);
    moveForwardDistance(1,180,250);


    if (getDistance()<70){// furthest obstacle from pylon
      moveForward(0.6,180,250);
    }
    else if (getDistance()<190){
        r2obs3 = true;
      }
     }
 }






}




void navigateObstacles(){
 //move backward
 //face obs one, if less than 70 it is true, keep going, face obs two if less than 70 it is true, keep going, face obs 3 if less than 70 it is true
 // else for all then obs is false
 //create a nav plan based off of that
}




//////////////////////////////////////////////// BASIC MOVING FUNCTIONS ////////////////////////////////////////////////




void moveForwardDistance(float distance, int LEFT_SPEED,int RIGHT_SPEED) { // operates in meters




 float startX = Enes100.getX();
 float startY = Enes100.getY();




 digitalWrite(IN1, HIGH);
 digitalWrite(IN2, LOW);




 digitalWrite(IN3, HIGH);
 digitalWrite(IN4, LOW);




 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);




 while (true) {




   if (!Enes100.isVisible()) {
     stopMotors();
     return;
   }




   float currentX = Enes100.getX();
   float currentY = Enes100.getY();




   float dx = currentX - startX;
   float dy = currentY - startY;




   float traveled = sqrt(dx * dx + dy * dy);




   if (traveled >= distance) {
     break;
   }




   delay(20);
 }




 stopMotors();
}
void moveBackwardDistance(float distance, int LEFT_SPEED,int RIGHT_SPEED) { // operates in meters




 float startX = Enes100.getX();
 float startY = Enes100.getY();


 digitalWrite(IN1, LOW);
 digitalWrite(IN2, HIGH);


 digitalWrite(IN3, LOW);
 digitalWrite(IN4, HIGH);




 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);




 while (true) {




   if (!Enes100.isVisible()) {
     stopMotors();
     return;
   }




   float currentX = Enes100.getX();
   float currentY = Enes100.getY();




   float dx = currentX - startX;
   float dy = currentY - startY;




   float traveled = sqrt(dx * dx + dy * dy);




   if (traveled >= distance) {
     break;
   }




   delay(20);
 }




 stopMotors();
}
void moveForward(int duration,int LEFT_SPEED,int RIGHT_SPEED) {




 digitalWrite(IN1, HIGH);
 digitalWrite(IN2, LOW);




 digitalWrite(IN3, HIGH);
 digitalWrite(IN4, LOW);




 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);




 delay(duration);




 stopMotors();
}








void moveBackward(int duration,int LEFT_SPEED,int RIGHT_SPEED) {




 digitalWrite(IN1, LOW);
 digitalWrite(IN2, HIGH);




 digitalWrite(IN3, LOW);
 digitalWrite(IN4, HIGH);




 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);




 delay(duration);




 stopMotors();
}




void turnRight(int duration,int LEFT_SPEED,int RIGHT_SPEED) {




 digitalWrite(IN1, LOW);
 digitalWrite(IN2, HIGH);




 digitalWrite(IN3, HIGH);
 digitalWrite(IN4, LOW);




 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);




 delay(duration);




 stopMotors();
}












void turnLeft(int duration,int LEFT_SPEED,int RIGHT_SPEED) {




 digitalWrite(IN1, HIGH);
 digitalWrite(IN2, LOW);




 digitalWrite(IN3, LOW);
 digitalWrite(IN4, HIGH);




 analogWrite(ENA, LEFT_SPEED);
 analogWrite(ENB, RIGHT_SPEED);




 delay(duration);




 stopMotors();
}












void stopMotors() {




 analogWrite(ENA, 0);
 analogWrite(ENB, 0);
}




////////////////////////////////////////// SENSOR FUNCTIONS /////////////////////////////////////////////
void magnetRead() {
 sensorval = digitalRead(sensorpin);








 if (sensorval == 1) {
   magnetic = false;
 }








 if (sensorval == 0) {
   magnetic = true;
 }
 if (magnetic == true) {
   Serial.println("Magnet detected!");
   Enes100.mission(MAGNETISM, MAGNETIC);
 } else {
   Serial.println("No magnet detected");
   Enes100.mission(MAGNETISM, NOT_MAGNETIC);
 }




}
void measureDutyCycle() {




 unsigned long totalHighTime = 0;
 int validReadings = 0;




 // Take 10 measurements
 for (int i = 0; i < 10; i++) {




   unsigned long highTime =
       pulseIn(SIGNAL_PIN, HIGH, 30000);




   if (highTime > 0) {
     totalHighTime += highTime;
     validReadings++;
   }
 }








 // Calculate average HIGH time
 float averageHighTime =
     (float)totalHighTime / validReadings;




 // 100 Hz = 10,000 microseconds per cycle
 float dutyCycle =
     averageHighTime / 10000.0 * 100.0;




 // Convert to integer percentage
 int dutyPercent = round(dutyCycle);




 // Transmit result to ENES100
 Enes100.mission(CYCLE, dutyPercent);
}
float getDistance() {
  RunningMedian samples(5);
  for (int i = 0; i < 5; i++) {
      digitalWrite(trigPin, LOW);
      delayMicroseconds(2);




      digitalWrite(trigPin, HIGH);
      delayMicroseconds(10);
      digitalWrite(trigPin, LOW);
      unsigned long duration = pulseIn(echoPin, HIGH, 30000);
      if (duration == 0) {
          return -1;
      }


      float distance = duration * 0.0343 / 2;


      samples.add(distance);


      delay(60);
  }
  return samples.getMedian();
}