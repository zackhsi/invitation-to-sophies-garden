#include <Servo.h>

float angle_to_ms(float angle)
{
  const int top = 2500;
  const int bottom = 500;
  const float per_angle = (top - bottom) / 270.0;
  return bottom + per_angle * angle;
}

// A customized Servo class for the DS3240 servos.
// Follows microsecond -> angle covention from the spec:
// https://github.com/microrobotics/DS3240/blob/main/DS3240-datasheet-2024.pdf
class DS3240Servo : public Servo
{
public:
  DS3240Servo() : Servo() {}

  void writeAngle(int angle)
  {
    writeMicroseconds(angle_to_ms(angle));
  }
};

DS3240Servo myservo1;
DS3240Servo myservo2;
DS3240Servo myservo3;
DS3240Servo myservo4;

void setup()
{
  Serial.begin(9600);
  Serial.println("Hello, Arduino!");

  myservo1.attach(9);  // Servo1 exists on Digital Signal Port 9
  myservo2.attach(10); // Servo2 exists on Digital Signal Port 10
  myservo3.attach(11); // Servo3 exists on Digital Signal Port 11
  myservo4.attach(12); // Servo4 exists on Digital Signal Port 12
}

float easeInOutSine(float x) {
  return -(cos(M_PI * 2 * x) - 1) / 2;
}

float wiggle(float startAngle, float endAngle, float normalizedTick) {
  // Normalized tick goes from 0 to 1
  float eased = easeInOutSine(normalizedTick);
  float easedAngle = startAngle + (endAngle - startAngle) * eased;
  return easedAngle;
}

float wiggleByBearing(float servoMaxAngle, float angleWidth, float normalizedTick)
{
  float centerAngle = servoMaxAngle / 2.0;
  float startAngle = centerAngle - angleWidth / 2.0;
  float endAngle = centerAngle + angleWidth / 2.0;
  return wiggle(startAngle, endAngle, normalizedTick);
}

void loop() {
  // CONFIG VARS
  const int MAX_ANGLE = 270; // degrees
  const int MAX_SPEED = 1000; // higher is slower
  const int LOOP_DELAY_MS = 2;  // ms, tune based on physical testing

  /**
   * Servos are either running or resting.
   *
   * Running: Every tick,
   */
  struct ServoState {
    DS3240Servo *servo;
    int tick;
    bool isResting;
    int restCounter;
  };

  ServoState servoStates[4] = {
    // servo, tick
    {&myservo1, 0},
    {&myservo2, 0},
    {&myservo3, 0},
    {&myservo4, 0}
  };

  while (true) {
    for (int i = 0; i < 4; ++i) {
      ServoState &state = servoStates[i];
      state.tick++;
      state.tick%= MAX_SPEED;

      float norm = (float) state.tick / (float) MAX_SPEED;
      float angle = wiggleByBearing(MAX_ANGLE, 90, norm);
      state.servo->writeAngle(angle);
    }
    delay(LOOP_DELAY_MS);
  }
}
