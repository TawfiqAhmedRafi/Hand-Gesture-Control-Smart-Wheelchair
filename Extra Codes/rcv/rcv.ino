#include <SPI.h>
#include "RF24.h"

// NRF24L01 pins
#define CE_PIN 4
#define CSN_PIN 5
RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001";

char receivedLetter;

void setup() {
  Serial.begin(115200);

  // Initialize NRF24L01
  if (!radio.begin()) {
    Serial.println("NRF24L01 not responding!");
    while (1);
  }
  radio.setPALevel(RF24_PA_LOW);
  radio.openReadingPipe(0, address);
  radio.startListening();

  Serial.println("Receiver ready!");
}

void loop() {
  if (radio.available()) {
    radio.read(&receivedLetter, sizeof(receivedLetter));
    Serial.print("Received: ");
    Serial.println(receivedLetter);
  }
}
