#define BLYNK_TEMPLATE_ID "TMPL6zrzPv-j4"
#define BLYNK_TEMPLATE_NAME "car"
#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Motor PINs
#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

bool forward = 0;
bool backward = 0;
bool left = 0;
bool right = 0;

char auth[] = "OCKPeaZFypkHXWOig3dMHNH4hTUwoV99";  // Enter your Blynk application auth token
char ssid[] = "Igris";         // Enter your WIFI name
char pass[] = "173842474959";  // Enter your WIFI password

void setup() {
  Serial.begin(9600);

  // Set motor control pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Blynk.begin(auth, ssid, pass);
}

BLYNK_WRITE(V1) {  // Forward Button
  forward = param.asInt();  // Get the value from the button (V1)
}

BLYNK_WRITE(V2) {  // Backward Button
  backward = param.asInt();  // Get the value from the button (V2)
}

BLYNK_WRITE(V3) {  // Left Button
  left = param.asInt();  // Get the value from the button (V3)
}

BLYNK_WRITE(V4) {  // Right Button
  right = param.asInt();  // Get the value from the button (V4)
}

void smartcar() {
  if (forward == 1) {
    carforward();
    Serial.println("Moving forward");
  } else if (backward == 1) {
    carbackward();
    Serial.println("Moving backward");
  } else if (left == 1) {
    carturnleft();
    Serial.println("Turning left");
  } else if (right == 1) {
    carturnright();
    Serial.println("Turning right");
  } else if (forward == 0 && backward == 0 && left == 0 && right == 0) {
    carStop();
    Serial.println("Stopping car");
  }
}

void loop() {
  Blynk.run();
  smartcar();
}

void carforward() {
  // Motor direction to move the car forward
  digitalWrite(IN1, HIGH);  // Left side motor forward
  digitalWrite(IN2, LOW);   
  digitalWrite(IN3, HIGH);  // Right side motor forward
  digitalWrite(IN4, LOW);
}

void carbackward() {
  // Motor direction to move the car backward
  digitalWrite(IN1, LOW);   // Left side motor backward
  digitalWrite(IN2, HIGH);  
  digitalWrite(IN3, LOW);   // Right side motor backward
  digitalWrite(IN4, HIGH);
}

void carturnleft() {
  // Left turn: Left motor backward, right motor forward
  digitalWrite(IN1, LOW);   // Left side motor backward
  digitalWrite(IN2, HIGH);  
  digitalWrite(IN3, HIGH);  // Right side motor forward
  digitalWrite(IN4, LOW);
}

void carturnright() {
  // Right turn: Left motor forward, right motor backward
  digitalWrite(IN1, HIGH);  // Left side motor forward
  digitalWrite(IN2, LOW);   
  digitalWrite(IN3, LOW);   // Right side motor backward
  digitalWrite(IN4, HIGH);
}

void carStop() {
  // Stop both motors
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
