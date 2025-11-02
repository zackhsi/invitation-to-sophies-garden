#include <Servo.h>

// The swing of the servo arm.
const int ARC_LENGTH_DEGREES = 124;
const int TICKS_IN_ARC = 2000;
const int LOOP_DELAY_MS = 1;

/**
 * https://github.com/microrobotics/DS3240/blob/main/DS3240-datasheet-2024.pdf
 */
class DS3240Servo : public Servo {

private: 
  static const int MAX_ANGLE = 270;
  static constexpr float ARC_START_DEGREES = MAX_ANGLE / 2.0 - ARC_LENGTH_DEGREES / 2.0;
  int ticker = 0;

  float angleFromTick(int tick) {
    // normalizedTick goes from 0 to 1
    float normalizedTick = (float) tick / TICKS_IN_ARC;

    // Project normalizedTick to a sin wave that oscillates between 0 and 1.
    float easedNormalizedTick = cos(2 * M_PI * normalizedTick) / 2 + .5;

    return ARC_START_DEGREES + ARC_LENGTH_DEGREES * easedNormalizedTick;
  }

  /**
   * The servo SDK takes PWMs from 500 to 2500 that map to its 270 degree range
   * of motion. Given an angle, write the correct PWM.
   */
  void writeAngle(int angle) {
    const int bottom = 500;
    const int top = 2500;
    const float per_angle = (top - bottom) / MAX_ANGLE;
    writeMicroseconds(bottom + per_angle * angle);
  }

public:
  DS3240Servo() : Servo() {}

  void tick() {
    ticker++;
    ticker%= TICKS_IN_ARC;
    writeAngle(angleFromTick(ticker));
  }
};

DS3240Servo servo;

void setup() {
  Serial.begin(9600);
  servo.attach(9);  // Digital Signal Port 9
}

void loop() {
  while (true) {
    servo.tick();
    delay(LOOP_DELAY_MS);
  }
}
