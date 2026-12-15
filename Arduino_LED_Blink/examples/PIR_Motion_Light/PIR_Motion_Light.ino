// Project 1 upgrade: Arduino Uno motion-activated LED.
const int PIR_PIN = 2;
int lastState = -1;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("Warming up. Wait 60 seconds.");
  delay(60000);
}

void loop() {
  int state = digitalRead(PIR_PIN);
  if (state != lastState) {
    lastState = state;
    digitalWrite(LED_BUILTIN, state);
    Serial.println(state == HIGH ? "MOTION DETECTED" : "IDLE");
  }
  delay(50);
}
