// Single-axis solar tracker for ESP32. Requires the ESP32Servo library.
// Both LDR voltage dividers should give higher readings in brighter light.
#include <ESP32Servo.h>

Servo horizontal;

constexpr int LEFT_LDR = 32;
constexpr int RIGHT_LDR = 33;
constexpr int SERVO_PIN = 18;

constexpr int CENTER = 90;
constexpr int MIN_ANGLE = 50;
constexpr int MAX_ANGLE = 130;
constexpr int TOLERANCE = 150;
constexpr float SENSITIVITY = 0.04f;

int targetAngle = CENTER;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  horizontal.setPeriodHertz(50);
  horizontal.attach(SERVO_PIN);
  horizontal.write(CENTER);
}

void loop() {
  const int left = analogRead(LEFT_LDR);
  const int right = analogRead(RIGHT_LDR);
  const int difference = left - right;

  // Hold the last position when the light levels are nearly equal.
  if (abs(difference) > TOLERANCE) {
    // Change minus to plus if the servo is mounted in reverse.
    targetAngle = CENTER - int(round(difference * SENSITIVITY));
    targetAngle = constrain(targetAngle, MIN_ANGLE, MAX_ANGLE);
    horizontal.write(targetAngle);
  }

  Serial.printf("Left: %d  Right: %d  Angle: %d\n", left, right, targetAngle);
  delay(300);
}
