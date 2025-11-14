#define BLYNK_TEMPLATE_NAME "Heart"
#define BLYNK_AUTH_TOKEN "vI_XGMyFBnUunXPS9Jxbvm_0OJor2HU5"
#define BLYNK_TEMPLATE_ID "TMPL6fnwpQUE9"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include "MAX30100_PulseOximeter.h"

// WiFi credentials
char ssid[] = "iPhone";   // Your WiFi SSID
char pass[] = "11111111000"; // Your WiFi Password

// MAX30100
PulseOximeter pox;
uint32_t tsLastReport = 0;
#define REPORTING_PERIOD_MS 1000

// Beat detected callback (optional)
void onBeatDetected() {
  Serial.println("Beat detected!");
}

void setup() {
  Serial.begin(115200);

  // Connect to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Initialize MAX30100
  if (!pox.begin()) {
    Serial.println("MAX30100 INIT FAILED");
    while (1); // Stop if sensor not found
  } else {
    Serial.println("MAX30100 INIT SUCCESS");
  }

  // Set LED current for better reading
  pox.setIRLedCurrent(MAX30100_LED_CURR_24MA);

  // Register beat detection callback (optional)
  pox.setOnBeatDetectedCallback(onBeatDetected);
}

void loop() {
  Blynk.run();
  pox.update();

  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    tsLastReport = millis();

    float hr = pox.getHeartRate();
    float spo2 = pox.getSpO2();

    // Print values to Serial Monitor
    Serial.print("Heart Rate: ");
    Serial.print(hr);
    Serial.print(" bpm | SpO2: ");
    Serial.print(spo2);
    Serial.println(" %");

    // Send values to Blynk App widgets
    Blynk.virtualWrite(V0, hr);
    Blynk.virtualWrite(V1, spo2);
  }
}