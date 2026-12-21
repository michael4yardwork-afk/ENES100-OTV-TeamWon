

#include <Enes100.h>


int sensorpin = 12;
int sensorval = 1;
bool magnetic = false;


void setup() {
  Serial.begin(9600);
  pinMode(sensorpin, INPUT);
}


void magnetRead() {
  sensorval = digitalRead(sensorpin);


  if (sensorval == 1) {
    magnetic = false;
  }


  if (sensorval == 0) {
    magnetic = true;
  }
}
 
void loop() {
  magnetRead();


  if (magnetic == true) {
    Serial.println("Magnet detected!");
    Enes100.mission(MAGNETISM, MAGNETIC);
  } else {
    Serial.println("No magnet detected");
    Enes100.mission(MAGNETISM, NOT_MAGNETIC);
  }
  delay(500);


}