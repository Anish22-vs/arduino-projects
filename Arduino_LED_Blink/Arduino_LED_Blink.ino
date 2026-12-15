// Project 1: Arduino Uno LED controlled by a manual jumper switch.
// D2 left open: LED on. D2 connected to GND: LED off.
const int SWITCH_PIN = 2;
int lastState = -1;

void setup() {
  Serial.begin(9600);
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  int state = digitalRead(SWITCH_PIN);

  if (state != lastState) {
    delay(30);  // Check again to filter brief contact bounce.
    if (digitalRead(SWITCH_PIN) != state) return;

    lastState = state;
    bool isOpen = (state == HIGH);
    digitalWrite(LED_BUILTIN, isOpen ? HIGH : LOW);
    Serial.println(isOpen ? "SWITCH OPEN" : "SWITCH CLOSED");
  }
}
