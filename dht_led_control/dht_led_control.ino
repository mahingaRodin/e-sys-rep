#include <DHT.h>

#define DHTPIN 3        // DHT11 data pin
#define DHTPOWER 4      // DHT11 VCC pin
#define DHTGROUND 2     // DHT11 GND pin
#define LEDPIN 13       // Built-in LED pin
#define DHTTYPE DHT11   // Sensor type

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  pinMode(DHTPOWER, OUTPUT);
  pinMode(DHTGROUND, OUTPUT);
  digitalWrite(DHTPOWER, HIGH);
  digitalWrite(DHTGROUND, LOW);
  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, LOW);
  dht.begin();
}

void loop() {
  static unsigned long lastRead = 0;
  if (millis() - lastRead >= 2000) {
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();
    if (!isnan(temp) && !isnan(hum)) {
      Serial.print("{\"temperature\":");
      Serial.print(temp);
      Serial.print(",\"humidity\":");
      Serial.print(hum);
      Serial.println("}");
    }
    lastRead = millis();
  }

  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    if (command == "{\"led\":\"ON\"}") {
      digitalWrite(LEDPIN, HIGH);
    } else if (command == "{\"led\":\"OFF\"}") {
      digitalWrite(LEDPIN, LOW);
    }
  }
}