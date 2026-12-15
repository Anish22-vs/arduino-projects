// Project 1: keep the light on until the PIR has been idle for 2 seconds.
const int PIR_PIN = 2;
const int ARM_PIN = 4;
const bool USE_ARM_SWITCH = true;

const unsigned long ON_CONFIRM_MS = 200;
const unsigned long OFF_CONFIRM_MS = 2000;

bool rawMotion = false;
bool lightOn = false;
unsigned long changedAt = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(ARM_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.println("PIR warming up. Wait 60 seconds.");
  delay(60000);
  Serial.println("Ready");
  changedAt = millis();
}

void loop() {
  unsigned long now = millis();
  bool armed = !USE_ARM_SWITCH || digitalRead(ARM_PIN) == LOW;
  bool sample = digitalRead(PIR_PIN) == HIGH;

  if (!armed) {
    rawMotion = false;
    changedAt = now;
    if (lightOn) {
      lightOn = false;
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("DISARMED: LIGHT OFF");
    }
    return;
  }

  if (sample != rawMotion) {
    rawMotion = sample;
    changedAt = now;
  }

  unsigned long confirmMs = rawMotion ? ON_CONFIRM_MS : OFF_CONFIRM_MS;
  if (rawMotion != lightOn && now - changedAt >= confirmMs) {
    lightOn = rawMotion;
    digitalWrite(LED_BUILTIN, lightOn ? HIGH : LOW);
    Serial.println(lightOn ? "MOTION: LIGHT ON" : "IDLE: LIGHT OFF");
  }
}
