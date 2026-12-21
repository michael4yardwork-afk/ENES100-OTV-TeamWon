#include "Enes100.h"

// ===== Settings =====
int arucoId = 97;  // Replace with your ArUco marker ID

// Communication pins for the vision system
#define PIN_WIFI_TX 12
#define PIN_WIFI_RX 13

// ===== Current position =====
float botX = -1;
float botY = -1;
float botTheta = 0;

void setup() {
  Serial.begin(9600);

  // Connect to the Enes100 vision system
  Enes100.begin(
    "Alec B Lahr",
    MATERIAL,
    arucoId,
    1116,
    PIN_WIFI_TX,
    PIN_WIFI_RX
  );

  delay(200);

  Enes100.println("Connected to the Vision System");
}

void loop() {
  // Read the position
  float x = Enes100.getX();
  float y = Enes100.getY();

  // Check if the vision system can see the OTV
  if (x >= 0 && y >= 0) {

    botX = x;
    botY = y;
    botTheta = Enes100.getTheta();

    // Print the position
    Enes100.print("x: ");
    Enes100.print(botX);

    Enes100.print("  y: ");
    Enes100.print(botY);

    Enes100.print("  theta: ");
    Enes100.println(botTheta);

  } else {
    Enes100.println("Vision system can't see the rover");
  }

  delay(500);
}