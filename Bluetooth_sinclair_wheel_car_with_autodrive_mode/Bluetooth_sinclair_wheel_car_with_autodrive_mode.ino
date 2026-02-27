#include <BluetoothSerial.h>
#include <ESP32Servo.h>

BluetoothSerial SerialBT;

// ---------------- DUAL MOTOR PINS ----------------
const int IN1_L = 18;   // Left motor
const int IN2_L = 19;

const int IN1_R = 22;   // Right motor
const int IN2_R = 23;

// ---------------- SERVO ---------------------
Servo steeringServo;
const int SERVO_PIN = 21;

const int LEFT_ANGLE = 45;
const int STRAIGHT_ANGLE = 25;
const int RIGHT_ANGLE = 10;

// ---------------- ULTRASONIC ----------------
const int TRIG = 15;
const int ECHO = 4;

// ---------------- IR SENSOR (BACK) ---------
const int IR_PIN = 17;   // LOW = obstacle

// -------------- AUTO DRIVE FLAG --------------
bool autoMode = false;

// ======================================================
// HELPER FUNCTIONS
// ======================================================

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 20000);
  long distance = duration * 0.034 / 2;
  return distance;
}

// MOTION CONTROL FOR TWO MOTORS
void forward() {
  digitalWrite(IN1_L, HIGH);
  digitalWrite(IN2_L, LOW);
  digitalWrite(IN1_R, HIGH);
  digitalWrite(IN2_R, LOW);
}

void backward() {
  digitalWrite(IN1_L, LOW);
  digitalWrite(IN2_L, HIGH);
  digitalWrite(IN1_R, LOW);
  digitalWrite(IN2_R, HIGH);
}

void stopCar() {
  digitalWrite(IN1_L, LOW);
  digitalWrite(IN2_L, LOW);
  digitalWrite(IN1_R, LOW);
  digitalWrite(IN2_R, LOW);
  steeringServo.write(STRAIGHT_ANGLE);
}

void turnLeft() {
  // Motor logic
  digitalWrite(IN1_L, LOW);
  digitalWrite(IN2_L, HIGH);  // stop left motor
  digitalWrite(IN1_R, HIGH);
  digitalWrite(IN2_R, LOW);  // right motor forward

  // Servo logic
  steeringServo.write(RIGHT_ANGLE);
}

void turnRight() {
  // Motor logic
  digitalWrite(IN1_L, HIGH);
  digitalWrite(IN2_L, LOW);  // stop right motor
  digitalWrite(IN1_R, LOW);
  digitalWrite(IN2_R, HIGH);  // left motor forward

  // Servo logic
  steeringServo.write(LEFT_ANGLE);
}

// ======================================================
// AUTO MODE
// ======================================================
void autoDrive() {
  
  if (SerialBT.available()) {
    // RECEIVED NEW COMMAND, BREAK AUTO MODE IMMEDIATELY
    autoMode = false;
    stopCar();
    return;
  }

  long dist = getDistance();

  if (dist > 30) {
    steeringServo.write(STRAIGHT_ANGLE);
    forward();
  } else {
    stopCar();
    delay(200);
    backward();
    delay(600);
    stopCar();

    int randTurn = random(0, 2);
    if (randTurn == 0) turnLeft();
    else turnRight();

    delay(600);
    forward();
    delay(700);
    stopCar();
  }

  // BACK IR only in auto mode
  int irBack = digitalRead(IR_PIN);
  if (irBack == LOW) {
    stopCar();
    delay(200);
    forward();
    delay(600);
    turnLeft();
    delay(400);
    stopCar();
  }
}

// ======================================================
// SETUP
// ======================================================
void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(0));

  pinMode(IN1_L, OUTPUT);
  pinMode(IN2_L, OUTPUT);
  pinMode(IN1_R, OUTPUT);
  pinMode(IN2_R, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(IR_PIN, INPUT);

  steeringServo.attach(SERVO_PIN);
  steeringServo.write(STRAIGHT_ANGLE);

  SerialBT.begin("ESP32-CAR");
}

// ======================================================
// LOOP
// ======================================================
void loop() {

  // ---------- AUTO MODE ----------
  if (autoMode) {
    autoDrive();
    return;
  }

  // ---------- MANUAL MODE ----------
  if (SerialBT.available()) {
    char cmd = SerialBT.read();

    switch (cmd) {

      case 'F': autoMode = false; forward(); break;
      case 'B': autoMode = false; backward(); break;
      case 'L': autoMode = false; turnLeft(); break;
      case 'R': autoMode = false; turnRight(); break;

      case 'O':  // activate auto mode
        stopCar();
        autoMode = true;
        break;

      case 'S':
        autoMode = false;
        stopCar();
        break;

      case 'A':  // 3 left spins
        autoMode = false;
        stopCar(); delay(300);
        for (int i = 0; i < 3; i++) { turnLeft(); delay(500); forward(); delay(500); }
        stopCar();
        break;

      case 'C':  // 3 right spins
        autoMode = false;
        for (int i = 0; i < 3; i++) { turnRight(); delay(500); forward(); delay(500); }
        stopCar();
        break;

      case 'D':  // parking
        autoMode = false;
        stopCar(); delay(300);
        forward(); delay(600);
        stopCar(); delay(300);
        backward(); delay(600);
        turnRight(); delay(600);
        backward(); delay(600);
        turnLeft(); delay(600);
        stopCar();
        break;

      default:
        autoMode = false;
        stopCar();
        break;
    }
  }
}
