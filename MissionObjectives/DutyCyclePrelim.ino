/*
  Duty cycle measurement between two metal pads using two analog pins.
  Wiring (example):
    Pad 1 -> A0
    Pad 2 -> A1
    Both pads share the same ground as the Arduino.
    Use a pulldown resistor (e.g. 10k) from each pad to GND so the
    inputs don't float when nothing is touching them.


  How it works:
    - Reads both pins as fast as possible.
    - Computes the voltage difference |V(A0) - V(A1)|.
    - The signal is considered "ON" when the difference is above
      THRESH_HIGH, and "OFF" when it falls below THRESH_LOW
      (hysteresis stops noise from causing false toggles).
    - Time spent ON and OFF is accumulated using micros(), so the duty
      cycle is based on real time, not sample counts.
    - Every REPORT_INTERVAL_MS the duty cycle is printed and the
      accumulators are reset.


  If your setup is the opposite (signal ON when pads are close in
  voltage, e.g. a shorted contact), set INVERT_LOGIC to true.
*/


// ---------------- Configuration ----------------
const uint8_t PIN_A = A0;
const uint8_t PIN_B = A1;


const float VREF = 5.0;               // 5.0 for Uno/Nano, 3.3 for 3.3V boards
const int   ADC_MAX = 1023;           // 10-bit ADC (use 4095 for 12-bit boards)


const float THRESH_HIGH_V = 1.0;      // diff above this -> ON
const float THRESH_LOW_V  = 0.5;      // diff below this -> OFF


const bool  INVERT_LOGIC = false;     // true: ON when diff is SMALL


const unsigned long REPORT_INTERVAL_MS = 1000;   // report window
// -----------------------------------------------


const int THRESH_HIGH = (int)(THRESH_HIGH_V / VREF * ADC_MAX);
const int THRESH_LOW  = (int)(THRESH_LOW_V  / VREF * ADC_MAX);


bool state = false;                   // current logic state
unsigned long lastMicros;
unsigned long onTimeUs = 0;
unsigned long offTimeUs = 0;
unsigned long edgeCount = 0;          // rising edges in the window
unsigned long windowStartMs;


void setup() {
  Serial.begin(115200);
  lastMicros = micros();
  windowStartMs = millis();
  Serial.println(F("Duty cycle monitor started"));
  Serial.println(F("duty_%,freq_Hz,Vdiff_V,V_A0,V_A1"));
}


void loop() {
  // Read both pads
  int a = analogRead(PIN_A);
  int b = analogRead(PIN_B);
  int diff = abs(a - b);


  // Schmitt-trigger style decision with hysteresis
  bool newState = state;
  if (!INVERT_LOGIC) {
    if (!state && diff >= THRESH_HIGH) newState = true;
    else if (state && diff <= THRESH_LOW) newState = false;
  } else {
    if (!state && diff <= THRESH_LOW) newState = true;
    else if (state && diff >= THRESH_HIGH) newState = false;
  }


  // Accumulate elapsed time into the state we were just in
  unsigned long now = micros();
  unsigned long dt = now - lastMicros;     // overflow-safe
  lastMicros = now;
  if (state) onTimeUs += dt;
  else       offTimeUs += dt;


  if (newState && !state) edgeCount++;
  state = newState;


  // Report once per window
  if (millis() - windowStartMs >= REPORT_INTERVAL_MS) {
    unsigned long windowMs = millis() - windowStartMs;
    unsigned long totalUs = onTimeUs + offTimeUs;
    float duty = totalUs > 0 ? 100.0 * onTimeUs / totalUs : 0.0;
    float freq = edgeCount * 1000.0 / windowMs;


    Serial.print(duty, 1);                         Serial.print(',');
    Serial.print(freq, 1);                         Serial.print(',');
    Serial.print(diff * VREF / ADC_MAX, 2);        Serial.print(',');
    Serial.print(a * VREF / ADC_MAX, 2);           Serial.print(',');
    Serial.println(b * VREF / ADC_MAX, 2);


    onTimeUs = 0;
    offTimeUs = 0;
    edgeCount = 0;
    windowStartMs = millis();
  }
}