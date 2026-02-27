#include <Servo.h>

#define SERVO_PIN 5
#define TRIG_PIN 6
#define ECHO_PIN 7

Servo myServo;

float distanceInCm = 0;
float filteredDistance = 0;
float alpha = 0.3; // 0.1 = smoother, 0.3 = more responsive
int currentAngle = 90;
unsigned long lastUpdate = 0;
int updateInterval = 50; // ms

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  myServo.attach(SERVO_PIN);
  myServo.write(currentAngle);
}

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms
  if (duration == 0) return -1; // no object detected
  float distance = duration * 0.034 / 2;
  return constrain(distance, 2, 400);
}

void loop() {
  float distance = getDistance();

  if (distance > 0) {
    // Apply smoothing filter for noise control
    filteredDistance = (alpha * distance) + ((1 - alpha) * filteredDistance);

    // Map distance to angle — closer = larger angle
    int targetAngle = map(filteredDistance, 2, 30, 180, 0);
    targetAngle = constrain(targetAngle, 0, 180);

    // Only update servo every few milliseconds
    unsigned long now = millis();
    if (now - lastUpdate > updateInterval) {
      // Gradually move toward target angle (smooth but fast)
      currentAngle += (targetAngle - currentAngle) * 0.3; // smooth motion
      myServo.write(currentAngle);
      lastUpdate = now;
    }

    Serial.print("Distance: ");
    Serial.print(filteredDistance);
    Serial.print(" cm | Servo angle: ");
    Serial.println(currentAngle);
  } 
  else {
    // When ultrasonic goes out of range, hold last position
    myServo.write(currentAngle);
  }

  delay(20); // keep loop fast
}