#include <Enes100.h>
//AANALOG MEASURE, duty cycle
// ---------------- Configuration ----------------
const int PIN_A = A0;
const int PIN_B = A1;


const float VREF = 5.0;
const int ADC_MAX = 1023;


const float THRESH_HIGH_V = 0.5;
const float THRESH_LOW_V = 0.2;


const int THRESH_HIGH = THRESH_HIGH_V / VREF * ADC_MAX;
const int THRESH_LOW = THRESH_LOW_V / VREF * ADC_MAX;


const unsigned long MEASURE_TIME = 1000;
const int NUM_MEASUREMENTS = 10;


// ---------------- Variables ----------------
bool state = false;


unsigned long lastMicros = 0;
unsigned long onTime = 0;
unsigned long offTime = 0;
unsigned long edgeCount = 0;


bool missionSent = false;


// ---------------- Setup ----------------
void setup() {
 Serial.begin(115200);


 Enes100.begin("Team Won", DATA, 97, 1120);


 pinMode(PIN_A, INPUT);
 pinMode(PIN_B, INPUT);


 Serial.println("Duty Cycle Measurement Started");
}


// ---------------- Loop ----------------
void loop() {


 if (!missionSent) {


   float latestDuty = 0;


   // Measure duty cycle 10 times
   for (int i = 0; i < NUM_MEASUREMENTS; i++) {


     latestDuty = measureDutyCycle();


     Serial.print("Measurement ");
     Serial.print(i + 1);
     Serial.print(": ");
     Serial.print(latestDuty);
     Serial.println("%");
   }


   // Convert the 10th measurement to nearest valid duty cycle
   int validDuty;


   if (latestDuty < 20) {
     validDuty = 10;
   }
   else if (latestDuty < 40) {
     validDuty = 30;
   }
   else if (latestDuty < 60) {
     validDuty = 50;
   }
   else if (latestDuty < 80) {
     validDuty = 70;
   }
   else {
     validDuty = 90;
   }


   // Print exact ENES100 mission call
   Serial.print("Enes100.mission(CYCLE, ");
   Serial.print(validDuty);
   Serial.println(");");


   // Submit mission
   Enes100.mission(CYCLE, validDuty); 


   missionSent = true;
 }
}


// ---------------- Duty Cycle Function ----------------
float measureDutyCycle() {


 onTime = 0;
 offTime = 0;
 edgeCount = 0;


 unsigned long startTime = millis();
 lastMicros = micros();


 while (millis() - startTime < MEASURE_TIME) {


   int a = analogRead(PIN_A);
   int b = analogRead(PIN_B);


   int diff = abs(a - b);


   bool newState = state;


   if (!state && diff >= THRESH_HIGH) {
     newState = true;
   }
   else if (state && diff <= THRESH_LOW) {
     newState = false;
   }


   unsigned long now = micros();
   unsigned long dt = now - lastMicros;


   lastMicros = now;


   if (state) {
     onTime += dt;
   }
   else {
     offTime += dt;
   }


   if (newState && !state) {
     edgeCount++;
   }


   state = newState;
 }


 unsigned long totalTime = onTime + offTime;


 float duty = 0;


 if (totalTime > 0) {
   duty = 100.0 * onTime / totalTime;
 }


 return duty;
}