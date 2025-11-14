#include <Wire.h>
#include <SPI.h>
#include "RF24.h"

// NRF24L01 pins
#define CE_PIN 7
#define CSN_PIN 8
RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001"; // same address on receiver

// MPU6050
const int MPU_ADDR = 0x68;

// Filtered accelerometer values
float ax_f = 0, ay_f = 0, az_f = 0;
const float ALPHA = 0.05;

// Comfortable hand tilt thresholds
const float Y_FORWARD = 0.20;
const float Y_BACK = -0.20;
const float Z_RIGHT = -0.20;
const float Z_LEFT = 0.40;

void setup() {
  Wire.begin();
  Serial.begin(9600);

  // Initialize MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0); // wake up
  Wire.endTransmission(true);

  // Initialize NRF24L01
  if (!radio.begin()) {
    Serial.println("NRF24L01 not responding!");
    while (1);
  }
  radio.setPALevel(RF24_PA_LOW);
  radio.openWritingPipe(address);
  radio.stopListening();

  Serial.println("Transmitter ready!");
}

void loop() {
  int16_t ax, ay, az;

  // Read accelerometer
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  ax = Wire.read() << 8 | Wire.read();
  ay = Wire.read() << 8 | Wire.read();
  az = Wire.read() << 8 | Wire.read();

  float ax_g = ax / 16384.0;
  float ay_g = ay / 16384.0;
  float az_g = az / 16384.0;

  // Low-pass filter
  ax_f = ALPHA * ax_g + (1 - ALPHA) * ax_f;
  ay_f = ALPHA * ay_g + (1 - ALPHA) * ay_f;
  az_f = ALPHA * az_g + (1 - ALPHA) * az_f;

  // Determine movement
  char letter = 'I'; // Idle
  if (ay_f > Y_FORWARD) letter = 'F';
  else if (ay_f < Y_BACK) letter = 'B';
  else if (az_f < Z_RIGHT) letter = 'R';
  else if (az_f > Z_LEFT) letter = 'L';

  // Send letter
  bool ok = radio.write(&letter, sizeof(letter));
  if (!ok) Serial.println("Send failed");

  // Debug
  Serial.print("X: "); Serial.print(ax_f,2);
  Serial.print(" Y: "); Serial.print(ay_f,2);
  Serial.print(" Z: "); Serial.print(az_f,2);
  Serial.print(" | Sent: "); Serial.println(letter);

  delay(50); // ~20 Hz update
}
