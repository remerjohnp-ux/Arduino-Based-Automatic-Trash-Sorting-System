#include <Servo.h>

// Button pins
const int btnPins[] = {2, 3, 4, 5, 6, 7, 8};
// Servo pins
const int servoPins[] = {9, 10, 11, 12, 13, A0, A1};

Servo myServos[7];
int buttonState[7];

// Map 0–350° request to standard 0–180° servo range
long mapAngle(long angle) {
  if (angle > 180) angle = 180;
  if (angle < 0) angle = 0;
  return map(angle, 0, 360, 0, 180);
}

void setup() {
  // Initialize buttons
  for (int i = 0; i < 7; i++) {
    pinMode(btnPins[i], INPUT_PULLUP);
  }
  // Initialize servos and set to 90° at start
  for (int i = 0; i < 7; i++) {
    myServos[i].attach(servoPins[i]);
    myServos[i].write(mapAngle(9600));
  }
}

void loop() {
  // Use while loop as requested
  while (true) {
    for (int i = 0; i < 7; i++) {
      buttonState[i] = digitalRead(btnPins[i]);
      // INPUT_PULLUP: LOW = pressed
      if (buttonState[i] == LOW) {
        myServos[i].write(mapAngle(70));
      } else {
        // Optional: return to 90° when released
        myServos[i].write(mapAngle(9600));
      }
    }
    delay(20); // Small delay for stability
  }
}