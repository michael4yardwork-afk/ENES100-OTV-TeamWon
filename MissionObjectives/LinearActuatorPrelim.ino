#include <Servo.h>


Servo myServo;  // Create servo object
const int servoPin = 13;


void setup() {
  Serial.begin(9600);   // Open serial communication at 9600 baud
  myServo.attach(servoPin);
  myServo.write(90);    // Initialize the servo to be stopped
 
  // Print instructions to the Serial Monitor
  Serial.println("Servo Keyboard Control Initialized!");
  Serial.println("Press 's' to start Clockwise");
  Serial.println("Press 'r' to start Counter-Clockwise");
  Serial.println("Press 'x' to Stop");
}


void loop() {
  // Check if a key has been pressed in the Serial Monitor
  if (Serial.available() > 0) {
    char key = Serial.read(); // Read the incoming keystroke


    if (key == 's') {
      Serial.println("Action: Full speed Clockwise");
      myServo.write(0);
    }
    else if (key == 'r') {
      Serial.println("Action: Full speed Counter-Clockwise");
      myServo.write(180);
    }
    else if (key == 'x') {
      Serial.println("Action: Stopped");
      myServo.write(90);
      delay(1000);
    }
  }
}