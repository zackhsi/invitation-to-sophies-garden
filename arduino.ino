#include <Servo.h>

Servo myservo;

float angle_to_ms(float angle)
{
  const int top = 2500;
  const int bottom = 500;
  const float per_angle = (top - bottom) / 270.0;
  return bottom + per_angle * angle;
}

void setup()
{
  Serial.begin(9600);
  Serial.println("Hello, Arduino!");
  myservo.attach(9); // attaches the servo on pin 9 to the servo object
}

void loop()
{
  int start = 0;
  int end = 270;
  int step_delay_ms = 1;

  Serial.println("ITTER: Going Forward");
  for (int pos = angle_to_ms(start); pos <= angle_to_ms(end); pos += 1)
  {
    myservo.writeMicroseconds(pos);
    delay(step_delay_ms);
  }

  Serial.println("ITTER: Going Backward");
  for (int pos = angle_to_ms(end - 1); pos >= angle_to_ms(start); pos -= 1)
  {
    myservo.writeMicroseconds(pos);
    delay(step_delay_ms);
  }

  Serial.println("ITTER: Loop complete!");
}