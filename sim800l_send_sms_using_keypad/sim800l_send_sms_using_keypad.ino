#include <SoftwareSerial.h>
#include <Keypad.h>

SoftwareSerial sim800l(10, 11); // RX, TX
char keys[4][4] = {{'1','2','3','A'},{'4','5','6','B'},{'7','8','9','C'},{'*','0','#','D'}};
byte rowPins[4] = {9,8,7,6};
byte colPins[4] = {5,4,3,2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);

String phone = "";
String message = "";
bool typingNumber = true;

void setup() {
  Serial.begin(9600);
  sim800l.begin(9600);
  Serial.println("Enter Phone Number:");
}

void loop() {
  char key = keypad.getKey();
  if(key){
    if(typingNumber){
      if(key=='#'){ typingNumber=false; Serial.println("Type message:"); return; }
      phone += key;
      Serial.print(key);
    } else {
      if(key=='#'){ sendSMS(phone, message); phone=""; message=""; typingNumber=true; Serial.println("Enter Phone Number:"); return; }
      message += key;
      Serial.print(key);
    }
  }
}

void sendSMS(String num, String msg){
  sim800l.println("AT+CMGF=1");
  delay(100);
  sim800l.println("AT+CMGS=\"" + num + "\"");
  delay(100);
  sim800l.println(msg);
  delay(100);
  sim800l.write(26); // CTRL+Z to send
  Serial.println("\nSMS Sent!");
}
