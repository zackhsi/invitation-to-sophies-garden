const myservo1 = {
  writeMicroseconds: (us) => {},
  writeAngle: (angle) => {
    document.getElementById(
      "servo-arm1"
    ).style.transform = `rotate(${angle}deg)`;
  },
};

const myservo2 = {
  writeMicroseconds: (us) => {},
  writeAngle: (angle) => {
    document.getElementById(
      "servo-arm2"
    ).style.transform = `rotate(${angle}deg)`;
  },
};

const myservo3 = {
  writeMicroseconds: (us) => {},
  writeAngle: (angle) => {
    document.getElementById(
      "servo-arm3"
    ).style.transform = `rotate(${angle}deg)`;
  },
};

const myservo4 = {
  writeMicroseconds: (us) => {},
  writeAngle: (angle) => {
    document.getElementById(
      "servo-arm4"
    ).style.transform = `rotate(${angle}deg)`;
  },
};

async function delay(ms) {
  return new Promise((r) => setTimeout(r, ms));
}

function setup() {
  console.log("Setup complete");
}

function easeInOutSine(x) {
  return -(Math.cos(Math.PI * 2 * x) - 1) / 2;
}

function wiggle(startAngle, endAngle, normalizedTick) {
  // Normalized tick goes from 0 to 1
  let eased = easeInOutSine(normalizedTick);
  let easedAngle = startAngle + (endAngle - startAngle) * eased;
  return easedAngle;
}

function wiggleByBearing(servoMaxAngle, angleWidth, normalizedTick) {
  let centerAngle = servoMaxAngle / 2;
  let startAngle = centerAngle - angleWidth / 2;
  let endAngle = centerAngle + angleWidth / 2;
  return wiggle(startAngle, endAngle, normalizedTick);
}

async function loop() {
  // CONFIG VARS
  const MAX_ANGLE = 270; // degrees
  let MAX_SPEED = 1000; // higher is slower
  let SERVO_DELAY = 10; // figure out based on physical testing

  let speedFactor1 = 1; // 1 is normal speed, 2 is double speed, etc
  let speedFactor2 = 2;
  let speedFactor3 = 3;
  let speedFactor4 = 2;

  let tick1 = 0;
  let tick2 = 10;
  let tick3 = 20;
  let tick4 = 30;

  let servo1DeadTime = 50; // ticks
  let servo2DeadTime = 75; // ticks
  let servo3DeadTime = 50; // ticks
  let servo4DeadTime = 125; // ticks

  // FUNCTIONAL VARS
  let servo1Resting = false;
  let servo2Resting = false;
  let servo3Resting = false;
  let servo4Resting = false;

  let servo1RestTick = 0;
  let servo2RestTick = 0;
  let servo3RestTick = 0;
  let servo4RestTick = 0;

  while (true) {
    // Servo 1 resting logic
    if (servo1Resting) {
      servo1RestTick++;
      if (servo1RestTick >= servo1DeadTime) {
        servo1Resting = false;
        servo1RestTick = 0;
      }
    } else {
      let norm1 = tick1 / MAX_SPEED;
      let angle1 = wiggleByBearing(MAX_ANGLE, 90, norm1);
      myservo1.writeAngle(angle1);
      tick1 = (tick1 + speedFactor1) % MAX_SPEED;
      if (tick1 <= speedFactor1) {
        servo1Resting = true;
      }
    }

    // Servo 2 resting logic
    if (servo2Resting) {
      servo2RestTick++;
      if (servo2RestTick >= servo2DeadTime) {
        servo2Resting = false;
        servo2RestTick = 0;
      }
    } else {
      let norm2 = tick2 / MAX_SPEED;
      let angle2 = wiggleByBearing(MAX_ANGLE, 90, norm2);
      myservo2.writeAngle(angle2);
      tick2 = (tick2 + speedFactor2) % MAX_SPEED;
      if (tick2 <= speedFactor2) {
        servo2Resting = true;
      }
    }

    // Servo 3 resting logic
    if (servo3Resting) {
      servo3RestTick++;
      if (servo3RestTick >= servo3DeadTime) {
        servo3Resting = false;
        servo3RestTick = 0;
      }
    } else {
      let norm3 = tick3 / MAX_SPEED;
      let angle3 = wiggleByBearing(MAX_ANGLE, 90, norm3);
      myservo3.writeAngle(angle3);
      tick3 = (tick3 + speedFactor3) % MAX_SPEED;
      if (tick3 <= speedFactor3) {
        servo3Resting = true;
      }
    }

    // Servo 4 resting logic
    if (servo4Resting) {
      servo4RestTick++;
      if (servo4RestTick >= servo4DeadTime) {
        servo4Resting = false;
        servo4RestTick = 0;
      }
    } else {
      let norm4 = tick4 / MAX_SPEED;
      let angle4 = wiggleByBearing(MAX_ANGLE, 90, norm4);
      myservo4.writeAngle(angle4);
      tick4 = (tick4 + speedFactor4) % MAX_SPEED;
      if (tick4 <= speedFactor4) {
        servo4Resting = true;
      }
    }

    await delay(SERVO_DELAY);
  }
}

document.addEventListener("DOMContentLoaded", async function () {
  setup();
  while (true) {
    await loop();
  }
});
