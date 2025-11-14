#define BLYNK_TEMPLATE_ID "TMPL6zrzPv-j4"
#define BLYNK_TEMPLATE_NAME "car"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Motor PINs
#define ENA 32
#define ENB 33
#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

// Blynk auth & WiFi
char auth[] = "OCKPeaZFypkHXWOig3dMHNH4hTUwoV99";
char ssid[] = "Igris";
char pass[] = "173842474959";

// Motor control variables
bool forwardFlag = false;
bool backwardFlag = false;
bool leftFlag = false;
bool rightFlag = false;
bool blynkControlEnabled = false;
bool lastBlynkState = false; // for Serial printing mode change
int motorSpeed = 200; // Fixed speed (0–255)

// -------------------- Setup --------------------
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // PWM setup
  ledcSetup(0, 1000, 8); 
  ledcAttachPin(ENA, 0);
  ledcSetup(1, 1000, 8); 
  ledcAttachPin(ENB, 1);

  carStopSilent(); // Don't print at setup

  Serial.println("Blynk control OFF");
  Serial.print("Fixed speed: "); Serial.println(motorSpeed);

  Blynk.begin(auth, ssid, pass);
}

// -------------------- Blynk Handlers --------------------
BLYNK_WRITE(V0) { // Mode switch
  blynkControlEnabled = param.asInt();

  if (blynkControlEnabled != lastBlynkState) {
    Serial.print("Blynk control "); 
    Serial.println(blynkControlEnabled ? "ON" : "OFF");
    lastBlynkState = blynkControlEnabled;
  }
}

BLYNK_WRITE(V1) { forwardFlag = param.asInt(); }
BLYNK_WRITE(V2) { backwardFlag = param.asInt(); }
BLYNK_WRITE(V3) { leftFlag = param.asInt(); }
BLYNK_WRITE(V4) { rightFlag = param.asInt(); }

// -------------------- Motor Functions --------------------
void carForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  ledcWrite(0, motorSpeed);
  ledcWrite(1, motorSpeed);
  Serial.println("Moving Forward");
}

void carBackward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  ledcWrite(0, motorSpeed);
  ledcWrite(1, motorSpeed);
  Serial.println("Moving Backward");
}

void carTurnRight() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  ledcWrite(0, motorSpeed);
  ledcWrite(1, motorSpeed);
  Serial.println("Turning Right");
}

void carTurnLeft() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  ledcWrite(0, motorSpeed);
  ledcWrite(1, motorSpeed);
  Serial.println("Turning Left");
}

void carStop() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  ledcWrite(0, 0);
  ledcWrite(1, 0);
  Serial.println("Car Stopped");
}

void carStopSilent() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  ledcWrite(0, 0);
  ledcWrite(1, 0);
}

// -------------------- Control Logic --------------------
void smartCarControl() {
  if (!blynkControlEnabled) {
    carStopSilent();
    return;
  }

  if (forwardFlag) carForward();
  else if (backwardFlag) carBackward();
  else if (leftFlag) carTurnLeft();
  else if (rightFlag) carTurnRight();
  else carStop();
}

// -------------------- Loop --------------------
void loop() {
  Blynk.run();
  smartCarControl();
}
