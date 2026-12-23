#include <projects/joystick_controlled_dc.h>

// Function declarations:

// Global variable declarations:
JoystickDC_Project project;

// Runs once, before anything else
void setup() {
  Serial.begin(BAUD_RATE);
  project.SetUp();
}

// Runs repeatedly
void loop() {
  project.Loop();
  /**
   * Arduino Input Cheatsheet

  while (Serial.available() == 0) { }
  Serial.println(Serial.parseInt());
  
  while (Serial.available() == 0) { }
  Serial.println(Serial.readString());
  
  while (Serial.available() == 0) { }
  Serial.println(Serial.readStringUntil('\n'));

  while (Serial.available() == 0) { }
  Serial.println(Serial.parseFloat());

   */
}

// Function definitions: