#define BLYNK_TEMPLATE_ID "TMPL6fnwpQUE9"
#define BLYNK_TEMPLATE_NAME "Heart"
#define BLYNK_AUTH_TOKEN "vI_XGMyFBnUunXPS9Jxbvm_0OJor2HU5"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include "MAX30100_PulseOximeter.h"

// WiFi credentials
char ssid[] = "iPhone";       // Your WiFi SSID
char pass[] = "11111111000";  // Your WiFi Password

// MAX30100 object
PulseOximeter pox;
uint32_t tsLastReport = 0;
#define REPORTING_PERIOD_MS 1000

// Beat detected callback
void onBeatDetected() {
  Serial.println("❤️ Beat detected!");
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Initializing...");

  // Connect to WiFi + Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Initialize I2C for MAX30100
  Wire.begin(D2, D1);  // SDA = D2 (GPIO4), SCL = D1 (GPIO5)

  // Initialize MAX30100 sensor
  if (!pox.begin()) {
    Serial.println("❌ MAX30100 initialization FAILED!");
    while (1);
  } else {
    Serial.println("✅ MAX30100 initialization SUCCESS!");
  }

  // Set LED current (adjust if readings unstable)
  pox.setIRLedCurrent(MAX30100_LED_CURR_24MA);

  // Optional beat detection callback
  pox.setOnBeatDetectedCallback(onBeatDetected);
}

void loop() {
  Blynk.run();
  pox.update();

  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    tsLastReport = millis();

    float hr = pox.getHeartRate();
    float spo2 = pox.getSpO2();

    // Print to Serial Monitor
    Serial.print("Heart Rate: ");
    Serial.print(hr);
    Serial.print(" bpm | SpO2: ");
    Serial.print(spo2);
    Serial.println(" %");

    // Send to Blynk
    Blynk.virtualWrite(V0, hr);   // Heart rate widget
    Blynk.virtualWrite(V1, spo2); // SpO2 widget
  }
}
