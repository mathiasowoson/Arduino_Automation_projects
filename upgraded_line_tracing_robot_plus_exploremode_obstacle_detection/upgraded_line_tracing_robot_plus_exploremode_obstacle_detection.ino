// Smart Line Follower + Obstacle + 4-corner Pothole Detection
// Designed for L298N Motor Driver + Arduino
// By Victoria

#define ENA 5
#define IN1 6
#define IN2 7
#define ENB 9
#define IN3 10
#define IN4 11

#define L_S 2      // Left line sensor
#define R_S 4      // Right line sensor
#define TRIG 8     // Ultrasonic trigger
#define ECHO 12    // Ultrasonic echo

// Four IR sensors for pothole detection
#define FL_H A0    // Front-left IR
#define FR_H A1    // Front-right IR
#define RL_H A2    // Rear-left IR
#define RR_H A3    // Rear-right IR

int speedMotor = 130;
long duration;
int distance;

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(L_S, INPUT);
  pinMode(R_S, INPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(FL_H, INPUT);
  pinMode(FR_H, INPUT);
  pinMode(RL_H, INPUT);
  pinMode(RR_H, INPUT);

  randomSeed(analogRead(0));
}

void loop() {
  int leftSensor = digitalRead(L_S);
  int rightSensor = digitalRead(R_S);

  int fl = analogRead(FL_H);
  int fr = analogRead(FR_H);
  int rl = analogRead(RL_H);
  int rr = analogRead(RR_H);

  bool frontHole = (fl < 300 || fr < 300);
  bool rearHole = (rl < 300 || rr < 300);
  bool bigHole = (frontHole && rearHole);

  distance = getDistance();

  // === Line Following Mode ===
  if (leftSensor == 0 && rightSensor == 0) {
    forward();
  } else if (leftSensor == 1 && rightSensor == 0) {
    turnRight();
  } else if (leftSensor == 0 && rightSensor == 1) {
    turnLeft();
  } else if (leftSensor == 1 && rightSensor == 1) {
    stopRobot();
    exploreMode();
  }

  // === Obstacle Detection ===
  if (distance < 15) {
    stopRobot();
    Serial.println("Obstacle ahead! Reversing to start...");
    reverseToStart();
  }

  // === Pothole Detection ===
  if (bigHole) {
    Serial.println("Large pothole detected!");
    stopRobot();
    reverse();
    delay(1000);
    turnRight();
    delay(700);
  } else if (frontHole) {
    Serial.println("Front pothole detected!");
    stopRobot();
    reverse();
    delay(600);
    turnLeft();
    delay(700);
  } else if (rearHole) {
    Serial.println("Rear pothole detected!");
    stopRobot();
    forward();
    delay(500);
    turnRight();
    delay(700);
  }
}

// === Movement Functions ===
void forward() {
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void reverse() {
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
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

// === Ultrasonic Distance Measurement ===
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

// === Random Exploration Mode ===
void exploreMode() {
  Serial.println("No line! Exploring environment...");
  forward();
  delay(600);

  int dist = getDistance();
  if (dist < 20) {
    reverse();
    delay(600);
    if (random(0, 2) == 0) turnLeft();
    else turnRight();
    delay(500);
  }
}

// === Reverse to Starting Point ===
void reverseToStart() {
  for (int i = 0; i < 3; i++) {
    reverse();
    delay(800);
    stopRobot();
    delay(200);
  }
}

