
#include <LiquidCrystal.h>
#include <DHT.h>

// Define pins for LCD
#define RS 13
#define EN 12
#define D4 11
#define D5 10
#define D6 9
#define D7 8

// Define DHT11 pin and type
#define DHTPIN 2      // Signal pin connected to D2
#define DHTTYPE DHT11 // Using DHT11 sensor

// Create LCD and DHT objects
LiquidCrystal lcd(RS, EN, D4, D5, D6, D7);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  lcd.begin(16, 2);  // Initialize the LCD
  dht.begin();       // Start DHT11 sensor
  lcd.print("Jecho Temperature");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Read humidity and temperature
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); // Celsius

  // Check if readings failed
  if (isnan(humidity) || isnan(temperature)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");
    delay(2000);
    return;
  }

  // Display readings on LCD
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print((char)223); // Degree symbol
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("Hum: ");
  lcd.print(humidity);
  lcd.print("%");

  delay(2000); // Update every 2 seconds
}
