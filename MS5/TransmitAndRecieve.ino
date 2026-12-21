#include "Enes100.h"
#include "Arduino.h"


void setup() {
Enes100.begin("Team Won",DATA,97,1116);
Enes100.mission(MAGNETISM, MAGNETIC);


}


void loop() {
 Enes100.getX();
 print(x);
 Enes100.getY();
 print(y);
 Enes100.getTheta();
 print(theta)
}