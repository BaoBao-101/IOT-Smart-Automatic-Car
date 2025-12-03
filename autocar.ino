#include "SoftwareSerial.h"
SoftwareSerial HC05 (7, 8); //TX, RX

int stop_distance = 12;
int trigPin = 13;
int echoPin = 12;


int IN1 = 3;
int IN2 = 4;
int ENA = 9;
int IN3 = 5;
int IN4 = 6;
int ENB = 10;


int L_S = A2;
int S_S = A0;
int R_S = A1;
int lightSen = A3;
int led = A4;

int buz = 2;
int lightThreshold = 800;

long duration;
int distance;
char currentCommand = 'S';
char command;

void setup() {
  pinMode(L_S, INPUT);
  pinMode(R_S, INPUT);
  pinMode(S_S, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buz, OUTPUT);
  pinMode(lightSen, INPUT);
  pinMode(led, OUTPUT);

  HC05.begin(9600);
  analogWrite(ENA, 130);
  analogWrite(ENB, 130);
  delay(2000);
}


enum Mode {AUTO, MANUAL};


void loop() {
  int lightVal = analogRead(lightSen);
  if (lightVal < lightThreshold) {
    digitalWrite(led, HIGH);
  } else {
    digitalWrite(led, LOW);
  }


  if (HC05.available() > 0) {
    command = HC05.read();
    if (command == 'A') {
      mode = AUTO;
    } else if (command == 'M') {
      mode = MANUAL;
    } else if (command == 'D') {
      distance = calDistance();
      HC05.println(distance);
    }
  }

  if (mode == MANUAL) {
    manualMode(command);
  }

  if (mode == AUTO) {
    autoLineFollow();
  }

  delay(30);
}


int calDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  return distance;
}

void manualMode(char command) {
  if (command == 'F') {
    distance = calDistance();
    if (distance < stop_distance) {
      stopMotor();
      digitalWrite(buz, HIGH);
      delay(500);
      digitalWrite(buz, LOW);
      delay(500);
    } else {
      forward();
    }
  } else {
    digitalWrite(buz, LOW);
    if (command == 'B') backward();
    else if (command == 'L') turnLeft();
    else if (command == 'R') turnRight();
    else if (command == 'S') stopMotor();
  }
}

void autoLineFollow() {
  int left = digitalRead(L_S);
  int mid = digitalRead(S_S);
  int right = digitalRead(R_S);


  if (left == 0 && mid == 1 && right == 0) {
    forward();
  }
  else if (left == 1 && right == 0) {
    turnLeft();
  }
  else if (left == 0 && right == 1) {
    turnRight();
  }
  else if (left == 0 && mid == 0 && right == 0) {
    stopMotor();
  }
}


void forward() {
  digitalWrite (IN1, LOW);
  digitalWrite (IN2, HIGH);
  digitalWrite (IN3, HIGH);
  digitalWrite (IN4, LOW);
}


void backward() {
  digitalWrite (IN1, HIGH);
  digitalWrite (IN2, LOW);
  digitalWrite (IN3, LOW);
  digitalWrite (IN4, HIGH);
}


void turnRight() {
  digitalWrite (IN1, LOW);
  digitalWrite (IN2, LOW);
  digitalWrite (IN3, HIGH);
  digitalWrite (IN4, LOW);
}


void turnLeft() {
  digitalWrite (IN1, LOW);
  digitalWrite (IN2, HIGH);
  digitalWrite (IN3, LOW);
  digitalWrite (IN4, LOW);
}


void stopMotor() {
  digitalWrite (IN1, LOW);
  digitalWrite (IN2, LOW);
  digitalWrite (IN3, LOW);
  digitalWrite (IN4, LOW);
}
