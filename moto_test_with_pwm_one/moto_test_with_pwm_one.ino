#include <LiquidCrystal.h>

#define RS 13
#define EN 12
#define D4 11
#define D5 10
#define D6 9
#define D7 8

#define ENA 3
#define ENB 6
#define IN1 5
#define IN2 4
#define IN3 7
#define IN4 2
#define fButton A0
#define rButton A1

int highSpeed = 200;
int lessSpeed = 150;
int noSpeed = 0;
int fButtonState;
int rButtonState;

LiquidCrystal lcd(RS, EN, D4, D5, D6, D7);

void forward() {
  analogWrite(ENA, highSpeed);
  analogWrite(ENB, highSpeed);
  
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Forward");
}

void reverse() {
  analogWrite(ENA, lessSpeed);
  analogWrite(ENB, lessSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Reverse");
}

void stop() {
  analogWrite(ENA, noSpeed);
  analogWrite(ENB, noSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Stopped");
}

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(fButton, INPUT);
  pinMode(rButton, INPUT);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Motor control");
}

void loop() {
  fButtonState = digitalRead(fButton);
  rButtonState = digitalRead(rButton);

  if (fButtonState == HIGH && rButtonState == LOW) {
    forward();
  } 
  else if (rButtonState == HIGH && fButtonState == LOW) {
    reverse();
  } 
  else if (fButtonState == HIGH && rButtonState == HIGH) {
    stop();
  } 
  else {
    stop();
  }

  delay(500);
}

