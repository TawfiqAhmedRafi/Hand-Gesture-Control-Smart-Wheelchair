#include <SPI.h>
#include "RF24.h"

// ---------------- Motor Pins ----------------
#define ENA 32
#define ENB 33
#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

// ---------------- NRF24L01 Pins ----------------
#define CE_PIN 4
#define CSN_PIN 5
RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001";

char receivedLetter;

// ---------------- Motor Speed ----------------
const int MAX_SPEED = 255;
const int forwardSpeed = MAX_SPEED * 0.55;
const int turnSpeed    = MAX_SPEED * 0.4;

// ---------------- Timeout ----------------
unsigned long lastReceiveTime = 0;
const unsigned long TIMEOUT_MS = 200;  // Stop motors if no message received in 200ms

// ---------------- HC-SR04 Pins ----------------
#define TRIG_PIN_REAR 13
#define ECHO_PIN_REAR 12

#define TRIG_PIN_REAR_SIDE 21   // new TRIG pin
#define ECHO_PIN_REAR_SIDE 22   // new ECHO pin
// ---------------- Buzzer ----------------
#define BUZZER_PIN 15

// ---------------- Motor Functions ----------------
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(0, forwardSpeed);
  ledcWrite(1, forwardSpeed);
}

void backward(int speed = forwardSpeed * 0.8) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(0, speed);
  ledcWrite(1, speed);
}

void left() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(0, turnSpeed);
  ledcWrite(1, forwardSpeed);
}

void right() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(0, forwardSpeed);
  ledcWrite(1, turnSpeed);
}

void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}

// ---------------- HC-SR04 Functions ----------------
long readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms
  long distance = duration * 0.034 / 2; // cm
  return distance;
}

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);

  // Motor pin modes
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // PWM setup
  ledcSetup(0, 1000, 8);
  ledcSetup(1, 1000, 8);
  ledcAttachPin(ENA, 0);
  ledcAttachPin(ENB, 1);

  // HC-SR04 pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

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
  int currentBackwardSpeed = forwardSpeed;

  // Read rear distance continuously
  long distance = readDistanceCM();
  
  Serial.print("Rear distance: ");
  Serial.print(distance);
  Serial.print(" cm");

  // Check if a command is received
  if (radio.available()) {
    radio.read(&receivedLetter, sizeof(receivedLetter));
    lastReceiveTime = millis();

    Serial.print(" | Received: ");
    Serial.println(receivedLetter);

    switch (receivedLetter) {
      case 'F': forward(); break;
      case 'B': backward(); break;
      case 'L': left(); break;
      case 'R': right(); break;
      case 'I': stopMotor(); break;
      default: stopMotor(); break;
    }
  } else {
    Serial.println(); // just end the line if no command
  }

  // ---------------- Backward obstacle avoidance ----------------
  if (receivedLetter == 'B') {
    if (distance > 0 && distance < 20) {        // Stop if too close
      stopMotor();
      digitalWrite(BUZZER_PIN, HIGH);
    }
    else if (distance > 0 && distance < 50) {  // Slow down if moderately close
      currentBackwardSpeed = forwardSpeed * 0.5; // reduce 20%
      backward(currentBackwardSpeed);
      digitalWrite(BUZZER_PIN, HIGH);
    } else {                                   // Safe distance
      backward(forwardSpeed);
      digitalWrite(BUZZER_PIN, LOW);
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // ---------------- Check timeout ----------------
  if (millis() - lastReceiveTime > TIMEOUT_MS) {
    stopMotor();
    digitalWrite(BUZZER_PIN, LOW);
  }

// small delay to make Serial output readable
}

