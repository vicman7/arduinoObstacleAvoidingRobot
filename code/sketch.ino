// ====== Motor pins (L298N) ======
int enA = 9;
int in1 = 8;
int in2 = 7;
int enB = 3;
int in3 = 5;
int in4 = 4;

// ====== Ultrasonic sensor pins (HC-SR04) ======
#define TRIG_PIN 10
#define ECHO_PIN 11

// ====== Control variables ======
int rightMotorOffset = 0;  // fine tune for matching left motor speed
int maxSpeed = 160;        // max forward speed
int currentSpeed = 0;      // for acceleration ramp
bool turnRightNext = true; // alternates turns
const int SAFE_DISTANCE = 30; // cm

// Timing variables (for non-blocking control)
unsigned long previousMillis = 0;
const unsigned long checkInterval = 80; // check every 80 ms

// ====== Setup ======
void setup() {
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);
}

// ====== Read distance ======
int readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 20000); // timeout in 20 ms
  int distance = duration * 0.034 / 2;
  return distance;
}

// ====== Motor control functions ======
void forward(int speedVal) {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, speedVal);
  analogWrite(enB, constrain(speedVal + rightMotorOffset, 0, 255));
}

void backward(int speedVal) {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enA, speedVal);
  analogWrite(enB, constrain(speedVal + rightMotorOffset, 0, 255));
}

void turnRight(int speedVal) {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enA, speedVal);
  analogWrite(enB, constrain(speedVal + rightMotorOffset, 0, 255));
}

void turnLeft(int speedVal) {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, speedVal);
  analogWrite(enB, constrain(speedVal + rightMotorOffset, 0, 255));
}

void stopMotors() {
  analogWrite(enA, 0);
  analogWrite(enB, 0);
}

// Active braking (short reverse pulse)
void activeBrake() {
  backward(160);
  delay(250);  // short controlled reverse to stop momentum
  stopMotors();
}

// ====== Main loop ======
void loop() {
  unsigned long currentMillis = millis();

  // Run logic every few milliseconds
  if (currentMillis - previousMillis >= checkInterval) {
    previousMillis = currentMillis;

    int distance = readDistanceCM();
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Check for obstacles dynamically
    if (distance > SAFE_DISTANCE || distance == 0) {
      // Gradually accelerate to max speed
      if (currentSpeed < maxSpeed) currentSpeed += 5;
      forward(currentSpeed);
    } else {
      // Obstacle detected — stop immediately
      activeBrake();

      // Decide turn direction
      if (turnRightNext) {
        turnRight(150);
      } else {
        turnLeft(150);
      }

      delay(500); // small turn duration
      stopMotors();

      // Alternate next turn
      turnRightNext = !turnRightNext;

      // Reset speed ramp
      currentSpeed = 0;
    }
  }
}
