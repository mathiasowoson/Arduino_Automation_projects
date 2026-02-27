// Smart Line Follower + Obstacle Avoidance + Cliff Edge Protection + Explore Mode + Servo Scan
// For Arduino + L298N Motor Driver + Ultrasonic + 5 IR Sensors + Servo
// By jechotechsolutions
// When the robot detects an obstacle:

// Stop the motors

// Sweep the servo from 0° → 180°

// Record distances at left, center, and right

// Choose the direction with the largest clear space

// Turn toward that direction

// Resume motion

#include <Servo.h>

// === Motor Driver Pins ===
// #define ENA 9
#define IN1 4
#define IN2 6
// #define ENB 3
#define IN3 10
#define IN4 11

// === Line Tracing Sensors ===
#define L_S 12      // Left
#define R_S 7     // Right
#define C_S A1      // front center / for front cliff protection too
#define B_S A0 // back obstacle sensor


// === Ultrasonic Sensor ===
#define TRIG 8
#define ECHO 2

// === Servo Pin ===
#define SERVO_PIN 5

// speed control
// int baseSpeed = 150; // motor speed (0-225)
// int turnSpeed = 100; // speed when turning

Servo servoMotor;
int servoPos = 90; // start facing forward
long duration;
int distance;

void setup() {
  Serial.begin(9600);

  // === Motor setup ===
  // pinMode(ENA, OUTPUT);
  // pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // === Sensor setup ===
  pinMode(L_S, INPUT);
  pinMode(R_S, INPUT);
  pinMode(C_S, INPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(B_S, INPUT);

  // === Servo setup ===
  servoMotor.attach(SERVO_PIN);
  servoMotor.write(servoPos); // face forward

  randomSeed(analogRead(0));

  Serial.println("JEC101 Robot Initialized...");
}

void loop() {
  int leftSensor = digitalRead(L_S);
  int rightSensor = digitalRead(R_S);
  int centerSensor = digitalRead(C_S);
  int backSensor = digitalRead(B_S);

  Serial.print("back obstacle: ");
  Serial.println(backSensor);

  distance = getDistance();

  Serial.print("distance: ");
  Serial.println(distance);

  // === Cliff Protection ===
  // if (frontCliff == 1) {
  //   Serial.println("⚠️ Cliff ahead! Reversing...");
  //   stopRobot();
  //   reverse();
  //   delay(600);
  //   turnRight();
  //   delay(400);
  //   return;
  // }

  if (backSensor == 0) {
    Serial.println("⚠️ Cliff behind! Moving forward...");
    stopRobot();
    forward();
    delay(600);
    turnLeft();
    delay(400);
    return;
  }

  // === Obstacle Avoidance ===
  if (distance < 17 && distance > 0) {
    Serial.println("🚧 Obstacle detected! Scanning...");
    stopRobot();
    scanWithServo();  // perform left-right scan before moving
    return;
  }

  // === Line Follower Logic ===
  if (leftSensor == 0 && rightSensor == 0 && centerSensor == 0) {
    forward();
  } 
  else if (leftSensor == 0 && rightSensor == 1) {
    turnRight();
  } 
  else if (leftSensor == 1 && rightSensor == 0) {
    turnLeft();
  } 
  // also use for front cliff
  else if (leftSensor == 0 && rightSensor == 0 && centerSensor == 1) {
    stopRobot();
    delay(2000);
    reverse();
    delay(700);
    turnLeft();
    scanWithServo();
  } 
  else if (centerSensor == 0 && leftSensor == 0 && rightSensor == 1) {
    Serial.println("Re-aligning...");
    forward();
    delay(300);
    scanWithServo();
  } 
  else {
    scanWithServo();
    delay(5000);
    exploreMode();
  }
}

// === Movement Functions ===
void forward() {
  // analogWrite(ENA, baseSpeed);
  // analogWrite(ENB, baseSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void reverse() {
  // analogWrite(ENA, baseSpeed);
  // analogWrite(ENB, baseSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  // analogWrite(ENA, turnSpeed);
  // analogWrite(ENB, baseSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  // analogWrite(ENA, baseSpeed);
  // analogWrite(ENB, turnSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// === Ultrasonic Distance ===
int getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  duration = pulseIn(ECHO, HIGH, 20000);
  int dist = duration * 0.034 / 2;
  return dist;
}

// === Servo Scanning Function ===
void scanWithServo() {
  Serial.print("scanning...");
  int leftDist, rightDist, centerDist;

  // Look left
  servoMotor.write(120);
  delay(500);
  leftDist = getDistance();
  Serial.print("Left Distance: "); Serial.println(leftDist);

  // Look right
  servoMotor.write(60);
  delay(500);
  rightDist = getDistance();
  Serial.print("Right Distance: "); Serial.println(rightDist);

  // Look center
  servoMotor.write(90);
  delay(400);
  centerDist = getDistance();
  Serial.print("Center Distance: "); Serial.println(centerDist);

  // Decide where to go
  if (leftDist > rightDist && leftDist > centerDist) {
    Serial.println("🌀 Turning LEFT");
    turnLeft();
    delay(600);
  } else if (rightDist > leftDist && rightDist > centerDist) {
    Serial.println("🌀 Turning RIGHT");
    turnRight();
    delay(600);
  } else {
    Serial.println("🌀 Reversing (no clear path)");
    reverse();
    delay(700);
  }
}

// === Explore Mode ===
void exploreMode() {
  Serial.println("Exploring mode...");
  forward();
  delay(700);

  int dist = getDistance();
  if (dist < 15 && dist > 0) {
    reverse();
    delay(500);
    if (random(0, 2) == 0) turnLeft();
    else turnRight();
    delay(600);
  }
}

