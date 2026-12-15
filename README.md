# Arduino Projects

## Project 1: After-Hours Lab Motion Monitor

**Example problem:** A lab assistant needs to know when movement occurs in a shared storeroom after closing. A local buzzer is easy to miss and leaves nothing to inspect later. This Arduino bench prototype combines an arm/disarm switch, a PIR sensor, a local alert, and numbered events in Serial Monitor. It detects motion in one area, not individual people. The timestamps are time since boot; it does not yet keep a persistent or real-time-clock log.

### How it works

```mermaid
flowchart TD
    A(["Power on · Warm up PIR for 60 s"]) --> B{"Is D4 grounded?"}
    B -- "No · Disarmed" --> C["LED off · Stop any beep"]
    B -- "Yes · Armed" --> D["Read PIR on D2"]
    D --> E{"What changed?"}

    E -- "New motion · HIGH for 200 ms" --> F["LED on · One beep · Log event and elapsed time"]
    E -- "Idle · LOW for 2 s" --> G["LED off"]
    E -- "No confirmed change" --> H["Keep the current LED state"]

    F --> J(["Check the switch and sensor again"])
    G --> J
    H --> J
    C --> J
    J --> B

    classDef start fill:#e0f2fe,stroke:#0284c7,color:#082f49,stroke-width:2px;
    classDef decision fill:#ede9fe,stroke:#7c3aed,color:#2e1065,stroke-width:2px;
    classDef motion fill:#dcfce7,stroke:#16a34a,color:#052e16,stroke-width:2px;
    classDef idle fill:#f1f5f9,stroke:#64748b,color:#0f172a;
    classDef off fill:#ffedd5,stroke:#ea580c,color:#431407,stroke-width:2px;
    class A,J start;
    class B,E decision;
    class F motion;
    class D,G,H idle;
    class C off;
```

### Finished build: PIR, LED, and one-beep buzzer

[![Full-width 16:9 hardware photo showing the Arduino Uno, PIR sensor, lit green LED, and buzzer](Arduino_LED_Blink/motion-buzzer-hardware.jpg)](Arduino_LED_Blink/motion-buzzer-hardware.jpg)

*Click the photo to inspect the wiring at full resolution.*

#### Final Arduino code: with event counter

[Open the sketch file](Arduino_LED_Blink/examples/Motion_Event_Counter/Motion_Event_Counter.ino) · [Wiring and test steps](#final-wiring-and-test)

```cpp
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
```

#### Arduino IDE and Serial Monitor

![Arduino IDE logging numbered motion alerts with elapsed timestamps](Arduino_LED_Blink/motion-event-counter-serial-monitor.jpg)

The armed Uno triggers one 200 ms buzzer pulse at the start of a motion event. The LED stays on until the PIR reports two continuous seconds of idle. Disarming stops both outputs. The updated Serial Monitor capture shows numbered motion alerts separated by idle states. Timestamps are seconds since the Uno booted, not clock time; the counter resets on restart.

### Step-by-step build

#### 1. Blink the LED

Started with the onboard LED, then added the external green LED on **D13** through a series resistor to GND. Changed the timing to **150 ms on / 850 ms off** and compiled the variant.

| Hardware preview | Code preview |
| --- | --- |
| <a href="Arduino_LED_Blink/wiring-photo.jpg"><img src="Arduino_LED_Blink/wiring-photo.jpg" alt="External green LED wired to the Arduino Uno" width="420"></a> <br> Hardware: D13 LED with series resistor. | <a href="Arduino_LED_Blink/arduino-ide-timing-test.jpg"><img src="Arduino_LED_Blink/arduino-ide-timing-test.jpg" alt="Arduino IDE showing the 150 ms on and 850 ms off experiment" width="420"></a> <br><br> <code>digitalWrite(LED_BUILTIN, HIGH);</code><br><code>delay(150);</code><br><code>digitalWrite(LED_BUILTIN, LOW);</code><br><code>delay(850);</code> <br><br> [Full sketch](Arduino_LED_Blink/examples/Original_Blink/Original_Blink.ino) |

The linked baseline uses one second on/off. The screenshot shows the timing experiment.

#### 2. Read a manual switch

Added a jumper to **D2** with the internal pull-up. An open jumper turned the LED on; grounding the jumper turned it off. Serial Monitor recorded both states.

| Hardware preview | Code preview |
| --- | --- |
| <a href="Arduino_LED_Blink/manual-switch-hardware.jpg"><img src="Arduino_LED_Blink/manual-switch-hardware.jpg" alt="Arduino Uno with manual jumper and lit LED" width="420"></a> <br> Hardware: D2 jumper used as a manual switch. | <a href="Arduino_LED_Blink/manual-switch-serial-monitor.jpg"><img src="Arduino_LED_Blink/manual-switch-serial-monitor.jpg" alt="Manual switch code and OPEN/CLOSED results" width="420"></a> <br><br> <code>pinMode(SWITCH_PIN, INPUT_PULLUP);</code><br><code>bool isOpen = (state == HIGH);</code><br><code>digitalWrite(LED_BUILTIN, isOpen ? HIGH : LOW);</code> <br><br> [Full sketch](Arduino_LED_Blink/Arduino_LED_Blink.ino) |

#### 3. Detect motion with a PIR

Replaced the D2 jumper with the PIR output. After a 60-second warm-up, the LED followed the PIR and the monitor recorded repeated motion and idle states.

| Hardware preview | Code preview |
| --- | --- |
| <a href="Arduino_LED_Blink/pir-motion-hardware.jpg"><img src="Arduino_LED_Blink/pir-motion-hardware.jpg" alt="Arduino Uno with PIR and lit LED" width="420"></a> <br> Hardware: PIR output replaces the D2 jumper. | <a href="Arduino_LED_Blink/pir-motion-serial-monitor.jpg"><img src="Arduino_LED_Blink/pir-motion-serial-monitor.jpg" alt="PIR code and motion/idle results" width="420"></a> <br><br> <code>int state = digitalRead(PIR_PIN);</code><br><code>digitalWrite(LED_BUILTIN, state);</code> <br><br> [Full sketch](Arduino_LED_Blink/examples/PIR_Motion_Light/PIR_Motion_Light.ino) |

#### 4. Add arm and disarm

Moved the manual control to **D4**: grounding D4 arms the Uno; leaving it open disarms. The bench capture shows repeated transitions between ready and motion alert.

| Hardware preview | Code preview |
| --- | --- |
| <a href="Arduino_LED_Blink/armed-motion-hardware.jpg"><img src="Arduino_LED_Blink/armed-motion-hardware.jpg" alt="Armed PIR circuit with green LED lit" width="420"></a> <br> Hardware: D4 arm jumper added. | <a href="Arduino_LED_Blink/armed-motion-serial-monitor.jpg"><img src="Arduino_LED_Blink/armed-motion-serial-monitor.jpg" alt="Arm/disarm code and motion alert results" width="420"></a> <br><br> <code>bool armed = digitalRead(ARM_PIN) == LOW;</code><br><code>if (!armed) ready = false;</code><br><code>else if (!motion) ready = true;</code> <br><br> [Full sketch](Arduino_LED_Blink/examples/Previous_Armed_Alert/Previous_Armed_Alert.ino) |

#### 5. Keep the light on until confirmed idle

Changed the LED logic to require **200 ms of steady HIGH** to turn on and **two continuous seconds of LOW** to turn off. Short gaps in the PIR signal no longer switch the LED off immediately.

| Hardware preview | Code preview |
| --- | --- |
| <a href="Arduino_LED_Blink/armed-motion-hardware.jpg"><img src="Arduino_LED_Blink/armed-motion-hardware.jpg" alt="Same armed PIR hardware used for the filtering revision" width="420"></a> <br> Same wiring as step 4. No separate screenshot for this software-only revision. | <code>const unsigned long ON_CONFIRM_MS = 200;</code><br><code>const unsigned long OFF_CONFIRM_MS = 2000;</code> <br><br> [Full sketch](Arduino_LED_Blink/examples/Armed_Motion_Alert/Armed_Motion_Alert.ino) |

#### 6. Add one beep per motion event

Added the buzzer on **D8** and timed its chirp with `millis()` so the Uno can keep reading the arm switch. The buzzer triggers when the light first turns on, not on every PIR reading.

| Hardware preview | Code preview |
| --- | --- |
| <a href="Arduino_LED_Blink/motion-buzzer-hardware.jpg"><img src="Arduino_LED_Blink/motion-buzzer-hardware.jpg" alt="Arduino Uno with PIR, LED, and buzzer" width="420"></a> <br> Hardware: buzzer added on D8. | <a href="Arduino_LED_Blink/motion-buzzer-serial-monitor.jpg"><img src="Arduino_LED_Blink/motion-buzzer-serial-monitor.jpg" alt="Buzzer code and one-beep motion logs" width="420"></a> <br><br> <code>beepStarted = now;</code><br><code>beeping = true;</code><br><code>if (beeping &amp;&amp; now - beepStarted &gt;= BEEP_MS) stopBeep();</code> <br><br> [Full sketch](Arduino_LED_Blink/examples/Motion_Buzzer/Motion_Buzzer.ino) |

#### 7. Count and timestamp each motion event

Increment the counter once when the LED turns on. Log the event number and seconds since startup without changing the wiring, the LED timing, or the one-beep behavior.

| Hardware preview | Code and test preview |
| --- | --- |
| <a href="Arduino_LED_Blink/motion-buzzer-hardware.jpg"><img src="Arduino_LED_Blink/motion-buzzer-hardware.jpg" alt="Same Arduino, PIR, LED and buzzer wiring used for the event counter" width="420"></a> | <a href="Arduino_LED_Blink/motion-event-counter-serial-monitor.jpg"><img src="Arduino_LED_Blink/motion-event-counter-serial-monitor.jpg" alt="Serial Monitor showing Events 11 through 15 with elapsed seconds and intervening idle messages" width="420"></a> <br><br> <code>eventCount++;</code><br><code>Serial.print(now / 1000);</code><br><code>Serial.print(eventCount);</code><br><br>[Full sketch](Arduino_LED_Blink/examples/Motion_Event_Counter/Motion_Event_Counter.ino) |

**Bench result:** The capture shows Events 11–15 in sequence, with idle messages between events. Example: `[173 s] Event 11: motion alert`.

### Final wiring and test

| Part | Arduino Uno connection |
| --- | --- |
| HC-SR501-style PIR | VCC to 5V, OUT to D2, GND to shared ground |
| Arm jumper | D4 to GND to arm; open to disarm |
| Green LED | D13 through a series resistor; short leg to shared ground |
| Buzzer | D8 and shared GND, only for a 5 V-compatible piezo rated at 15 mA or less. Otherwise use a suitable driver. |

Disconnect USB before wiring. In the final sketch, set `ACTIVE_BUZZER` to `true` for an active piezo or `false` for a passive one. Upload, open Serial Monitor at **9600 baud**, and wait **60 seconds** for the PIR. Arm and move across the sensor's view, then step away until idle. Repeat to check that a new numbered event appears only after a return to idle. To test cancellation, disarm during an alert and check that the outputs stop.
