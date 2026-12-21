// L298N motor driver pins
const int ENA = 5;  // Left motor speed
const int IN1 = 2;  // Left motor direction
const int IN2 = 4;  // Left motor direction

const int ENB = 6;  // Right motor speed
const int IN3 = 10; // Right motor direction
const int IN4 = 11; // Right motor direction

const int MOTOR_SPEED = 200;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  moveForward();
}

void loop() {
  // Keep moving forward
}

void moveForward() {
  // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // Start both motors
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}