// L298N Motor Driver Pins
int ENA = 5;
int IN1 = 2;
int IN2 = 3;
int IN3 = 4;
int IN4 = 7;
int ENB = 6;

// Encoders
int ENCODER1 = 8;
int ENCODER2 = 9;

// Encoder Variables
int encoderState1;
int lastEncoder1 = HIGH;
int pulseCount1 = 0;

int encoderState2;
int lastEncoder2 = HIGH;
int pulseCount2 = 0;

// Debounce timing (to ignore electrical noise/bounce)
unsigned long lastPulseTime1 = 0;
unsigned long lastPulseTime2 = 0;
const unsigned long debounceDelay = 3; // 3 milliseconds

// Movement Settings
int forwardCount = 100;
int turnCount = 11;
int baseSpeed = 150;
float kp = 2.0; // Speed balancing factor

// Serial print timing
unsigned long lastPrintTime = 0;

// Movement State
int state = 0;
// 0 = Forward
// 1 = Turn Right

// Read Encoders with simple noise filter
void readEncoders() {
  unsigned long currentTime = millis();

  encoderState1 = digitalRead(ENCODER1);
  if (encoderState1 == LOW && lastEncoder1 == HIGH) {
    if (currentTime - lastPulseTime1 >= debounceDelay) {
      pulseCount1++;
      lastPulseTime1 = currentTime;
    }
  }
  lastEncoder1 = encoderState1;

  encoderState2 = digitalRead(ENCODER2);
  if (encoderState2 == LOW && lastEncoder2 == HIGH) {
    if (currentTime - lastPulseTime2 >= debounceDelay) {
      pulseCount2++;
      lastPulseTime2 = currentTime;
    }
  }
  lastEncoder2 = encoderState2;
}

// Reset Encoders
void resetEncoders() {
  pulseCount1 = 0;
  pulseCount2 = 0;
  lastEncoder1 = digitalRead(ENCODER1);
  lastEncoder2 = digitalRead(ENCODER2);
}

// Move Forward with automatic speed balancing
void motorForwardBalanced(int targetCount) {
  int error = pulseCount1 - pulseCount2;

  int speed1 = baseSpeed - (int)(kp * error);
  int speed2 = baseSpeed + (int)(kp * error);

  speed1 = constrain(speed1, 90, 255);
  speed2 = constrain(speed2, 90, 255);

  // Motor 1 control
  if (pulseCount1 < targetCount) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, speed1);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 0);
  }

  // Motor 2 control
  if (pulseCount2 < targetCount) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(ENB, speed2);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    analogWrite(ENB, 0);
  }
}

// Turn Right 90 Degrees (independent stop per wheel)
void turnRightBalanced(int targetCount) {
  // Motor 1 forward
  if (pulseCount1 < targetCount) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, baseSpeed);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 0);
  }

  // Motor 2 backward
  if (pulseCount2 < targetCount) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    analogWrite(ENB, baseSpeed);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    analogWrite(ENB, 0);
  }
}

// Stop Motors
void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Setup
void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENCODER1, INPUT_PULLUP);
  pinMode(ENCODER2, INPUT_PULLUP);

  Serial.begin(115200);

  lastEncoder1 = digitalRead(ENCODER1);
  lastEncoder2 = digitalRead(ENCODER2);

  stopMotors();
}

// Loop
void loop() {
  // 1. Always read encoders as fast as possible
  readEncoders();

  // 2. Print every 100ms instead of every single loop cycle
  if (millis() - lastPrintTime >= 100) {
    Serial.print("Encoder 1: ");
    Serial.print(pulseCount1);
    Serial.print(" | Encoder 2: ");
    Serial.println(pulseCount2);
    lastPrintTime = millis();
  }

  // STATE 0: Move Forward
  if (state == 0) {
    if (pulseCount1 < forwardCount || pulseCount2 < forwardCount) {
      motorForwardBalanced(forwardCount);
    } else {
      stopMotors();
      delay(300); // Short pause so robot settles before turning
      resetEncoders();
      state = 1;
    }
  }

  // STATE 1: Turn Right 90 Degrees
  else if (state == 1) {
    if (pulseCount1 < turnCount || pulseCount2 < turnCount) {
      turnRightBalanced(turnCount);
    } else {
      stopMotors();
      delay(300);
      resetEncoders();
      state = 0;
    }
  }
}
