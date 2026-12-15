const int PIR_PIN = 2;
const int ARM_PIN = 4;
const int BUZZER_PIN = 8;

const bool ACTIVE_BUZZER = false;  // true for active piezo, false for passive piezo
const unsigned long BEEP_MS = 200;
const unsigned long MOTION_CONFIRM_MS = 200;
const unsigned long IDLE_CONFIRM_MS = 2000;

bool rawMotion = false;
bool lightOn = false;
bool beeping = false;
unsigned long changedAt = 0;
unsigned long beepStarted = 0;
unsigned long eventCount = 0;

void stopBeep() {
  if (!ACTIVE_BUZZER) noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);
  beeping = false;
}

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(ARM_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("PIR warming up. Wait 60 seconds.");
  delay(60000);
  changedAt = millis();
  Serial.println("Ready");
}

void loop() {
  unsigned long now = millis();

  if (digitalRead(ARM_PIN) == HIGH) {
    if (beeping) stopBeep();
    if (lightOn) Serial.println("DISARMED: LIGHT OFF");
    digitalWrite(LED_BUILTIN, LOW);
    lightOn = false;
    rawMotion = false;
    changedAt = now;
    return;
  }

  if (beeping && now - beepStarted >= BEEP_MS) stopBeep();

  bool sample = digitalRead(PIR_PIN) == HIGH;
  if (sample != rawMotion) {
    rawMotion = sample;
    changedAt = now;
  }

  unsigned long confirm = rawMotion ? MOTION_CONFIRM_MS : IDLE_CONFIRM_MS;
  if (rawMotion != lightOn && now - changedAt >= confirm) {
    lightOn = rawMotion;
    digitalWrite(LED_BUILTIN, lightOn ? HIGH : LOW);

    if (lightOn) {
      beepStarted = now;
      beeping = true;
      if (ACTIVE_BUZZER) digitalWrite(BUZZER_PIN, HIGH);
      else tone(BUZZER_PIN, 2000);
      eventCount++;
      Serial.print('[');
      Serial.print(now / 1000);
      Serial.print(" s] Event ");
      Serial.print(eventCount);
      Serial.println(": motion alert");
    } else {
      Serial.println("IDLE: LIGHT OFF");
    }
  }
}
