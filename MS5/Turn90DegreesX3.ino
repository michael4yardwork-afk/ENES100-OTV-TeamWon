// L298N motor driver pins
const int ENA = 5;  // Left motor speed
const int IN1 = 2;  // Left motor direction
const int IN2 = 4;  // Left motor direction

const int ENB = 6;  // Right motor speed
const int IN3 = 10; // Right motor direction
const int IN4 = 11; // Right motor direction

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Turn left three times
  for (int i = 0; i < 3; i++) {
    turnLeft();
    delay(1500);
  }
}

void loop() {
  // Nothing else happens
}

void turnLeft() {
  // Left motor backward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // Start both motors
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);

  delay(TURN_TIME);

  // Stop both motors
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}