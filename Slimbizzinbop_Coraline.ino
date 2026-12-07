#include <Servo.h>

// SERVOS
Servo doorServo;
Servo omSpinServo;
Servo gardenSignServo;
Servo basementSignServo;

// INPUTS
const int doorSwitch = A2;
const int buttonsPushSwitch = 2;
const int gardenPuzzle = 3;
const int basementPuzzle = 5;
const int atticPuzzle = 7;

// OUTPUTS
const int ge1 = 4;
const int ge2 = 6;
const int ge3 = 8;

// GAME STATE
int gameStage = 0;

void setup() {
  doorServo.attach(11);
  omSpinServo.attach(12);

  gardenSignServo.attach(A0);
  basementSignServo.attach(A1);

  // Inputs
  pinMode(doorSwitch, INPUT);
  pinMode(buttonsPushSwitch, INPUT);
  pinMode(gardenPuzzle, INPUT);
  pinMode(basementPuzzle, INPUT);
  pinMode(atticPuzzle, INPUT);

  // Outputs
  pinMode(ge1, OUTPUT);
  pinMode(ge2, OUTPUT);
  pinMode(ge3, OUTPUT);

  // Starting Positions
  doorServo.write(0);
  omSpinServo.write(0);

  gardenSignServo.write(0);
  basementSignServo.write(0);

  // Eyes Off
  digitalWrite(ge1, LOW);
  digitalWrite(ge2, LOW);
  digitalWrite(ge3, LOW);
}

void loop() {
  // STAGE 0 - UNLOCK DOOR
  if (gameStage == 0 && digitalRead(doorSwitch) == HIGH) {
    doorServo.write(90);
    delay(500);
    gameStage = 1;
  }

  // STAGE 1 - PUSH EYES
  if (gameStage == 1 && digitalRead(buttonsPushSwitch) == HIGH) {
    omSpinServo.write(180);
    delay(1000);
    digitalWrite(ge1, HIGH);
    delay(500);
    digitalWrite(ge1, LOW);
    delay(500);
    digitalWrite(ge2, HIGH);
    delay(500);
    digitalWrite(ge2, LOW);
    delay(500);
    digitalWrite(ge3, HIGH);
    delay(500);
    digitalWrite(ge3, LOW);
    gameStage = 2;
  }

  // STAGE 2 - GARDEN PUZZLE
  if (gameStage == 2 && digitalRead(gardenPuzzle) == HIGH) {
    digitalWrite(ge1, HIGH);
    delay(500);
    gardenSignServo.write(90);
    gameStage = 3;
  }

  // STAGE 3 - BASEMENT PUZZLE
  if (gameStage == 3 && digitalRead(basementPuzzle) == HIGH) {
    digitalWrite(ge2, HIGH);
    delay(500);
    basementSignServo.write(90);
    gameStage = 4;
  }

  // STAGE 4 - ATTIC PUZZLE
  if (gameStage == 4 && digitalRead(atticPuzzle) == HIGH) {
    digitalWrite(ge3, HIGH);
    delay(500);
    gameStage = 5;
  }
}
