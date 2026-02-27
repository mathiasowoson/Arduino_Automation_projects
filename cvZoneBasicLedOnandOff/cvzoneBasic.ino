
#define ledPin1 7
#define ledPin2 4
int valsRec[1];

void setup() {
  Serial.begin(9600);
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    valsRec[0] = Serial.parseInt();
    if (valsRec[0] == 1) {
        digitalWrite(ledPin1, 1);
        digitalWrite(ledPin2, 0);
    }

    else if (valsRec[0] == 0){
      digitalWrite(ledPin2, 1);
      digitalWrite(ledPin1, 0);
    } 
  } else {
     digitalWrite(ledPin2, 0);
     digitalWrite(ledPin1, 0);
  }
}
