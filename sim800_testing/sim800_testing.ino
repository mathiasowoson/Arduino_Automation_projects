#include <SoftwareSerial.h>

// Create software serial for SIM800L
SoftwareSerial sim800(7, 8); // RX, TX

void setup() {
  Serial.begin(9600);      // Serial Monitor
  sim800.begin(9600);      // SIM800L baud rate
  delay(2000);

  Serial.println("SIM800L Handshake Test");
  Serial.println("----------------------");

  // Basic tests
  sendCommand("AT");          // Handshake
  sendCommand("ATE0");        // Turn echo off
  sendCommand("AT+CPIN?");    // SIM status
  sendCommand("AT+CSQ");      // Signal strength
  sendCommand("AT+CREG?");    // Network registration
}

void loop() {
  // Forward SIM800L data to Serial Monitor
  if (sim800.available()) {
    Serial.write(sim800.read());
  }

  // Optional: send commands manually from Serial Monitor
  if (Serial.available()) {
    sim800.write(Serial.read());
  }
}

// Simple function to send AT command
void sendCommand(const char* cmd) {
  Serial.print("Sending: ");
  Serial.println(cmd);

  sim800.println(cmd);
  delay(2000); // wait for response

  while (sim800.available()) {
    Serial.write(sim800.read());
  }
  Serial.println();
}
