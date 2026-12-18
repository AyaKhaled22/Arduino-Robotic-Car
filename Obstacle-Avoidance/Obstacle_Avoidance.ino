#include <Servo.h>

// Ultrasonic Sensor Pins
int trigPin = 10;
int echoPin = 11;

// Servo Motor
Servo myServo;

// L298N Motor Driver Pins
int ENA = 5;
int IN1 = 2;
int IN2 = 3;
int IN3 = 4;
int IN4 = 7;
int ENB = 6;

// Variables
int distance;
int rightDistance;
int leftDistance;

int threshold = 30;

// Measure Distance Function
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);

  if (duration == 0) {
    return -1;
  }

  int distance = duration * 0.0343 / 2;

  return distance;
}

// Stop Car Function
void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Move Forward Function
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 100);
  analogWrite(ENB, 100);
}

// Turn Right Function
void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 100);
  analogWrite(ENB, 100);

  delay(800);
  stopCar();
}

// Turn Left Function
void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 100);
  analogWrite(ENB, 100);

  delay(800);
  stopCar();
}

// Turn Around 180 Degrees
void turnAround() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 100);
  analogWrite(ENB, 100);

  delay(1550);
  stopCar();
}

// Setup
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  myServo.attach(9);
  myServo.write(90);

  stopCar();
}

// Loop
void loop() {

  myServo.write(90);
  delay(300);

  distance = getDistance();

  if (distance == -1 || distance > threshold) {
    moveForward();
  }

  else {
    stopCar();
    delay(300);

    // Look Right
    myServo.write(30);
    delay(500);
    rightDistance = getDistance();

    // Look Left
    myServo.write(150);
    delay(500);
    leftDistance = getDistance();

    // Center Servo
    myServo.write(90);
    delay(300);

    // Choose Direction
    if (rightDistance > threshold &&
        rightDistance > leftDistance) {
      turnRight();
    }

    else if (leftDistance > threshold && leftDistance   > rightDistance ) {
      turnLeft();
    }

    else {
      turnAround();
    }
  }
}
