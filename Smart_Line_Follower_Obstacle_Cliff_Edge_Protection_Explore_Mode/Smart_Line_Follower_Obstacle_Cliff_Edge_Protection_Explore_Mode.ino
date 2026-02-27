// Smart Line Follower + Obstacle + Cliff Edge Protection + Explore Mode
// For Arduino + L298N Motor Driver + 5 IR sensors + ultrasonic sensor
// By jechotechsolutions

#define ENA 5
#define IN1 6
#define IN2 7
#define ENB 9
#define IN3 10
#define IN4 11

// === Line Tracing IR Sensors ===
#define L_S 2      // Left sensor
#define R_S 4      // Right sensor
#define B_S 3      // Back middle sensor

// === Ultrasonic Sensor ===
#define TRIG 8
#define ECHO 12

// === Cliff/Fall Sensors ===
#define FL_H A0    // Front middle cliff IR
#define BR_H A1    // Back cliff IR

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
  pinMode(B_S, INPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(FL_H, INPUT);
  pinMode(BR_H, INPUT);

  randomSeed(analogRead(0));

  Serial.println("Smart Line Follower Initialized...");
}

void loop() {
  // === Read Line Sensors ===
  int leftSensor = digitalRead(L_S);
  int rightSensor = digitalRead(R_S);
  int backSensor = digitalRead(B_S);

  // === Read Cliff Sensors ===
  int frontCliff = analogRead(FL_H);
  int backCliff = analogRead(BR_H);

  bool cliffFront = (frontCliff < 300); // detect drop ahead
  bool cliffBack = (backCliff < 300);   // detect drop behind

  // === Read Ultrasonic Distance ===
  distance = getDistance();

  // === Cliff / Fall Prevention ===
  if (cliffFront) {
    Serial.println("Cliff ahead! Reversing...");
    stopRobot();
    reverse();
    delay(600);
    turnRight();
    delay(400);
    return;
  }

  if (cliffBack) {
    Serial.println("Cliff behind! Moving forward...");
    stopRobot();
    forward();
    delay(600);
    turnLeft();
    delay(400);
    return;
  }

  // === Obstacle Avoidance ===
  if (distance < 15 && distance > 0) {
    Serial.println("Obstacle detected!");
    stopRobot();
    reverse();
    delay(500);
    if (random(0, 2) == 0) turnLeft();
    else turnRight();
    delay(600);
    return;
  }

  // === Smart Line Following ===
  if (leftSensor == 0 && rightSensor == 0 && backSensor == 0) {
    forward();
  } 
  else if (leftSensor == 1 && rightSensor == 0) {
    turnRight();
  } 
  else if (leftSensor == 0 && rightSensor == 1) {
    turnLeft();
  } 
  else if (leftSensor == 1 && rightSensor == 1 && backSensor == 0) {
    stopRobot();
    exploreMode();
  } 
  else if (backSensor == 1 && leftSensor == 0 && rightSensor == 0) {
    Serial.println("Re-aligning to track...");
    forward();
    delay(300);
  } 
  else {
    exploreMode();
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

// === Explore Mode (Random Drive) ===
void exploreMode() {
  Serial.println("Exploring mode...");
  forward();
  delay(700);

  int dist = getDistance();
  if (dist < 20 && dist > 0) {
    reverse();
    delay(500);
    if (random(0, 2) == 0) turnLeft();
    else turnRight();
    delay(600);
  }
}
