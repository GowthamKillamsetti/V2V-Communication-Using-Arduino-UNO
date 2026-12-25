/*
  Project: V2V Communication Using Arduino
  Module: Follower Vehicle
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

// Follower HC-SR04
const int TRIG = A0;
const int ECHO = A1;

// Follower speed settings
const int NORMAL_SPEED = 130;
const int SLOW_SPEED = 90;
const int VERY_SLOW_SPEED = 65;

// Gap thresholds
const float STOP_DISTANCE = 15.0;
const float VERY_SLOW_DISTANCE = 25.0;
const float SLOW_DISTANCE = 40.0;

// Communication timeout
const unsigned long LINK_TIMEOUT = 3500;

// Sensor error handling
const int MAX_INVALID_READINGS = 3;

// Bluetooth message storage
String receivedMessage = "";

unsigned long lastMessageTime = 0;

bool receivedLeaderMessage = false;
bool leaderFault = false;

int invalidReadings = 0;
int currentSpeed = 0;


// Leader status
enum LeaderStatus {
  UNKNOWN,
  PATH_CLEAR,
  OBSTACLE_DETECTED
};

LeaderStatus leaderStatus = UNKNOWN;


// Move forward at selected speed
void moveForwardAtSpeed(int speedValue) {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  currentSpeed = speedValue;
}


// Stop motors
void stopMotors() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  currentSpeed = 0;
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


// Process received Bluetooth message
void processMessage(String message) {

  message.trim();
  message.toUpperCase();

  if (message == "CLEAR") {

    leaderStatus = PATH_CLEAR;
    leaderFault = false;

  }
  else if (message == "OBSTACLE") {

    leaderStatus = OBSTACLE_DETECTED;
    leaderFault = false;

  }
  else if (message == "FAULT") {

    leaderFault = true;

  }
  else {
    return;
  }

  lastMessageTime = millis();
  receivedLeaderMessage = true;

  Serial.print("Leader reports: ");
  Serial.println(message);
}


// Read Bluetooth messages
void readBluetooth() {

  while (BT.available()) {

    char incomingChar = BT.read();

    if (incomingChar == '\n') {

      if (receivedMessage.length() > 0) {
        processMessage(receivedMessage);
        receivedMessage = "";
      }

    }
    else if (incomingChar != '\r') {

      if (receivedMessage.length() < 30) {
        receivedMessage += incomingChar;
      }
      else {
        receivedMessage = "";
      }

    }
  }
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

  Serial.println("Follower: V2V mode ready.");
}


// Main loop
void loop() {

  // Read leader messages
  readBluetooth();

  // Check whether communication has started
  if (!receivedLeaderMessage) {
    stopMotors();
    return;
  }

  // Check communication timeout
  if (millis() - lastMessageTime > LINK_TIMEOUT) {
    stopMotors();
    Serial.println("Stopped: No link is established.");
    return;
  }

  // Stop if leader reports a sensor fault
  if (leaderFault) {
    stopMotors();
    Serial.println("Stopped: Leader sensor fault.");
    return;
  }

  // Stop if leader detects an obstacle
  if (leaderStatus == OBSTACLE_DETECTED) {
    stopMotors();
    return;
  }

  // Do not move if leader status is unknown
  if (leaderStatus != PATH_CLEAR) {
    stopMotors();
    return;
  }

  // Measure gap between the two vehicles
  float distance = getDistance();

  // Handle invalid sensor readings
  if (distance < 0) {

    invalidReadings++;

    if (invalidReadings >= MAX_INVALID_READINGS) {
      stopMotors();
      Serial.println("Stopped: Follower sensor error.");
    }

    delay(50);
    return;
  }

  invalidReadings = 0;

  // Distance-based speed control

  if (distance <= STOP_DISTANCE) {

    stopMotors();
    Serial.println("STOP: Vehicle too close.");

  }
  else if (distance <= VERY_SLOW_DISTANCE) {

    moveForwardAtSpeed(VERY_SLOW_SPEED);
    Serial.println("VERY SLOW");

  }
  else if (distance <= SLOW_DISTANCE) {

    moveForwardAtSpeed(SLOW_SPEED);
    Serial.println("SLOW");

  }
  else {

    moveForwardAtSpeed(NORMAL_SPEED);
    Serial.println("NORMAL");

  }

  delay(50);
}
