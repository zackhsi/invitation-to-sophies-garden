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

  float angleFromTick(int ticker, int ticksInArc) {
    // normalizedTick goes from 0 to 1
    float normalizedTick = (float) ticker / ticksInArc;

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
    ticker %= TICKS_IN_ARC;
    writeAngle(angleFromTick(ticker, TICKS_IN_ARC));
  }
};

DS3240Servo servo;

// HC-SR04T Ultrasonic Presence / Distance Sensor Example
const int TRIG_PIN = 9;     // change to your trigger pin
const int ECHO_PIN = 10;    // change to your echo pin

long durationUS;
float distanceCM;

void ultrasonicTick() {
  // send a short pulse to trigger the sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // measure echo pulse width
  durationUS = pulseIn(ECHO_PIN, HIGH, 30000);  // timeout ~30ms

  // convert time to distance in cm
  distanceCM = (durationUS * 0.0343) / 2.0;

  // print result
  Serial.print("Distance: ");
  Serial.print(distanceCM, 2);
  Serial.println(" cm");
}

void setup() {
  Serial.begin(9600);
  pinMode(ECHO_PIN, INPUT); // RX
  pinMode(TRIG_PIN, OUTPUT); // TX
  servo.attach(11);  // Digital Signal Port 11
}

void loop() {
  // servo.tick();
  // delay(LOOP_DELAY_MS);
  ultrasonicTick();
  delay(100);
}
