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

float easeInOutSine(float x)
{
  return -(cos(M_PI * 2 * x) - 1) / 2;
}

float wiggle(float startAngle, float endAngle, float normalizedTick)
{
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

void loop()
{
  // CONFIG VARS
  const int MAX_ANGLE = 270; // degrees
  int MAX_SPEED = 1000;      // higher is slower
  int SERVO_DELAY = 2;       // figure out based on physical testing

  int speedFactor1 = 1; // 1 is normal speed, 2 is double speed, etc
  int speedFactor2 = 2;
  int speedFactor3 = 3;
  int speedFactor4 = 2;

  int tick1 = 0;
  int tick2 = 10;
  int tick3 = 20;
  int tick4 = 30;

  int servo1DeadTime = 100; // ticks
  int servo2DeadTime = 75;  // ticks
  int servo3DeadTime = 50;  // ticks
  int servo4DeadTime = 125; // ticks

  // FUNCTIONAL VARS
  bool servo1Resting = false;
  bool servo2Resting = false;
  bool servo3Resting = false;
  bool servo4Resting = false;

  int servo1RestTick = 0;
  int servo2RestTick = 0;
  int servo3RestTick = 0;
  int servo4RestTick = 0;
  while (true)
  {
    // Servo 1 resting logic
    if (servo1Resting)
    {
      servo1RestTick++;
      if (servo1RestTick >= servo1DeadTime)
      {
        servo1Resting = false;
        servo1RestTick = 0;
      }
    }
    else
    {
      float norm1 = (float)tick1 / (float)MAX_SPEED;
      float angle1 = wiggleByBearing(MAX_ANGLE, 90, norm1);
      myservo1.writeAngle(angle1);
      tick1 = (tick1 + speedFactor1) % MAX_SPEED;
      if (tick1 <= speedFactor1)
      {
        servo1Resting = true;
      }
    }

    // Servo 2 resting logic
    if (servo2Resting)
    {
      servo2RestTick++;
      if (servo2RestTick >= servo2DeadTime)
      {
        servo2Resting = false;
        servo2RestTick = 0;
      }
    }
    else
    {
      float norm2 = (float)tick2 / (float)MAX_SPEED;
      float angle2 = wiggleByBearing(MAX_ANGLE, 90, norm2);
      myservo2.writeAngle(angle2);
      tick2 = (tick2 + speedFactor2) % MAX_SPEED;
      if (tick2 <= speedFactor2)
      {
        servo2Resting = true;
      }
    }

    // Servo 3 resting logic
    if (servo3Resting)
    {
      servo3RestTick++;
      if (servo3RestTick >= servo3DeadTime)
      {
        servo3Resting = false;
        servo3RestTick = 0;
      }
    }
    else
    {
      float norm3 = (float)tick3 / (float)MAX_SPEED;
      float angle3 = wiggleByBearing(MAX_ANGLE, 90, norm3);
      myservo3.writeAngle(angle3);
      tick3 = (tick3 + speedFactor3) % MAX_SPEED;
      if (tick3 <= speedFactor3)
      {
        servo3Resting = true;
      }
    }

    // Servo 4 resting logic
    if (servo4Resting)
    {
      servo4RestTick++;
      if (servo4RestTick >= servo4DeadTime)
      {
        servo4Resting = false;
        servo4RestTick = 0;
      }
    }
    else
    {
      float norm4 = (float)tick4 / (float)MAX_SPEED;
      float angle4 = wiggleByBearing(MAX_ANGLE, 90, norm4);
      myservo4.writeAngle(angle4);
      tick4 = (tick4 + speedFactor4) % MAX_SPEED;
      if (tick4 <= speedFactor4)
      {
        servo4Resting = true;
      }
    }

    delay(SERVO_DELAY);
  }
}