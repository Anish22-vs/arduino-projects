# Arduino Projects

## Project 1: Arduino Motion Alert with Arm/Disarm

A PIR sensor detects motion when the system is armed. The Uno lights the green LED and triggers one 200 ms buzzer pulse per motion event. The LED stays on until the PIR reports idle for two continuous seconds. Disarming stops both outputs.

[Latest sketch: Motion Buzzer](Arduino_LED_Blink/examples/Motion_Buzzer/Motion_Buzzer.ino) · [Wiring and test results](#latest-upgrade-wiring-and-test-results)

### How it works

```mermaid
flowchart TD
    A(["Power on · Warm up PIR for 60 s"]) --> B{"Is D4 grounded?"}
    B -- "No · Disarmed" --> C["LED off · Stop any beep"]
    B -- "Yes · Armed" --> D["Read PIR on D2"]
    D --> E{"What changed?"}

    E -- "New motion · HIGH for 200 ms" --> F["LED on · One 200 ms beep"]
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

### Build progression

| Step | What I built |
| --- | --- |
| 1. LED Blink | Timed the D13 LED and tried a 150 ms on / 850 ms off pattern. |
| 2. Manual switch | Read a D2 jumper with the internal pull-up and logged both switch states. |
| 3. PIR motion light | Replaced the D2 jumper with the PIR sensor and logged idle and motion. |
| 4. Armed motion alert | Used a separate D4 jumper to enable or cancel alerts. |
| 5. Motion-following light | Added 200 ms trigger confirmation and two-second idle confirmation to avoid flickering off during short gaps. |
| 6. One-beep alert | Added a D8 buzzer pulse timed with `millis()`, so the arm switch stays responsive. |

### Latest upgrade: wiring and test results

| Part | Arduino Uno connection |
| --- | --- |
| HC-SR501-style PIR | VCC to 5V, OUT to D2, GND to shared ground |
| Arming jumper | D4 to GND to arm; open to disarm |
| LED | D13 through a series resistor; short leg to shared ground |
| Piezo buzzer | D8 signal and shared GND, only for a 5 V-compatible low-current piezo (15 mA or less); otherwise use a suitable driver |

Use `ACTIVE_BUZZER = true` only for an active piezo; use `false` for passive. Open Serial Monitor at **9600 baud**, allow the PIR to warm up, then arm and move across its view.

**Bench evidence:** The photo shows the connected PIR and buzzer with the green LED lit. The serial capture shows repeated `MOTION: LIGHT ON, ONE BEEP → IDLE: LIGHT OFF` cycles. The log confirms that the firmware triggered a beep; the still images do not independently record the sound or measure its duration.

![Arduino Uno with PIR sensor, buzzer and green LED lit](Arduino_LED_Blink/motion-buzzer-hardware.jpg)

![Arduino Serial Monitor showing motion events and one beep command per logged event](Arduino_LED_Blink/motion-buzzer-serial-monitor.jpg)

### Earlier revisions

### Armed motion alert: wiring and tests

| Connection | Arduino Uno |
| --- | --- |
| HC-SR501-style PIR VCC / GND | 5V / GND |
| PIR OUT | D2 |
| Manual arming jumper | D4 to GND to arm; leave D4 open to disarm |
| External LED | D13 through a series resistor, short leg to GND |

1. Upload the [LED-only armed sketch](Arduino_LED_Blink/examples/Armed_Motion_Alert/Armed_Motion_Alert.ino), open Serial Monitor at **9600 baud**, and allow 60 seconds for warm-up.
2. Ground D4 to arm. Move in front of the PIR: expect `MOTION: LIGHT ON` after a steady high signal. Keep moving and confirm the light stays on.
3. Step out of view. Expect `IDLE: LIGHT OFF` after the PIR's built-in hold period and two seconds of continuous low.
4. With the light on, remove D4 from GND. Expect the LED to turn off and `DISARMED: LIGHT OFF`.

On an HC-SR501-style sensor, use the labeled **H** mode for retriggering if available. The PIR senses movement, not occupancy. `USE_ARM_SWITCH = false` enables motion-only operation.

**Bench evidence:** The screenshot below is from the [previous armed-alert sketch](Arduino_LED_Blink/examples/Previous_Armed_Alert/Previous_Armed_Alert.ino) and shows repeated ready/motion transitions. The checks above describe the latest revision; a new hardware capture has not been recorded.

![Serial Monitor showing repeated armed-ready and motion-alert transitions](Arduino_LED_Blink/armed-motion-serial-monitor.jpg)

### Earlier builds and test evidence

This project started with a timed LED blink and was extended to control the LED with a manual jumper switch. A PIR sensor was then added to make the LED respond to motion. These are the earlier stages of the same project.

- [Manual-switch sketch](Arduino_LED_Blink/Arduino_LED_Blink.ino)
- [Original timed Blink sketch](Arduino_LED_Blink/examples/Original_Blink/Original_Blink.ino)
- [PIR motion-light upgrade](#pir-motion-light-upgrade)

### Build photo

![Arduino Uno connected to a breadboard with the green LED lit](Arduino_LED_Blink/wiring-photo.jpg)

The photo shows the external green LED on during the build.

### Parts

Arduino Uno, USB data cable, breadboard, LED, current-limiting resistor (470 Ω or 1 kΩ), and three jumper wires (two for the LED circuit and one for the switch).

### Wiring

Disconnect USB before wiring. Connect **D13 → resistor → LED long leg** and **LED short leg → GND**. Keep the resistor in series with the LED.

For example, use the A–E side of the breadboard:

| Part | Connection |
| --- | --- |
| Resistor | B15 to B20 |
| LED | Long leg D20, short leg D22 |
| Signal jumper | Uno D13 to D15 |
| Ground jumper | Uno GND to E22 |
| Manual switch jumper | Uno D2 to an unused GND pin to close; leave the free end disconnected to open |

### Run and test

1. In Arduino IDE, open the sketch, select **Arduino Uno** and the port that appears when you connect the board, then click **Upload**.
2. Open Serial Monitor at **9600 baud**. Start with the free end of the D2 jumper disconnected: `SWITCH OPEN`, LED on.
3. Connect the free end to **GND only**, not 5V or VIN: `SWITCH CLOSED`, LED off. Disconnect to turn it back on. Repeat five times and check for one message per change.
4. If compilation succeeds but Windows cannot open the selected COM port, unplug and reconnect the board, then select the port that reappears.

`INPUT_PULLUP` holds D2 HIGH when open. Grounding the pin makes it LOW. The sketch rechecks after 30 ms to filter brief contact bounce.

### Manual switch test results

**Bench result:** The Uno reported `SWITCH OPEN` followed by `SWITCH CLOSED` in Serial Monitor at 9600 baud, confirming that it read both jumper states. The hardware photo shows the external LED lit with the jumper open.

**Hardware: open switch, LED on**

![Arduino Uno manual jumper switch and lit green breadboard LED](Arduino_LED_Blink/manual-switch-hardware.jpg)

**Serial Monitor: both switch states recorded**

![Arduino IDE Serial Monitor showing SWITCH OPEN followed by SWITCH CLOSED](Arduino_LED_Blink/manual-switch-serial-monitor.jpg)

### Arduino IDE timing experiment

The **150 ms on / 850 ms off** variant compiled for Arduino Uno. To reproduce this earlier experiment, change the original Blink example’s first delay to 150 and its second to 850. The current manual-switch sketch does not use timed blinking.

![Arduino IDE showing successful compilation of the 150 ms on and 850 ms off Blink variant](Arduino_LED_Blink/arduino-ide-timing-test.jpg)

### PIR motion-light upgrade

[Open the PIR motion-light sketch](Arduino_LED_Blink/examples/PIR_Motion_Light/PIR_Motion_Light.ino)

This version replaces the manual jumper with a PIR motion sensor. Keep the original D13 LED and series resistor. Disconnect USB before changing the wiring and follow the labels on your PIR module.

| PIR connection | Arduino Uno |
| --- | --- |
| VCC | 5V (for the HC-SR501-style module) |
| OUT | D2 |
| GND | GND |

Upload the PIR sketch and open Serial Monitor at **9600 baud**. Wait 60 seconds for warm-up, then move across the sensor’s view. The LED turns on when the PIR output is HIGH and turns off when the output goes LOW after the sensor’s hold time. The sketch logs only state changes.

**Bench result:** The Serial Monitor recorded repeated `IDLE → MOTION DETECTED → IDLE` cycles. The hardware photo shows the green LED lit with the PIR connected.

![Arduino Uno, PIR sensor and lit green LED on the breadboard](Arduino_LED_Blink/pir-motion-hardware.jpg)

![Serial Monitor showing repeated IDLE and MOTION DETECTED states](Arduino_LED_Blink/pir-motion-serial-monitor.jpg)
