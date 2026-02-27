#include <SoftwareSerial.h>
#include <Keypad.h>

// keypad configurations
char keys[4][4] = {{'1','2','3','A'},{'4','5','6','B'},{'7','8','9','C'},{'*','0','#','D'}};
byte rowPins[4] = {9,8,7,6};
byte colPins[4] = {5,4,3,2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);

String phoneNumber = "";

// sim800l configuration
SoftwareSerial sim800l(10, 11); // RX, TX

void setup() {
  Serial.begin(9600);
  sim800l.begin(9600);
  Serial.println("Type number then press # to call");
}

void loop() {
  char key = keypad.getKey();
  if(key){
    if(key == '#'){ makeCall(phoneNumber); phoneNumber=""; return; }
    phoneNumber += key;
    Serial.print(key);
  }
}

void makeCall(String num){
  sim800l.println("ATD" + num + ";"); // Dial number
  Serial.println("\nCalling " + num);
}
