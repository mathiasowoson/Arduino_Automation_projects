#include <Servo.h>

Servo eyeServo;    // controls eyeball motion
Servo blinkServo;  // controls eyelid

int eyePin = 5;    // eye servo pin
int blinkPin = 6;  // eyelid servo pin

void setup() {
  eyeServo.attach(eyePin);
  blinkServo.attach(blinkPin);

  eyeServo.write(0);   // eye starts centered at 0°
  blinkServo.write(0); // eyelid open at 0°

  randomSeed(analogRead(A0)); // initialize random generator
}

void loop() {
  // === Eye motion ===
  int newPos = random(0, 16); // move between 0° and 15°
  int currentPos = eyeServo.read();
  smoothMove(eyeServo, currentPos, newPos, random(4, 10)); // random speed
  delay(random(300, 1000)); // natural pause between motions

  // === Blinking behavior ===
  if (random(0, 10) > 6) { // about 40% chance to blink
    blink(blinkServo, random(1, 2)); // blink 1–2 times
  }
}

// Smooth servo movement
void smoothMove(Servo &servo, int from, int to, int stepDelay) {
  if (from < to) {
    for (int pos = from; pos <= to; pos++) {
      servo.write(pos);
      delay(stepDelay);
    }
  } else {
    for (int pos = from; pos >= to; pos--) {
      servo.write(pos);
      delay(stepDelay);
    }
  }
}

// Eyelid blinking motion
void blink(Servo &servo, int count) {
  for (int i = 0; i < count; i++) {
    servo.write(40);  // eyelid closed (max angle for your setup)
    delay(random(80, 250)); // short or medium blink
    servo.write(0);   // eyelid open
    delay(random(400, 1200)); // wait before next blink
  }
}
