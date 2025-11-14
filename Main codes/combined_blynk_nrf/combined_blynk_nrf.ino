// -------------------- Blynk --------------------
#define BLYNK_TEMPLATE_ID "TMPL6zrzPv-j4"
#define BLYNK_TEMPLATE_NAME "car"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <SPI.h>
#include "RF24.h"

char auth[] = "OCKPeaZFypkHXWOig3dMHNH4hTUwoV99";
char ssid[] = "iPhone";
char pass[] = "11111111000";

// -------------------- Control variables --------------------
bool blynkControlEnabled = false;
bool lastBlynkState = false;
bool forwardFlag = false, backwardFlag = false, leftFlag = false, rightFlag = false;

// -------------------- Motor Pins --------------------
#define ENA 32
#define ENB 33
#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

// -------------------- NRF24L01 --------------------
#define CE_PIN 4
#define CSN_PIN 5
RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001";
char receivedLetter;
unsigned long lastReceiveTime = 0;
const unsigned long TIMEOUT_MS = 200;

// -------------------- HC-SR04 Pins --------------------
#define TRIG_PIN_REAR 13
#define ECHO_PIN_REAR 12
#define TRIG_PIN_REAR_SIDE 16
#define ECHO_PIN_REAR_SIDE 34

// -------------------- Buzzer --------------------
#define BUZZER_PIN 15

// -------------------- Motor Speeds --------------------
const int MAX_SPEED = 255;
const int forwardSpeed = MAX_SPEED * 0.5;  // 127
const int turnSpeed = MAX_SPEED * 0.35;    // 89

// -------------------- Setup --------------------
void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  ledcSetup(0, 1000, 8);
  ledcAttachPin(ENA, 0);
  ledcSetup(1, 1000, 8);
  ledcAttachPin(ENB, 1);

  // HC-SR04
  pinMode(TRIG_PIN_REAR, OUTPUT);
  pinMode(ECHO_PIN_REAR, INPUT);
  pinMode(TRIG_PIN_REAR_SIDE, OUTPUT);
  pinMode(ECHO_PIN_REAR_SIDE, INPUT);

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  stopMotor();

  // NRF24L01
  if (!radio.begin()) {
    Serial.println("NRF24L01 not responding!");
    while (1)
      ;
  }
  radio.setPALevel(RF24_PA_LOW);
  radio.openReadingPipe(0, address);
  radio.startListening();

  // Blynk
  Blynk.begin(auth, ssid, pass);

  Serial.println("Receiver ready!");
  Serial.print("Forward speed: ");
  Serial.println(forwardSpeed);
  Serial.print("Turn speed: ");
  Serial.println(turnSpeed);
}

// -------------------- Blynk Handlers --------------------
BLYNK_WRITE(V0) {  // Mode switch
  blynkControlEnabled = param.asInt();
  if (blynkControlEnabled != lastBlynkState) {
    Serial.print("Blynk control ");
    Serial.println(blynkControlEnabled ? "ON" : "OFF");
    lastBlynkState = blynkControlEnabled;
  }
}

BLYNK_WRITE(V1) {
  forwardFlag = param.asInt();
}
BLYNK_WRITE(V2) {
  backwardFlag = param.asInt();
}
BLYNK_WRITE(V3) {
  leftFlag = param.asInt();
}
BLYNK_WRITE(V4) {
  rightFlag = param.asInt();
}

// -------------------- Motor Functions --------------------
void carForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(0, forwardSpeed);
  ledcWrite(1, forwardSpeed);
}
void carBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(0, forwardSpeed);
  ledcWrite(1, forwardSpeed);
}
void carTurnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(0, turnSpeed);
  ledcWrite(1, turnSpeed);
}
void carTurnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(0, turnSpeed);
  ledcWrite(1, turnSpeed);
}
void carStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}
void stopMotor() {
  carStop();
}

// -------------------- HC-SR04 Functions --------------------
long readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  long distance = duration * 0.034 / 2;
  return distance;
}

// -------------------- Update Buzzer --------------------
void updateBuzzer(bool backwardActive) {
  if (!backwardActive) {
    digitalWrite(BUZZER_PIN, LOW);  // OFF if not moving backward
    return;
  }

  long rearDist = readDistanceCM(TRIG_PIN_REAR, ECHO_PIN_REAR);
  long sideDist = readDistanceCM(TRIG_PIN_REAR_SIDE, ECHO_PIN_REAR_SIDE);

  if ((rearDist > 0 && rearDist < 50) || (sideDist > 0 && sideDist < 50)) {
    digitalWrite(BUZZER_PIN, HIGH);  // Object near while going backward
  } else {
    digitalWrite(BUZZER_PIN, LOW);  // Safe distance
  }
}

// -------------------- Safe Backward --------------------
void safeBackward() {
  long rearDist = readDistanceCM(TRIG_PIN_REAR, ECHO_PIN_REAR);
  long sideDist = readDistanceCM(TRIG_PIN_REAR_SIDE, ECHO_PIN_REAR_SIDE);

  int currentSpeed = forwardSpeed;

  bool tooClose = (rearDist > 0 && rearDist < 20) || (sideDist > 0 && sideDist < 20);
  bool near = (rearDist >= 20 && rearDist < 50) || (sideDist >= 20 && sideDist < 50);

  if (tooClose) {
    stopMotor();  // Stop immediately if too close
    return;
  }

  if (near) currentSpeed = forwardSpeed / 4;  // Slow down if near

  // Move backward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(0, currentSpeed);
  ledcWrite(1, currentSpeed);
}




// -------------------- Blynk Control --------------------
void smartCarControl() {
  if (!blynkControlEnabled) {
    carStop();
    return;
  }

  if (forwardFlag) carForward();
  else if (backwardFlag) safeBackward();  // <-- safe backward
  else if (leftFlag) carTurnLeft();
  else if (rightFlag) carTurnRight();
  else carStop();
}

// -------------------- NRF24L01 Control --------------------
void nrfCarControl() {
  if (radio.available()) {
    radio.read(&receivedLetter, sizeof(receivedLetter));
    lastReceiveTime = millis();
    switch (receivedLetter) {
      case 'F': carForward(); break;
      case 'B': safeBackward(); break;  // <-- safe backward
      case 'L': carTurnLeft(); break;
      case 'R': carTurnRight(); break;
      case 'I': carStop(); break;
      default: carStop(); break;
    }
  }

  if (millis() - lastReceiveTime > TIMEOUT_MS) {
    carStop();
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// -------------------- Loop --------------------
void loop() {
  Blynk.run();

  bool backwardActive = backwardFlag || (receivedLetter == 'B');
  updateBuzzer(backwardActive);  // Always update buzzer based on current motion

  if (blynkControlEnabled) smartCarControl();
  else nrfCarControl();
}
