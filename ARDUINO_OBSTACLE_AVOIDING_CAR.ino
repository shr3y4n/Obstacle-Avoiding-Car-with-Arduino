// Obstacle Avoiding Car - direct control for L293D shield (works on Arduino Uno R4)
// Libraries required: NewPing, Servo

#include <NewPing.h>
#include <Servo.h>

// Ultrasonic
#define TRIG_PIN A0
#define ECHO_PIN A1
#define MAX_DISTANCE 200
#define AVOID_DISTANCE 25
NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);

// Servo
Servo myservo;
const int SERVO_PIN = 10;
const int SERVO_CENTER = 115;

// Motor pins mapping (change if you wired differently)
const int LEFT_IN1 = 4;
const int LEFT_IN2 = 5;
const int LEFT_EN  = 6;  // PWM pin for left channel (ENA)

const int RIGHT_IN1 = 7;
const int RIGHT_IN2 = 8;
const int RIGHT_EN  = 9; // PWM pin for right channel (ENB)

const int MAX_SPEED = 190; // 0-255 PWM

int distanceCm = 100;
const bool MOTOR_TEST = true; // set false after testing

void setup() {
  Serial.begin(115200);
  pinMode(LEFT_IN1, OUTPUT); pinMode(LEFT_IN2, OUTPUT); pinMode(LEFT_EN, OUTPUT);
  pinMode(RIGHT_IN1, OUTPUT); pinMode(RIGHT_IN2, OUTPUT); pinMode(RIGHT_EN, OUTPUT);

  // ensure EN pins start HIGH (or zero until PWM)
  analogWrite(LEFT_EN, 0);
  analogWrite(RIGHT_EN, 0);

  myservo.attach(SERVO_PIN);
  myservo.write(SERVO_CENTER);
  delay(500);

  // warm-up sonar
  for (int i = 0; i < 3; ++i) { distanceCm = readPing(); Serial.print("Warm ping: "); Serial.println(distanceCm); delay(60); }

  if (MOTOR_TEST) { runMotorTest(); Serial.println("Motor test done. Set MOTOR_TEST=false after testing."); }
}

void loop() {
  distanceCm = readPing();
  Serial.print("Distance: "); Serial.println(distanceCm);
  delay(40);

  if (distanceCm <= AVOID_DISTANCE) {
    Serial.println("Obstacle -> avoid");
    stopMotors(); delay(100);
    moveBackward(150); delay(300);
    stopMotors(); delay(200);

    int distanceR = lookRight(); delay(200);
    int distanceL = lookLeft();  delay(200);
    Serial.print("R: "); Serial.print(distanceR); Serial.print(" L: "); Serial.println(distanceL);

    if (distanceR >= distanceL) { turnRight(); stopMotors(); }
    else { turnLeft(); stopMotors(); }
  } else {
    moveForward(MAX_SPEED);
  }
}

// Motor low-level helpers
void left(int speed) {
  if (speed > 0) { digitalWrite(LEFT_IN1, HIGH); digitalWrite(LEFT_IN2, LOW); analogWrite(LEFT_EN, constrain(speed,0,255)); }
  else if (speed < 0) { digitalWrite(LEFT_IN1, LOW); digitalWrite(LEFT_IN2, HIGH); analogWrite(LEFT_EN, constrain(-speed,0,255)); }
  else { digitalWrite(LEFT_IN1, LOW); digitalWrite(LEFT_IN2, LOW); analogWrite(LEFT_EN, 0); }
}

void right(int speed) {
  if (speed > 0) { digitalWrite(RIGHT_IN1, HIGH); digitalWrite(RIGHT_IN2, LOW); analogWrite(RIGHT_EN, constrain(speed,0,255)); }
  else if (speed < 0) { digitalWrite(RIGHT_IN1, LOW); digitalWrite(RIGHT_IN2, HIGH); analogWrite(RIGHT_EN, constrain(-speed,0,255)); }
  else { digitalWrite(RIGHT_IN1, LOW); digitalWrite(RIGHT_IN2, LOW); analogWrite(RIGHT_EN, 0); }
}

void moveForward(int s) { left(s); right(s); }
void moveBackward(int s){ left(-s); right(-s); }
void stopMotors(){ left(0); right(0); }

void turnRight() { left(MAX_SPEED); right(-MAX_SPEED); delay(450); moveForward(MAX_SPEED); }
void turnLeft()  { left(-MAX_SPEED); right(MAX_SPEED);  delay(450); moveForward(MAX_SPEED); }

int lookRight() {
  myservo.write(50); delay(400);
  int d = readPing(); delay(80);
  myservo.write(SERVO_CENTER); delay(200);
  return d;
}

int lookLeft() {
  myservo.write(170); delay(400);
  int d = readPing(); delay(80);
  myservo.write(SERVO_CENTER); delay(200);
  return d;
}

int readPing() {
  delay(10);
  unsigned int cm = sonar.ping_cm();
  if (cm == 0) cm = 250;
  return (int)cm;
}

// Motor test routine
void runMotorTest() {
  Serial.println("Running motor test...");
  // left forward/back
  left(200); delay(800); left(-200); delay(800); left(0); delay(300);
  // right forward/back
  right(200); delay(800); right(-200); delay(800); right(0); delay(300);
  // spin test
  left(200); right(-200); delay(1200); stopMotors(); delay(300);
}
