// declare user constants
#define DISTANCE_THRESHOLD 2500  // mm
#define FADE_SPEED 2

// led pins declaration
#define LED1_PIN 42
#define LED2_PIN 40

// include libraries
#include "DFRobotDFPlayerMini.h"
#include <Wire.h>
#include <VL53L1X.h>
#include <FastLED.h>
#include <ESP32Servo.h>

// declare constants
#define NUM_LEDS 128     // total leds on strip
#define I2C_FREQ 400000  // 400khz
#define MIN_PULSE 500    // DS3220 minimum pulse width in microseconds
#define MAX_PULSE 2400   // DS3220 maximum pulse width in microseconds

enum ledStates_t {
  IDLE,
  RUNNING,
  FADE_OUT,
  FADE_IN
};

enum controlStates_t {
  SERVO1_ANGLE,
  SERVO1_SPEED,
  SERVO2_ANGLE,
  SERVO2_SPEED,
  LED_RUN_SPEED,
  LED_PULSE_SPEED
};

enum servoStates_t {
  FORWARD,
  REVERSE
};

// declare pins
const int controlPin[] = { 4, 5, 6, 7, 15, 16 };
const int serial1RxPin = 20;
const int serial1TxPin = 21;
const int i2cSdaPin = 2;
const int i2cSclPin = 1;
const int servoPin[] = { 41, 39 };

// declare variables
int distance, brightness, servoSpeed[2];
bool detect, lastDetect, servoDirection[2];
uint8_t ledState, currentLed, runSpeed, pulseSpeed;
int servoAngle[2];
int currentAngle[2] = { MIN_PULSE, MIN_PULSE };
unsigned long lastLedTime, lastServoTime[2], lastUpdateTime;

// declare objects
CRGB led1[NUM_LEDS], led2[NUM_LEDS];
DFRobotDFPlayerMini myDFPlayer;
VL53L1X sensor;
Servo servo1, servo2;

void setup() {

  // for debug logs
  Serial.begin(9600);
  // initialize UART for DFPlayer
  Serial1.begin(9600, SERIAL_8N1, serial1RxPin, serial1TxPin);

  // initialize servo with DS3220 specifications
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  servo1.setPeriodHertz(50);
  servo1.attach(servoPin[0], MIN_PULSE, MAX_PULSE);
  servo1.write(0);
  servo2.setPeriodHertz(50);
  servo2.attach(servoPin[1], MIN_PULSE, MAX_PULSE);
  servo2.write(0);

  // initialize DFPlayer
  myDFPlayer.begin(Serial1, /*isACK = */ true, /*doReset = */ true);
  // wait a bit for DFPlayer to ready
  delay(10);
  // set volume value (0-30).
  myDFPlayer.volume(30);
  // wait a bit for DFPlayer to register command
  delay(10);
  // loop music
  myDFPlayer.loop(1);
  // wait a bit for DFPlayer to register command
  delay(10);
  // pause music
  myDFPlayer.pause();

  // initialize sensor
  Wire.begin(i2cSdaPin, i2cSclPin, I2C_FREQ);
  sensor.init();
  sensor.setDistanceMode(VL53L1X::Long);
  sensor.setMeasurementTimingBudget(50000);
  // start continuous readings at a rate of one measurement every 50 ms
  sensor.startContinuous(50);

  // initialize led strips
  FastLED.addLeds<WS2812B, LED1_PIN, GRB>(led1, NUM_LEDS).setCorrection(TypicalSMD5050);
  FastLED.addLeds<WS2812B, LED2_PIN, GRB>(led2, NUM_LEDS).setCorrection(TypicalSMD5050);
}

void loop() {
  // read every 500ms to prevent overload
  if (millis() - lastUpdateTime > 500) {
    Read_Potentiometers();
    distance = sensor.read();
    // make sure reading is valid
    if (sensor.ranging_data.range_status != 0) {
      distance = DISTANCE_THRESHOLD;
    }

    lastUpdateTime = millis();
  }

  // someone detected
  if (distance < DISTANCE_THRESHOLD) {
    // only run once when coming from IDLE state
    if (ledState == IDLE) {
      ledState = RUNNING;
      FastLED.setBrightness(255);

      // continue music
      myDFPlayer.start();
    }

    // sweep servos front and back once the light run is complete
    if (ledState == FADE_OUT || ledState == FADE_IN) {
      for (int i = 0; i < 2; i++) {
        // move every 1ms
        if (millis() - lastServoTime[i] >= 0) {
          if (servoDirection[i] == FORWARD) {
            currentAngle[i]+=servoSpeed[i];
            if (currentAngle[i] + servoSpeed[i] >= servoAngle[i]) {
              servoDirection[i] = REVERSE;
            }
          } else {
            currentAngle[i]-=servoSpeed[i];
            if (currentAngle[i] - servoSpeed[i] <= MIN_PULSE) {
              servoDirection[i] = FORWARD;
            }
          }

          lastServoTime[i] = millis();
        }
      }
      servo1.writeMicroseconds(currentAngle[0]);
      servo2.writeMicroseconds(currentAngle[1]);
    }
  }
  // no one detected
  else {
    // only run once
    if (ledState != IDLE) {
      ledState = IDLE;

      // pause music
      myDFPlayer.stop();

      Reset_Variables();
    }
  }

  // state machine LED
  switch (ledState) {
    case IDLE:
      // turn off all LEDs
      FastLED.clear();
      break;
    case RUNNING:
      // sequentially turn on led lights
      if (millis() - lastLedTime > runSpeed) {
        // will be corrected to warm white
        led1[currentLed] = CRGB::FairyLight;
        led2[currentLed] = CRGB::FairyLight;
        currentLed++;
        // strip fully lit, go to fade out
        if (currentLed == NUM_LEDS) {
          ledState = FADE_OUT;
          brightness = 255;
        }

        lastLedTime = millis();
      }
      break;
    case FADE_OUT:
      // slowly fade out led lights
      if (millis() - lastLedTime > pulseSpeed) {
        brightness -= FADE_SPEED;
        // strip fully off, go to fade in
        if (brightness <= 0) {
          ledState = FADE_IN;
          brightness = 0;
        }

        for (int i = 0; i < NUM_LEDS; i++) {
          FastLED.setBrightness(brightness);
        }

        lastLedTime = millis();
      }
      break;
    case FADE_IN:
      // slowly fade in led lights
      if (millis() - lastLedTime > pulseSpeed) {
        brightness += FADE_SPEED;
        // strip fully on, go to fade out
        if (brightness >= 255) {
          ledState = FADE_OUT;
          brightness = 255;
        }

        for (int i = 0; i < NUM_LEDS; i++) {
          FastLED.setBrightness(brightness);
        }

        lastLedTime = millis();
      }
      break;
  }
  // send it to the strip
  FastLED.show();
}

void Reset_Variables() {
  ledState = IDLE;
  currentLed = 0;
}

void Read_Potentiometers() {
  // read raw values from potentiometers, then map value to lower and upper limits
  servoAngle[0] = map(analogRead(controlPin[SERVO1_ANGLE]), 0, 4095, 500, 1500);
  servoSpeed[0] = map(analogRead(controlPin[SERVO1_SPEED]), 0, 4095, 0, 5);
  servoAngle[1] = map(analogRead(controlPin[SERVO2_ANGLE]), 0, 4095, 500, 1500);
  servoSpeed[1] = map(analogRead(controlPin[SERVO2_SPEED]), 0, 4095, 0, 5);
  runSpeed = map(analogRead(controlPin[LED_RUN_SPEED]), 0, 4095, 255, 1);
  pulseSpeed = map(analogRead(controlPin[LED_PULSE_SPEED]), 0, 4095, 1, 255);
}
