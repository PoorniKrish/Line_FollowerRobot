// Single-sensor autonomous line follower for ESP32 + L298N
// Behavior: move forward while sensor sees BLACK, stop when WHITE.

#include <Arduino.h>

// Motor driver pins (L298N)
#define IN1 27
#define IN2 26
#define IN3 12
#define IN4 13

// Line sensor (KY-033)
const int linePin = 14; // KY-033 OUT -> GPIO14

// Timing
const unsigned long SENSOR_INTERVAL = 80; // ms between sensor reads

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  // ensure stopped - INITIALLY ALL LOW
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  pinMode(linePin, INPUT);
  Serial.println("Straight line follower started");
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

unsigned long lastMillis = 0;
int lastSensor = -1;

void loop() {
  unsigned long now = millis();
  if (now - lastMillis < SENSOR_INTERVAL) return;
  lastMillis = now;

  int sensor = digitalRead(linePin); // NOTE: test to confirm mapping
  // **ASSUMPTION**: KY-033 gives HIGH when it sees BLACK and LOW for WHITE.
  // If your module is reversed, invert the logic (sensor == LOW => black).

  if (sensor == HIGH) { 
    Serial.println("BLACK - Robot moves");       // BLACK detected
    moveForward();
  } else {   
    Serial.println("WHITE - Robot stops");                  // WHITE detected
    stopMotor();
  }

  if (sensor != lastSensor) {
    Serial.print("Sensor value : ");
    Serial.println(sensor);
    lastSensor = sensor;
  }
}
