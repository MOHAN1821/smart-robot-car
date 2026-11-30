
/*
  3-in-1 Robot Car
  Obstacle Avoidance
  Bluetooth Control
  Voice Control

  Motor Driver: L298N
  Controller: Arduino Uno
*/

#include <Servo.h>
#include <SoftwareSerial.h>

// Ultrasonic Sensor
#define Echo A0
#define Trig A1

// Servo Motor
#define SERVO_PIN 9

// Bluetooth HC-05
#define BT_RX 10
#define BT_TX 11

// L298N Motor Driver
#define ENA 5
#define IN1 2
#define IN2 3

#define ENB 6
#define IN3 4
#define IN4 7

// Settings
#define Speed 170
#define spoint 103

// Select operating mode
// 1 = Bluetooth
// 2 = Obstacle Avoidance
// 3 = Voice Control

#define CONTROL_MODE 3

char value;
int distance;
int L, R;

Servo servo;
SoftwareSerial BT(BT_RX, BT_TX);

// Setup
void setup() {

  Serial.begin(9600);
  BT.begin(9600);

  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  servo.attach(SERVO_PIN);
  servo.write(spoint);

  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);

  Stop();
}

// Main Loop
void loop() {

#if CONTROL_MODE == 1

  Bluetoothcontrol();

#elif CONTROL_MODE == 2

  Obstacle();

#elif CONTROL_MODE == 3

  voicecontrol();

#endif

}

// Bluetooth Control
void Bluetoothcontrol() {

  if (BT.available() > 0) {
    value = BT.read();
    Serial.println(value);
  }

  if (value == 'F') {
    forward();
  }
  else if (value == 'B') {
    backward();
  }
  else if (value == 'L') {
    left();
  }
  else if (value == 'R') {
    right();
  }
  else if (value == 'S') {
    Stop();
  }
}

// Obstacle Avoidance
void Obstacle() {

  distance = ultrasonic();

  if (distance <= 12) {

    Stop();
    backward();
    delay(100);

    Stop();

    L = leftsee();
    servo.write(spoint);
    delay(300);

    R = rightsee();
    servo.write(spoint);
    delay(300);

    if (L < R) {

      right();
      delay(500);
      Stop();
      delay(200);

    }
    else if (L > R) {

      left();
      delay(500);
      Stop();
      delay(200);

    }
    else {

      backward();
      delay(300);
      Stop();

    }

  }
  else {

    forward();

  }
}

// Voice Control
void voicecontrol() {

  if (BT.available() > 0) {

    value = BT.read();
    Serial.println(value);

    if (value == '^') {

      forward();

    }
    else if (value == '-') {

      backward();

    }
    else if (value == '<') {

      L = leftsee();
      servo.write(spoint);

      if (L >= 10) {

        left();
        delay(500);
        Stop();

      }
      else {

        Stop();

      }

    }
    else if (value == '>') {

      R = rightsee();
      servo.write(spoint);

      if (R >= 10) {

        right();
        delay(500);
        Stop();

      }
      else {

        Stop();

      }

    }
    else if (value == '*') {

      Stop();

    }
  }
}

// Ultrasonic Distance
int ultrasonic() {

  digitalWrite(Trig, LOW);
  delayMicroseconds(4);

  digitalWrite(Trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(Trig, LOW);

  long t = pulseIn(Echo, HIGH, 30000);

  if (t == 0) {
    return 400;
  }

  long cm = t / 29 / 2;

  return cm;
}

// Forward
void forward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

}

// Backward
void backward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

}

// Right
void right() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

}

// Left
void left() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

}

// Stop
void Stop() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

}

// Look Right
int rightsee() {

  servo.write(20);
  delay(500);

  return ultrasonic();

}

// Look Left
int leftsee() {

  servo.write(180);
  delay(500);

  return ultrasonic();

}
