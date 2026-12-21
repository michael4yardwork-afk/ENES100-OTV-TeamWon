//turning with left speed = 230, right speed = 250, , 1380s, 90 degrees with 4 turn accuracy
//move forward, left, 180, right, 250


// IF THE WHEELS ARE SLOW, make sure that they are attached properly and if they are, run the program over again. the values for the speed of the wheels is not a mistake.


//SERVO PINS
//orange = +
//brown = -
//yellow = 12


// if 90 = 1380s, 1.138r per 1000s
// 878ms per 1 radian


#include <RunningMedian.h>
#include "Enes100.h"   // lets us talk to the vision system


const int SIGNAL_PIN = 13;
int sensorpin = 9;
int sensorval = 1;
bool magnetic = false;
const int trigPin = 7;
const int echoPin = 8;
bool obstacle = false;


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


/////////////////////////////////////////// COURSE GEOMETRY /////////////////////////////////////////////
// All in meters, (0,0) = bottom left. Estimated from the screenshot - VERIFY ON THE REAL ARENA.
// Rows are numbered by absolute position: 0 = bottom, 1 = middle, 2 = top.
const float ROW_Y[3] = {0.5, 1.0, 1.5};


const float SCAN_X   = 0.6;    // x where the OTV sits while scanning column 1 / 2
const float STAGE_X  = 0.95;   // x just in front of column 1 (leave room for the OTV's length!)
const float GAP_X    = 1.8;    // x in the open gap between column 1 and column 2
const float EXIT_X   = 2.75;   // x just past column 2
const float FINISH_X = 3.2;    // PLACEHOLDER - set to your real destination
const float FINISH_Y = 1.0;    // PLACEHOLDER - set to your real destination


// Distance sensor thresholds (cm), same values as before
const float COL1_WALL_CM = 70;
const float COL2_WALL_CM = 190;


// Movement tuning
const float POS_TOL      = 0.06;   // m  - "close enough" to a waypoint
const float ANGLE_TOL    = 0.08;   // rad - "close enough" to a heading (~4.6 deg)
const float HOP_MAX      = 0.5;    // m  - normal max distance between re-aims
const int   SETTLE_MS    = 250;    // wait after moving so vision data settles
const int   MAX_HOPS     = 8;


// Route planner costs
const float BLOCKED       = 1000.0;
const float RUMBLE_PENALTY = 10.0;  // only enter the "no wall seen" row if nothing else works


// Scan results, indexed by absolute row (0 bottom .. 2 top)
bool wallCol1[3] = {false, false, false};
bool wallCol2[3] = {false, false, false};


void setup() {


  initializeMotors();
  connectEnes100();
  checkVisibility();
  assignStart();
  assignMission();
  startNavigation();       // drive to the far pylon
  objectPositionEval();    // scan for walls
  navigateCourse();        // plan + drive through both columns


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


void assignStart() {


  if (Enes100.getY() < 1) {
    start = 0;   // started at the bottom
  }
  else {
    start = 1;   // started at the top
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
    moveForwardDistance(0.95, 180, 250);
    // mission code
  }


  if (start == 1) {
    turnToAngle((3 * PI) / 2);
    moveForwardDistance(0.95, 180, 250);
    // mission code
  }
}


// Open-loop turn (time based). Single attempt.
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


// Smallest signed angle from current to target, in (-PI, PI]
float angleDiff(float target, float current) {
  float d = target - current;
  while (d > PI)  d -= 2 * PI;
  while (d < -PI) d += 2 * PI;
  return d;
}


void waitForVisible() {
  while (!Enes100.isVisible()) {
    stopMotors();
    delay(100);
  }
}


// Turn until the OTV faces 'target' (radians, vision-system frame). Retries up to 3 times.
void faceAngle(float target) {
  for (int i = 0; i < 3; i++) {
    waitForVisible();
    float diff = angleDiff(target, Enes100.getTheta());
    if (fabs(diff) < ANGLE_TOL) return;
    turnToAngle(target);
    delay(SETTLE_MS);
  }
}


// Drive toward (tx, ty) in hops of at most maxHop meters, re-aiming before each hop
// so drift gets corrected. Returns true if it arrived.
bool goToLimited(float tx, float ty, float maxHop) {
  for (int hop = 0; hop < MAX_HOPS; hop++) {
    waitForVisible();
    float dx = tx - Enes100.getX();
    float dy = ty - Enes100.getY();
    float dist = sqrt(dx * dx + dy * dy);


    if (dist < POS_TOL) return true;


    faceAngle(atan2(dy, dx));


    // re-measure after turning (turning can shift the position estimate slightly)
    waitForVisible();
    dx = tx - Enes100.getX();
    dy = ty - Enes100.getY();
    dist = sqrt(dx * dx + dy * dy);
    if (dist < POS_TOL) return true;


    moveForwardDistance(min(dist, maxHop), LEFT_SPEED, RIGHT_SPEED);
    delay(SETTLE_MS);
  }
  return false;
}


bool goTo(float tx, float ty) {
  return goToLimited(tx, ty, HOP_MAX);
}


//////////////////////////////////////////// WALL SCAN (column 1 and 2) ////////////////////////////////////////////
// Leaves the pylon and checks each row from the pylon's row outward.
//  <70 cm  -> wall in column 1 of that row
//  <190 cm -> wall in column 2 of that row
//  otherwise no wall in that row -> the rumble is in that row (column unknown; sensor can't see it)
void objectPositionEval() {


  for (int r = 0; r < 3; r++) {
    wallCol1[r] = false;
    wallCol2[r] = false;
  }


  moveBackwardDistance(0.1, 180, 180);   // back off the pylon before turning


  // start == 1 -> began at top, pylon is at the bottom, scan bottom -> top
  // start == 0 -> began at bottom, pylon is at the top, scan top -> bottom
  int firstRow = (start == 1) ? 0 : 2;
  int step     = (start == 1) ? 1 : -1;


  for (int i = 0; i < 3; i++) {
    int row = firstRow + i * step;


    if (i > 0) {
      goTo(SCAN_X, ROW_Y[row]);   // first row is already in front of us
    }
    faceAngle(0);                 // face east, toward the columns
    delay(1000);


    float d = getDistance();
    if (d < 0) d = 999;           // no echo = nothing close


    if (d < COL1_WALL_CM) {
      wallCol1[row] = true;
    }
    else if (d < COL2_WALL_CM) {
      wallCol2[row] = true;
    }


    Serial.print("Row ");
    Serial.print(row);
    Serial.print(" distance(cm): ");
    Serial.println(d);
  }


  printMap();
}


void printMap() {
  for (int r = 2; r >= 0; r--) {   // top row first
    Serial.print("Row ");
    Serial.print(r);
    Serial.print(": col1=");
    Serial.print(wallCol1[r] ? "WALL" : "-");
    Serial.print("  col2=");
    Serial.println(wallCol2[r] ? "WALL" : "-");
  }
}


//////////////////////////////////////////// ROUTE PLANNING + DRIVING ////////////////////////////////////////////


// Row the OTV started in (0 = bottom, 2 = top). A rumble can never be here.
int startRowIndex() {
  return (start == 1) ? 2 : 0;
}


// Cost of crossing column 'col' (1 or 2) through 'row'.
float slotCost(int col, int row, bool trustStartRule) {
  bool wall = (col == 1) ? wallCol1[row] : wallCol2[row];
  if (wall) return BLOCKED;


  bool noWallSeen = (!wallCol1[row] && !wallCol2[row]);
  if (noWallSeen) {
    // Every row holds exactly one object, and rumbles can't be in the start row.
    // So "no wall seen" in the start row means the scan missed a wall -> avoid the row.
    if (trustStartRule && row == startRowIndex()) return BLOCKED;
    return RUMBLE_PENALTY;   // rumble is somewhere in this row: avoid unless forced
  }
  return 0.0;                // other column holds the wall, this slot is clear
}


// Picks the row to cross column 1 and the row to cross column 2.
void planRoute(int &col1Row, int &col2Row) {
  float curY = Enes100.getY();


  for (int pass = 0; pass < 2; pass++) {
    bool trustStartRule = (pass == 0);
    float best = 1e9;


    for (int a = 0; a < 3; a++) {
      for (int b = 0; b < 3; b++) {
        float c1 = slotCost(1, a, trustStartRule);
        float c2 = slotCost(2, b, trustStartRule);
        if (c1 >= BLOCKED || c2 >= BLOCKED) continue;


        float total = fabs(curY - ROW_Y[a]) + fabs(ROW_Y[a] - ROW_Y[b]) + c1 + c2;
        if (total < best) {
          best = total;
          col1Row = a;
          col2Row = b;
        }
      }
    }
    if (best < 1e8) return;
  }


  // Nothing valid (scan must have been badly wrong) - fall back to the middle row
  Serial.println("WARNING: no valid route found, defaulting to middle row");
  col1Row = 1;
  col2Row = 1;
}


// Runs after objectPositionEval(): drives through column 1, then column 2, to the finish.
void navigateCourse() {
  int a, b;
  planRoute(a, b);


  Serial.print("Cross column 1 at row ");
  Serial.print(a);
  Serial.print(", column 2 at row ");
  Serial.println(b);


  // 1. Line up in front of the chosen column-1 slot (stays left of column 1)
  goTo(STAGE_X, ROW_Y[a]);


  // 2. Drive straight through column 1 into the open gap (long hop so it doesn't turn inside the slot)
  goToLimited(GAP_X, ROW_Y[a], 1.0);


  // 3. Slide along the gap to the row chosen for column 2
  if (a != b) {
    goTo(GAP_X, ROW_Y[b]);
  }


  // 4. Drive straight through column 2
  goToLimited(EXIT_X, ROW_Y[b], 1.0);


  // 5. Go to the finish
  goTo(FINISH_X, FINISH_Y);


  stopMotors();
}


//////////////////////////////////////////////// BASIC MOVING FUNCTIONS ////////////////////////////////////////////////


void moveForwardDistance(float distance, int LEFT_SPEED, int RIGHT_SPEED) { // operates in meters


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


void moveBackwardDistance(float distance, int LEFT_SPEED, int RIGHT_SPEED) { // operates in meters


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


// Returns distance in cm (median of 5 pings), or -1 if every ping got no echo.
float getDistance() {
  RunningMedian samples(5);
  for (int i = 0; i < 5; i++) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);


    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);


    unsigned long echo = pulseIn(echoPin, HIGH, 30000);
    if (echo > 0) {
      samples.add(echo * 0.0343 / 2);
    }


    delay(60);
  }


  if (samples.getCount() == 0) {
    return -1;
  }
  return samples.getMedian();
}