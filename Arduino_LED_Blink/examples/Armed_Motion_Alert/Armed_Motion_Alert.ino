// Project 1: Arduino Uno armed PIR motion alert.
const int PIR_PIN = 2;
const int ARM_PIN = 4;
bool ready = false;
int lastMode = -1;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(ARM_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("PIR warming up. Wait 60 seconds.");
  delay(60000);
}

void loop() {
  bool armed = digitalRead(ARM_PIN) == LOW;
  bool motion = digitalRead(PIR_PIN) == HIGH;

  if (!armed) ready = false;
  else if (!motion) ready = true;

  // Require an idle reading after arming before accepting a new trigger.
  int mode = !armed ? 0 : !ready ? 1 : motion ? 3 : 2;

  if (mode != lastMode) {
    lastMode = mode;
    digitalWrite(LED_BUILTIN, mode == 3 ? HIGH : LOW);

    if (mode == 0) Serial.println("DISARMED");
    if (mode == 1) Serial.println("ARMED: WAITING FOR IDLE");
    if (mode == 2) Serial.println("ARMED: READY");
    if (mode == 3) Serial.println("MOTION ALERT");
  }
  delay(50);
}
