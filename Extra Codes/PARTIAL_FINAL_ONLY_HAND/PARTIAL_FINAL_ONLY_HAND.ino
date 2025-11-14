#include <SPI.h>
#include "RF24.h"

// ---------------- Motor Pins ----------------
#define ENA 32   // Left motor enable (PWM)
#define ENB 33   // Right motor enable (PWM)
#define IN1 25   // Left motor IN1
#define IN2 26   // Left motor IN2
#define IN3 27   // Right motor IN3
#define IN4 14   // Right motor IN4

// ---------------- NRF24L01 Pins ----------------
#define CE_PIN 4
#define CSN_PIN 5
RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001";

char receivedLetter;

// ---------------- Motor Speed ----------------
const int MAX_SPEED = 255;        // Maximum PWM value
const int forwardSpeed = MAX_SPEED * 0.6;  // 60% of max → reduce 40%
const int turnSpeed    = MAX_SPEED * 0.45;  // 50% of max → reduce 50%

// ---------------- Motor Functions ----------------
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(0, forwardSpeed);
  ledcWrite(1, forwardSpeed);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(0, forwardSpeed);
  ledcWrite(1, forwardSpeed);
}

void left() {
  // Smooth left turn: left motor slower, right motor normal
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);   // Left motor forward
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);   // Right motor forward
  ledcWrite(0, turnSpeed);  // Left motor slower
  ledcWrite(1, forwardSpeed); // Right motor normal
}

void right() {
  // Smooth right turn: right motor slower, left motor normal
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);   // Left motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);   // Right motor forward
  ledcWrite(0, forwardSpeed); // Left motor normal
  ledcWrite(1, turnSpeed);    // Right motor slower
}

void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);

  // Motor pin modes
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Setup PWM channels for ENA & ENB
  ledcSetup(0, 1000, 8);  // Channel 0 for ENA
  ledcSetup(1, 1000, 8);  // Channel 1 for ENB
  ledcAttachPin(ENA, 0);
  ledcAttachPin(ENB, 1);

  stopMotor();

  // NRF24L01 setup
  if (!radio.begin()) {
    Serial.println("NRF24L01 not responding!");
    while (1);
  }
  radio.setPALevel(RF24_PA_LOW);
  radio.openReadingPipe(0, address);
  radio.startListening();

  Serial.println("Receiver ready!");
}

// ---------------- Loop ----------------
void loop() {
  if (radio.available()) {
    radio.read(&receivedLetter, sizeof(receivedLetter));
    Serial.print("Received: ");
    Serial.println(receivedLetter);

    switch (receivedLetter) {
      case 'F': forward(); break;
      case 'B': backward(); break;
      case 'L': left(); break;
      case 'R': right(); break;
      case 'I': stopMotor(); break;
      default: stopMotor(); break;
    }
  }
}
