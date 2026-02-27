#define ledPin1 7
#define ledPin2 4
#define buzzer  8   // optional extra device

int valsRec[1];

void setup() {
  Serial.begin(9600);
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    valsRec[0] = Serial.parseInt();  // receive command from Python
    Serial.print("command: ");
    Serial.println(valsRec[0]);

    switch (valsRec[0]) {
      case 0:
        digitalWrite(ledPin1, LOW);   // LED1 OFF
        break;

      case 1:
        digitalWrite(ledPin1, HIGH);  // LED1 ON
        break;

      case 2:
        digitalWrite(ledPin2, HIGH);  // LED2 ON
        break;

      case 3:
        digitalWrite(ledPin2, LOW);   // LED2 OFF
        break;

      case 4:
        digitalWrite(ledPin1, HIGH);
        digitalWrite(ledPin2, HIGH);
        delay(200);
        digitalWrite(ledPin1, LOW);
        digitalWrite(ledPin2, LOW);
        delay(200);
        break;

      case 5:
        digitalWrite(buzzer, HIGH);   // turn ON buzzer
        delay(300);
        digitalWrite(buzzer, LOW);
        break;
    }
  }
}

