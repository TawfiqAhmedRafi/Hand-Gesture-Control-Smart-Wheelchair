#define BLYNK_TEMPLATE_NAME "Heart"
#define BLYNK_AUTH_TOKEN "vI_XGMyFBnUunXPS9Jxbvm_0OJor2HU5"
#define BLYNK_TEMPLATE_ID "TMPL6fnwpQUE9"

#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "iPhone";
char pass[] = "11111111000";

#define REPORTING_PERIOD_MS 1000

PulseOximeter pox;
uint32_t tsLastReport = 0;

void onBeatDetected() {
  Serial.println("Beat!");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(22, 16); // SDA=22, SCL=16

  Serial.println("Connecting to WiFi...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Initializing MAX30100...");
  if (!pox.begin()) {
    Serial.println("MAX30100 FAILED");
    while (true);
  }
  Serial.println("MAX30100 SUCCESS");

  pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA);
  pox.setOnBeatDetectedCallback(onBeatDetected);
}

void loop() {
  Blynk.run();
  pox.update();

  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    float hr = pox.getHeartRate();
    float spo2 = pox.getSpO2();

    
      Serial.print("Heart Rate: "); Serial.print(hr);
      Serial.print(" bpm / SpO2: "); Serial.print(spo2); Serial.println(" %");

      Blynk.virtualWrite(V0, hr);
      Blynk.virtualWrite(V1, spo2);
    

    tsLastReport = millis();
  }
}
