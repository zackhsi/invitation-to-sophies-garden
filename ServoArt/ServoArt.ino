#include <Servo.h>

// The swing of the servo arm.
const int ARC_LENGTH_DEGREES = 100;
const int TICKS_IN_ARC = 1000; // higher is slower
const int LOOP_DELAY_MS = 2;  // ms, tune based on physical testing

/**
 * https://github.com/microrobotics/DS3240/blob/main/DS3240-datasheet-2024.pdf
 */
class DS3240Servo : public Servo {

private: 
  float angle_to_ms(float angle) {
    const int top = 2500;
    const int bottom = 500;
    const float per_angle = (top - bottom) / 270.0;
    return bottom + per_angle * angle;
  }

public:
  const static int MAX_ANGLE = 270; // degrees

  DS3240Servo() : Servo() {}

  void writeAngle(int angle) {
    writeMicroseconds(angle_to_ms(angle));
  }

};

DS3240Servo servo;

void setup() {
  Serial.begin(9600);
  servo.attach(9);  // servo exists on Digital Signal Port 9
}

/**
 * x is between 0 and 1.
 * Outputs a sin wave that oscillates between 0 and 1.
 */
float easeInOutSine(float x) {
  return cos(2 * M_PI * x) / 2 + .5;
}

float wiggle(float startAngle, float endAngle, float normalizedTick) {
  // Normalized tick goes from 0 to 1
  float eased = easeInOutSine(normalizedTick);
  float easedAngle = startAngle + (endAngle - startAngle) * eased;
  return easedAngle;
}

float angleFromTick(float tick)
{
  float centerAngle = DS3240Servo::MAX_ANGLE / 2.0;
  float startAngle = centerAngle - ARC_LENGTH_DEGREES / 2.0;
  float endAngle = centerAngle + ARC_LENGTH_DEGREES / 2.0;

  float normalizedTick = (float) tick / (float) TICKS_IN_ARC;
  return wiggle(startAngle, endAngle, normalizedTick);
}

struct ServoState {
  DS3240Servo *servo;
  int tick;
};

ServoState servoState = {&servo, 0};

void loop() {
  while (true) {
    servoState.tick++;
    servoState.tick%= TICKS_IN_ARC;

    servoState.servo->writeAngle(angleFromTick(servoState.tick));

    delay(LOOP_DELAY_MS);
  }
}
