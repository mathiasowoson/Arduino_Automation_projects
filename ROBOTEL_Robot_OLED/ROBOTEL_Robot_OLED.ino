/*************************************************
   JECHOTECH ROBOT – FINAL STABLE UPGRADE
*************************************************/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>
#include <BluetoothSerial.h>

/* ================= OLED ================= */
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

/* ================= BLUETOOTH ============= */
BluetoothSerial SerialBT;

/* ================= SERVOS ================ */
Servo neckServo;
Servo earServo;

int neckPos = 50;
int neckTarget = 50;

int earPos = 90;
int earTarget = 90;

/* ================= MOTORS ================ */
#define M_L1 16
#define M_L2 13
#define M_R1 14
#define M_R2 17

/* ================= ULTRASONIC ================= */
#define TRIG_L 4
#define ECHO_L 34
#define TRIG_R 23
#define ECHO_R 19

/* ================= BUTTONS ================= */
#define B1 32   // A
#define B2 33   // B
#define B3 25   // C
#define B4 26   // ENTER

/* ================= MODES ================= */
enum Mode { AUTH, IDLE, BLUETOOTH, FOLLOW };
Mode mode = AUTH;

/* ================= AUTH ================= */
String password = "BABC";
String entered  = "";

/* ================= FACE STATE ================= */
bool eyesClosed = false;
bool mouthOpen = false;

int eyeOffset = 0;

unsigned long blinkStart = 0;
unsigned long nextBlink = 0;
unsigned long lastEyeMove = 0;
unsigned long lastMouthToggle = 0;

/* ================= SERVO TIMER ================= */
unsigned long lastServoUpdate = 0;

/* ================= BUTTON DEBOUNCE ================= */
bool pressed(int pin) {
  static unsigned long lastTime[40];
  if (digitalRead(pin) == LOW && millis() - lastTime[pin] > 250) {
    lastTime[pin] = millis();
    return true;
  }
  return false;
}

/* ================= AUTH SCREEN ================= */
void drawAuthScreen(String temp = "") {

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);

  display.setCursor(45, 5);
  display.print("JEC101");

  display.setCursor(25, 20);
  display.print("ENTER PIN...");

  display.setCursor(55, 40);

  if (temp == "")
    display.print("___");
  else
    display.print(temp);

  display.display();
}

/* ================= MODE INIT ================= */
void showModeInit(const char* txt) {

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(25, 30);
  display.print(txt);
  display.display();

  unsigned long t = millis();
  while (millis() - t < 300) {
    updateServos();
  }
}

/* ================= ULTRASONIC ================= */
long readUltrasonic(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 30000);
  long distance = duration * 0.0343 / 2;

  if (distance < 10 || distance > 130) return 400;
  return distance;
}

/* ================= SERVO UPDATE ================= */
void updateServos() {

  if (millis() - lastServoUpdate < 15) return;
  lastServoUpdate = millis();

  if (neckPos < neckTarget) neckPos++;
  if (neckPos > neckTarget) neckPos--;

  if (earPos < earTarget) earPos++;
  if (earPos > earTarget) earPos--;

  neckServo.write(neckPos);
  earServo.write(earPos);
}

/* ================= FACE ================= */
void updateFace(long dL, long dR) {

  unsigned long now = millis();

  if (now > nextBlink) {
    eyesClosed = true;
    blinkStart = now;
    nextBlink = now + random(3000, 6000);
  }

  if (eyesClosed && now - blinkStart > 150)
    eyesClosed = false;

  if (now - lastEyeMove > 400) {
    lastEyeMove = now;
    eyeOffset = random(-5, 6);
  }

  if (now - lastMouthToggle > 500) {
    lastMouthToggle = now;
    mouthOpen = !mouthOpen;
  }

  long d = min(dL, dR);

  if (d >= 10 && d <= 130) {
    if (dL < dR) neckTarget = 30;
    else neckTarget = 90;
  } else {
    neckTarget = 50;
  }

  static bool obstacle = false;

  if (d >= 10 && d <= 130) {
    if (!obstacle) {
      earTarget = 40;
      obstacle = true;
    }
  } else {
    if (obstacle) {
      earTarget = 90;
      obstacle = false;
    }
  }

  display.clearDisplay();

  int eyeY = 30;

  if (!eyesClosed) {
    display.fillCircle(40 + eyeOffset, eyeY, 6, WHITE);
    display.fillCircle(88 + eyeOffset, eyeY, 6, WHITE);
  } else {
    display.drawLine(34 + eyeOffset, eyeY, 46 + eyeOffset, eyeY, WHITE);
    display.drawLine(82 + eyeOffset, eyeY, 94 + eyeOffset, eyeY, WHITE);
  }

  if (mouthOpen)
    display.fillRect(54, 45, 20, 6, WHITE);
  else
    display.drawLine(54, 48, 74, 48, WHITE);

  display.display();
}

/* ================= MOTORS ================= */
void stopMotors() {
  digitalWrite(M_L1, LOW);
  digitalWrite(M_L2, LOW);
  digitalWrite(M_R1, LOW);
  digitalWrite(M_R2, LOW);
}

/* ================= MODES ================= */
void idleMode() {
  long dL = readUltrasonic(TRIG_L, ECHO_L);
  long dR = readUltrasonic(TRIG_R, ECHO_R);
  stopMotors();
  updateFace(dL, dR);
}

void followMode() {

  long dL = readUltrasonic(TRIG_L, ECHO_L);
  long dR = readUltrasonic(TRIG_R, ECHO_R);

  long d = min(dL, dR);

  /* ===== STOP IF OUT OF RANGE (>130cm) ===== */
  if (d > 130) {
    stopMotors();
  }

  /* ===== CRITICAL OBSTACLE (<10cm) ===== */
  else if (dL < 10 || dR < 10) {

    // Reverse 300ms
    digitalWrite(M_L1, LOW);
    digitalWrite(M_L2, HIGH);
    digitalWrite(M_R1, LOW);
    digitalWrite(M_R2, HIGH);
    delay(300);

    // Turn RIGHT 200ms
    digitalWrite(M_L1, HIGH);
    digitalWrite(M_L2, LOW);
    digitalWrite(M_R1, LOW);
    digitalWrite(M_R2, HIGH);
    delay(200);

    stopMotors();
  }

  /* ===== NORMAL FOLLOW (10–130cm) ===== */
  else if (d >= 10 && d <= 130) {

    // Turn toward neck direction first (200ms)
    if (neckTarget < 50) {
      // Turn LEFT
      digitalWrite(M_L1, LOW);
      digitalWrite(M_L2, HIGH);
      digitalWrite(M_R1, HIGH);
      digitalWrite(M_R2, LOW);
      delay(200);
    }
    else if (neckTarget > 50) {
      // Turn RIGHT
      digitalWrite(M_L1, HIGH);
      digitalWrite(M_L2, LOW);
      digitalWrite(M_R1, LOW);
      digitalWrite(M_R2, HIGH);
      delay(200);
    }

    // Then move forward
    digitalWrite(M_L1, HIGH);
    digitalWrite(M_L2, LOW);
    digitalWrite(M_R1, HIGH);
    digitalWrite(M_R2, LOW);
  }

  else {
    stopMotors();
  }

  updateFace(dL, dR);
}


void bluetoothMode() {

  if (SerialBT.available()) {
    String cmd = SerialBT.readStringUntil('\n');
    cmd.trim();
    cmd.toUpperCase();

    if (cmd == "FORWARD") {
      digitalWrite(M_L1, HIGH);
      digitalWrite(M_L2, LOW);
      digitalWrite(M_R1, HIGH);
      digitalWrite(M_R2, LOW);
    }
    else if (cmd == "STOP") {
      stopMotors();
    }
  }

  long dL = readUltrasonic(TRIG_L, ECHO_L);
  long dR = readUltrasonic(TRIG_R, ECHO_R);

  updateFace(dL, dR);
}

/* ================= SETUP ================= */
void setup() {

  Serial.begin(115200);
  SerialBT.begin("JECHOTECH_ROBOT");

  pinMode(TRIG_L, OUTPUT);
  pinMode(ECHO_L, INPUT);
  pinMode(TRIG_R, OUTPUT);
  pinMode(ECHO_R, INPUT);

  pinMode(M_L1, OUTPUT);
  pinMode(M_L2, OUTPUT);
  pinMode(M_R1, OUTPUT);
  pinMode(M_R2, OUTPUT);

  pinMode(B1, INPUT_PULLUP);
  pinMode(B2, INPUT_PULLUP);
  pinMode(B3, INPUT_PULLUP);
  pinMode(B4, INPUT_PULLUP);

  neckServo.attach(18);
  earServo.attach(27);

  Wire.begin(SDA_PIN, SCL_PIN);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  randomSeed(analogRead(35));

  drawAuthScreen();
}

/* ================= LOOP ================= */
void loop() {

  updateServos();

  /* ===== AUTH MODE ===== */
  if (mode == AUTH) {

    if (pressed(B1)) { drawAuthScreen("A"); delay(250); drawAuthScreen(); entered += "A"; }
    if (pressed(B2)) { drawAuthScreen("B"); delay(250); drawAuthScreen(); entered += "B"; }
    if (pressed(B3)) { drawAuthScreen("C"); delay(250); drawAuthScreen(); entered += "C"; }

    if (pressed(B4)) {

      if (entered == password) {

        display.clearDisplay();
        display.setCursor(25, 30);
        display.print("ACCESS GRANTED");
        display.display();
        delay(500);

        entered = "";
        mode = IDLE;
        showModeInit("IDLE MODE INIT");
      }
      else {

        display.clearDisplay();
        display.setCursor(35, 30);
        display.print("WRONG PIN");
        display.display();
        delay(500);

        entered = "";
        drawAuthScreen();
      }
    }

    return;
  }

  /* ===== MODE SWITCH ===== */
  if (pressed(B1)) { mode = IDLE; showModeInit("IDLE MODE INIT"); }
  if (pressed(B2)) { mode = BLUETOOTH; showModeInit("BT MODE INIT"); }
  if (pressed(B3)) { mode = FOLLOW; showModeInit("FOLLOW MODE INIT"); }

  if (mode == IDLE) idleMode();
  if (mode == BLUETOOTH) bluetoothMode();
  if (mode == FOLLOW) followMode();
}
