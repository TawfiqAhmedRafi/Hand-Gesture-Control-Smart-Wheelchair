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
const int forwardSpeed = MAX_SPEED * 0.5;
const int turnSpeed    = MAX_SPEED * 0.35;

// ---------------- Timeout ----------------
unsigned long lastReceiveTime = 0;
const unsigned long TIMEOUT_MS = 200;  // Stop motors if no message received in 200ms

// ---------------- HC-SR04 Pins ----------------
#define TRIG_PIN_REAR 13
#define ECHO_PIN_REAR 12
#define TRIG_PIN_REAR_SIDE 21
#define ECHO_PIN_REAR_SIDE 34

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
long readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000); // timeout 30ms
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
  pinMode(TRIG_PIN_REAR, OUTPUT);
  pinMode(ECHO_PIN_REAR, INPUT);
  pinMode(TRIG_PIN_REAR_SIDE, OUTPUT);
  pinMode(ECHO_PIN_REAR_SIDE, INPUT);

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

  // Read both rear distances
  long rearDist = readDistanceCM(TRIG_PIN_REAR, ECHO_PIN_REAR);
  long sideDist = readDistanceCM(TRIG_PIN_REAR_SIDE, ECHO_PIN_REAR_SIDE);

  // Always show sensor readings + command
  Serial.print("[Rear1] ");
  Serial.print(rearDist);
  Serial.print(" cm | [Rear2] ");
  Serial.print(sideDist);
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
    Serial.println();
  }

  // ---------------- Backward obstacle avoidance ----------------
  if (receivedLetter == 'B') {
    if ((rearDist > 0 && rearDist < 20) || (sideDist > 0 && sideDist < 20)) {
      stopMotor();  
      digitalWrite(BUZZER_PIN, HIGH);   // buzzer ON only when too close
    }
    else if ((rearDist > 0 && rearDist < 50) || (sideDist > 0 && sideDist < 50)) {
      currentBackwardSpeed = forwardSpeed * 0.5; 
      backward(currentBackwardSpeed);
      digitalWrite(BUZZER_PIN, HIGH);    
    } else {
      backward(forwardSpeed);
      digitalWrite(BUZZER_PIN, LOW);
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // ---------------- Timeout check ----------------
  if (millis() - lastReceiveTime > TIMEOUT_MS) {
    stopMotor();
    digitalWrite(BUZZER_PIN, LOW);
  }
}
