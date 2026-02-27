
#define BLYNK_TEMPLATE_ID "TMPL2k0bvbtgH"
#define BLYNK_TEMPLATE_NAME "Automatic light"
#define BLYNK_AUTH_TOKEN "LFtZF9f-y0hcn0PezDMVLt9OCiBjcJto"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "ESPNET";
char pass[] = "12345678";

#define LED0 2   // LED connected to GPIO 5
#define LED1 4
#define LED2 17

BLYNK_WRITE(V0)
{
  int value = param.asInt();    // 0 = OFF, 1 = ON
  digitalWrite(LED0, value);     // Turn LED ON or OFF
}

BLYNK_WRITE(V1)
{
  int value = param.asInt();    // 0 = OFF, 1 = ON
  digitalWrite(LED1, value);     // Turn LED ON or OFF
}

BLYNK_WRITE(V2)
{
  int value = param.asInt();    // 0 = OFF, 1 = ON
  digitalWrite(LED2, value);     // Turn LED ON or OFF
}

void setup() {
  pinMode(LED0, OUTPUT);
  digitalWrite(LED0, LOW);

  pinMode(LED1, OUTPUT);
  digitalWrite(LED1, LOW);

  pinMode(LED2, OUTPUT);
  digitalWrite(LED2, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();
}

