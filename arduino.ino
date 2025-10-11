#include <Servo.h>

Servo myservo;  // create servo object to control a servo
// twelve servo objects can be created on most boards

// int pos = 0;    // variable to store the servo position


float angle_to_ms(float angle) {
  const int top = 2500;
  const int bottom = 500;
  const float per_angle = (top - bottom) / 270.0;
  return bottom + per_angle * angle;    
}

void setup() {
  myservo.attach(9);  // attaches the servo on pin 9 to the servo object

}

void loop() {
  // for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
  //   // in steps of 1 degree
  //   myservo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15ms for the servo to reach the position
  // }
  // for (pos = 180; pos >= 0; pos -= 1) { // goes from 180 degrees to 0 degrees
  //   myservo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15ms for the servo to reach the position
  // }

  // myservo.write(0);
  // delay(1000);
  // myservo.write(90);
  // delay(1000);
  // myservo.write(180);
  // delay(1000);
  // myservo.write(270);
  // delay(2000);

  // myservo.writeMicroseconds(1500);
  // delay(2000);
  // myservo.writeMicroseconds(500);
  // delay(2000);
  // myservo.writeMicroseconds(1500);
  // delay(2000);
  // myservo.writeMicroseconds(2500);
  // delay(5000);

Servo myservo;  // create servo object to control a servo
// twelve servo objects can be created on most boards

// int pos = 0;    // variable to store the servo position


float angle_to_ms(float angle) {
  const int top = 2500;
  const int bottom = 500;
  const float per_angle = (top - bottom) / 270.0;
  return bottom + per_angle * angle;    
}

void setup() {
  myservo.attach(9);  // attaches the servo on pin 9 to the servo object

}

void loop() {
  // for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
  //   // in steps of 1 degree
  //   myservo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15ms for the servo to reach the position
  // }
  // for (pos = 180; pos >= 0; pos -= 1) { // goes from 180 degrees to 0 degrees
  //   myservo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15ms for the servo to reach the position
  // }

  // myservo.write(0);
  // delay(1000);
  // myservo.write(90);
  // delay(1000);
  // myservo.write(180);
  // delay(1000);
  // myservo.write(270);
  // delay(2000);

  // myservo.writeMicroseconds(1500);
  // delay(2000);
  // myservo.writeMicroseconds(500);
  // delay(2000);
  // myservo.writeMicroseconds(1500);
  // delay(2000);
  // myservo.writeMicroseconds(2500);
  // delay(5000);

Servo myservo;  // create servo object to control a servo
// twelve servo objects can be created on most boards

// int pos = 0;    // variable to store the servo position


float angle_to_ms(float angle) {
  const int top = 2500;
  const int bottom = 500;
  const float per_angle = (top - bottom) / 270.0;
  return bottom + per_angle * angle;    
}

void setup() {
  myservo.attach(9);  // attaches the servo on pin 9 to the servo object

}

void loop() {
  // for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
  //   // in steps of 1 degree
  //   myservo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15ms for the servo to reach the position
  // }
  // for (pos = 180; pos >= 0; pos -= 1) { // goes from 180 degrees to 0 degrees
  //   myservo.write(pos);              // tell servo to go to position in variable 'pos'
  //   delay(15);                       // waits 15ms for the servo to reach the position
  // }

  // myservo.write(0);
  // delay(1000);
  // myservo.write(90);
  // delay(1000);
  // myservo.write(180);
  // delay(1000);
  // myservo.write(270);
  // delay(2000);

  // myservo.writeMicroseconds(1500);
  // delay(2000);
  // myservo.writeMicroseconds(500);
  // delay(2000);
  // myservo.writeMicroseconds(1500);
  // delay(2000);
  // myservo.writeMicroseconds(2500);
  // delay(5000);

Servo myservo;  // create servo object to control a servo
// twelve servo objects can be created on most boards

// int pos = 0;    // variable to store the servo position


float angle_to_ms(float angle) {
  const int top = 2500;
  const int bottom = 500;
  const float per_angle = (top - bottom) / 270.0;
  return bottom + per_angle * angle;    
}

void setup() {
  myservo.attach(9);  // attaches the servo on pin 9 to the servo object

}

void loop() {
  int start = 0;
  int end = 270;
  int step_delay_ms = 1;

  for (int pos = angle_to_ms(start); pos <= angle_to_ms(end); pos += 1) {
    myservo.writeMicroseconds(pos);
    delay(step_delay_ms);
  }

  for (int pos = angle_to_ms(end-1); pos >= angle_to_ms(start); pos -= 1) {
    myservo.writeMicroseconds(pos);
    delay(step_delay_ms);
  }


}