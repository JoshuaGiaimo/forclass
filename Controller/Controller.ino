#include <Bluepad32.h>

ControllerPtr myControllers[BP32_MAX_GAMEPADS];

// LEFT L298N
const int L_IN1 = 26;
const int L_IN2 = 27;
const int L_IN3 = 12;
const int L_IN4 = 13;

// RIGHT L298N
const int R_IN1 = 32;
const int R_IN2 = 21;
const int R_IN3 = 19;
const int R_IN4 = 18;

// -------- helpers --------
void motorForward(int a, int b) {
  digitalWrite(a, HIGH);
  digitalWrite(b, LOW);
}

void motorReverse(int a, int b) {
  digitalWrite(a, LOW);
  digitalWrite(b, HIGH);
}

void motorStop(int a, int b) {
  digitalWrite(a, LOW);
  digitalWrite(b, LOW);
}

void leftForward() {
  motorForward(L_IN1, L_IN2);
  motorForward(L_IN3, L_IN4);
}

void leftReverse() {
  motorReverse(L_IN1, L_IN2);
  motorReverse(L_IN3, L_IN4);
}

void leftStop() {
  motorStop(L_IN1, L_IN2);
  motorStop(L_IN3, L_IN4);
}

void rightForward() {
  motorForward(R_IN1, R_IN2);
  motorForward(R_IN3, R_IN4);
}

void rightReverse() {
  motorReverse(R_IN1, R_IN2);
  motorReverse(R_IN3, R_IN4);
}

void rightStop() {
  motorStop(R_IN1, R_IN2);
  motorStop(R_IN3, R_IN4);
}

// -------- Bluepad32 --------
void onConnectedController(ControllerPtr ctl) {
  myControllers[0] = ctl;
}

void onDisconnectedController(ControllerPtr ctl) {
  myControllers[0] = nullptr;
  leftStop();
  rightStop();
}

void processGamepad(ControllerPtr ctl) {
  bool lForward = ctl->brake() > 200;    // L2
  bool lReverse = ctl->l1();

  bool rForward = ctl->throttle() > 200; // R2
  bool rReverse = ctl->r1();

  // LEFT SIDE
  if (lForward)       leftForward();
  else if (lReverse)  leftReverse();
  else                leftStop();

  // RIGHT SIDE
  if (rForward)       rightForward();
  else if (rReverse)  rightReverse();
  else                rightStop();
}

void setup() {
  Serial.begin(115200);

  pinMode(L_IN1, OUTPUT);
  pinMode(L_IN2, OUTPUT);
  pinMode(L_IN3, OUTPUT);
  pinMode(L_IN4, OUTPUT);

  pinMode(R_IN1, OUTPUT);
  pinMode(R_IN2, OUTPUT);
  pinMode(R_IN3, OUTPUT);
  pinMode(R_IN4, OUTPUT);

  leftStop();
  rightStop();

  BP32.setup(&onConnectedController, &onDisconnectedController);
}

void loop() {
  if (BP32.update() && myControllers[0]) {
    processGamepad(myControllers[0]);
  }
  delay(1);
}
