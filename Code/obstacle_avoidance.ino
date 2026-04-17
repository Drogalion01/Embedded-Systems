/*
 * ARDUINO OBSTACLE AVOIDING CAR
 * =============================
 * Components:
 * - Arduino UNO
 * - L293D Motor Shield
 * - 2 DC Motors (connected to M1 and M4)
 * - 1 Servo Motor (for ultrasonic sensor scanning)
 * - HC-SR04 Ultrasonic Sensor (mounted on servo)
 * 
 * Wiring:
 * L293D Motor Shield:
 *   - Left Motor: M1 terminal
 *   - Right Motor: M4 terminal
 * HC-SR04:
 *   - TRIG = Pin A0
 *   - ECHO = Pin A1
 * Servo:
 *   - Signal = Servo1 on shield (Pin 10)
 * 
 * Library required: AFMotor
 * Install: Sketch > Include Library > Add .ZIP > AFMotor.zip
 * Download: https://learn.adafruit.com/adafruit-motor-shield/library-install
 */

#include <AFMotor.h>
#include <Servo.h>

// Motors on M1 and M4 terminals
AF_DCMotor motor1(1);  // M1 - Left motor
AF_DCMotor motor4(4);  // M4 - Right motor

// Ultrasonic Sensor Pins (use analog pins - digital pins used by shield)
#define TRIG_PIN A0
#define ECHO_PIN A1

// Servo on shield's Servo1 port (Pin 10)
Servo myservo;
#define SERVO_PIN 10

// Constants
#define MAX_DISTANCE 200
#define MAX_SPEED 200
#define OBSTACLE_DISTANCE 25
#define STOP_DISTANCE 15

boolean goesForward = false;
int distance = 100;
int speedSet = 0;

void setup() {
  Serial.begin(9600);
  
  // Ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  // Servo setup
  myservo.attach(SERVO_PIN);
  myservo.write(90);  // Center position
  delay(2000);
  
  // Initial distance readings
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
  
  Serial.println("Obstacle Avoidance Robot Started!");
}

void loop() {
  int distanceR = 0;
  int distanceL = 0;
  delay(40);
  
  if (distance <= STOP_DISTANCE) {
    // Too close - stop and reverse
    moveStop();
    delay(100);
    moveBackward();
    delay(400);
    moveStop();
    delay(200);
    
    // Scan for best direction
    distanceR = lookRight();
    delay(200);
    distanceL = lookLeft();
    delay(200);
    
    if (distanceR >= distanceL) {
      turnRight();
    } else {
      turnLeft();
    }
    moveStop();
  } 
  else if (distance <= OBSTACLE_DISTANCE) {
    // Obstacle detected - slow down and scan
    moveStop();
    delay(100);
    
    distanceR = lookRight();
    delay(200);
    distanceL = lookLeft();
    delay(200);
    
    if (distanceR >= distanceL && distanceR > OBSTACLE_DISTANCE) {
      turnRight();
    } else if (distanceL > OBSTACLE_DISTANCE) {
      turnLeft();
    } else {
      // No clear path - reverse and turn
      moveBackward();
      delay(400);
      turnRight();
    }
    moveStop();
  } 
  else {
    // Path clear - move forward
    moveForward();
  }
  
  distance = readPing();
}

int lookRight() {
  myservo.write(20);  // Look right
  delay(500);
  int dist = readPing();
  delay(100);
  myservo.write(90);  // Return to center
  Serial.print("Right: ");
  Serial.println(dist);
  return dist;
}

int lookLeft() {
  myservo.write(160);  // Look left
  delay(500);
  int dist = readPing();
  delay(100);
  myservo.write(90);  // Return to center
  Serial.print("Left: ");
  Serial.println(dist);
  return dist;
}

int readPing() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  
  int cm = duration * 0.034 / 2;
  
  if (cm == 0 || cm > MAX_DISTANCE) {
    cm = MAX_DISTANCE;
  }
  
  Serial.print("Distance: ");
  Serial.print(cm);
  Serial.println(" cm");
  
  return cm;
}

void moveStop() {
  motor1.run(RELEASE);
  motor4.run(RELEASE);
  goesForward = false;
}

void moveForward() {
  if (!goesForward) {
    goesForward = true;
    motor1.run(FORWARD);
    motor4.run(FORWARD);
    
    // Gradually increase speed
    for (speedSet = 0; speedSet < MAX_SPEED; speedSet += 5) {
      motor1.setSpeed(speedSet);
      motor4.setSpeed(speedSet);
      delay(5);
    }
  }
}

void moveBackward() {
  goesForward = false;
  motor1.run(BACKWARD);
  motor4.run(BACKWARD);
  
  // Gradually increase speed
  for (speedSet = 0; speedSet < MAX_SPEED; speedSet += 5) {
    motor1.setSpeed(speedSet);
    motor4.setSpeed(speedSet);
    delay(5);
  }
}

void turnRight() {
  // Left motor forward, right motor backward
  motor1.run(FORWARD);
  motor4.run(BACKWARD);
  motor1.setSpeed(180);
  motor4.setSpeed(180);
  delay(500);
  moveStop();
}

void turnLeft() {
  // Left motor backward, right motor forward
  motor1.run(BACKWARD);
  motor4.run(FORWARD);
  motor1.setSpeed(180);
  motor4.setSpeed(180);
  delay(500);
  moveStop();
}
