#define RXD 16
#define TXD 17


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD, TXD);

  delay(8000);

  Serial2.println("ATE1");
  delay(500);
  Serial2.println("AT+CMIC=0,14");
  delay(500);
  Serial2.println("AT+CLVL=100");
  delay(500);
  Serial2.println("AT+SIDET=1");

  // delay(5000);
  Serial.println("System Ready. Type 'c' to call, 'h' to hang up, 'a' to answer.");

}

void loop() {
  // put your main code here, to run repeatedly:
  if (Serial.available()){
    char command = Serial.read();

    if (command == 'c'){
      Serial.println("Dialing...");
      Serial2.println("ATD+2348144128561;");
    }

    else if (command == 'h'){
      Serial.println("Hanging up.....");
      Serial2.println("ATH");
    }

    else if (command == 'a'){
      Serial.print("Answering Call...");
      Serial2.println("ATA");
    }

  }

  if (Serial2.available()){
    Serial.write(Serial2.read());
  }

}
