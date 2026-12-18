
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <string.h>

// WIFI 
const char* ssid = "FRITZ!Box 7530 RI"; 
const char* password = "09671949357893225712"; 
// Pulsar IoT 
const char* serverUrl = "https://request.pulsar.datalabrotterdam.nl/bin/2e26fe2a456659f36074c2b64d4610b9";
// LDR
const int adcPin = 36;

// SPI-pinnen
#define SS_PIN   5
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23

SPISettings settings(100000, MSBFIRST, SPI_MODE0);

void setup() {
  Serial.begin(115200);

  // LDR instellen
  analogReadResolution(12);

  // SPI instellen
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);

  pinMode(SS_PIN, OUTPUT);
  digitalWrite(SS_PIN, HIGH);

  // WIFI verbinden
  WiFi.begin(ssid, password);

  Serial.print("Verbinden met wifi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Verbonden met wifi!");
  Serial.println(WiFi.localIP());
}

void loop() {

  // 1. LDR meten
  int adcValue = analogRead(adcPin);
  float spanningLDR = adcValue * 3.3f / 4095.0f;

  // 2. Potmeter ontvangen via SPI
  byte ontvangen[5];

  SPI.beginTransaction(settings);

  digitalWrite(SS_PIN, LOW);
  delay(10);

  for (int i = 0; i < 5; i++) {
    ontvangen[i] = SPI.transfer(0x00);
  }

  digitalWrite(SS_PIN, HIGH);

  SPI.endTransaction();

  // 3. SPI-data controleren
  bool geldigeData = (ontvangen[0] == 0xAA);

  if (!geldigeData) {
    Serial.println("Geen geldige SPI-data ontvangen!");
    delay(1000);
    return;
  }

  // 4. Float uitlezen
  float spanningPotmeter;
  memcpy(&spanningPotmeter, &ontvangen[1], 4);

  // 5. Waarden printen
  Serial.print("Spanning LDR: ");
  Serial.print(spanningLDR, 3);
  Serial.println(" V");

  Serial.print("Spanning potmeter: ");
  Serial.print(spanningPotmeter, 3);
  Serial.println(" V");

  // 6. Versturen naar server
  if (WiFi.status() == WL_CONNECTED) {

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;

    if (http.begin(client, serverUrl)) {

      http.addHeader("Content-Type", "application/json");

      String jsonData =
        "{\"spanning_ldr\":" + String(spanningLDR, 3) +
        ",\"spanning_potmeter\":" + String(spanningPotmeter, 3) + "}";

      Serial.println();
      Serial.println("JSON versturen:");
      Serial.println(jsonData);

      int httpCode = http.POST(jsonData);

      if (httpCode >= 200 && httpCode < 300) {
        Serial.println("Data succesvol verstuurd!");
        Serial.print("HTTP status: ");
        Serial.println(httpCode);
        Serial.println(http.getString());
      } else {
        Serial.print("HTTP fout: ");
        Serial.println(httpCode);
        Serial.println(http.getString());
      }

      http.end();

    } else {
      Serial.println("HTTP-client initialiseren mislukt!");
    }

  } else {
    Serial.println("Wifi verbinding verbroken!");
  }

  Serial.println("-------------------------");

  delay(5000);
}
