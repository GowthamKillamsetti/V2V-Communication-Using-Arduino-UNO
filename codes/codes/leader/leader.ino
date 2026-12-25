/*
  Project: V2V Communication Using Arduino
  Module: Leader Vehicle
  Controller: Arduino Uno
*/

#include <SoftwareSerial.h>

// HC-05: Arduino RX, TX
SoftwareSerial BT(2, 3);

// L298N motor driver
const int ENA = 5;
const int ENB = 6;
const int IN1 = 7;
const int IN2 = 8;
const int IN3 = 9;
const int IN4 = 10;

// Leader HC-SR04
const int TRIG = A0;
const int ECHO = A1;

// Motor settings
const int MOTOR_SPEED = 130;
const int OBSTACLE_DISTANCE = 20;

// Bluetooth status interval
const unsigned long STATUS_INTERVAL = 250;
unsigned long lastStatusTime = 0;


// Move forward
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}


// Move backward
void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}


// Turn right
void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}


// Stop motors
void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}


// Measure distance
float getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  unsigned long duration =
      pulseIn(ECHO, HIGH, 30000UL);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}


// Send status to follower
void sendStatus(const char *message) {
  BT.println(message);

  Serial.print("V2V: ");
  Serial.println(message);
}


// Obstacle avoidance
void avoidObstacle() {
  stopMotors();
  sendStatus("OBSTACLE");
  delay(300);

  moveBackward();
  delay(400);

  stopMotors();
  delay(150);

  turnRight();
  delay(400);

  stopMotors();
  delay(150);

  // Next sensor reading determines
  // whether the path is clear.

  lastStatusTime = millis();
}


// Setup
void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  stopMotors();

  Serial.println("Leader: V2V mode ready.");

  delay(500);
}


// Main loop
void loop() {

  float distance = getDistance();

  // Invalid sensor reading
  if (distance < 0) {
    stopMotors();

    if (millis() - lastStatusTime >= STATUS_INTERVAL) {
      sendStatus("FAULT");
      lastStatusTime = millis();
    }

    return;
  }

  // Obstacle detected
  if (distance <= OBSTACLE_DISTANCE) {
    avoidObstacle();
    return;
  }

  // Path is clear
  moveForward();

  if (millis() - lastStatusTime >= STATUS_INTERVAL) {
    sendStatus("CLEAR");
    lastStatusTime = millis();
  }
}
