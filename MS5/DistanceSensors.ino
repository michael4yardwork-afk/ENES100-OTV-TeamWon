

#include <RunningMedian.h>


const int trigPin = 9;
const int echoPin = 10;


bool obstacle = false;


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


void setup() {
   Serial.begin(9600);
   pinMode(trigPin, OUTPUT);
   pinMode(echoPin, INPUT);
}


void loop() {
   float distance = getDistance();


   if (distance < 0) {
       obstacle = false;
   }
   else if (distance <= 10) {
       obstacle = true;
   }
   else {
       obstacle = false;
   }


   Serial.print("Distance: ");
   Serial.print(distance);
   Serial.println(" cm");


   Serial.print("Obstacle: ");
   Serial.println(obstacle ? "YES" : "NO");


   delay(1000);
}