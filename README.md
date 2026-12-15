# Embedded Projects

A collection of hands-on embedded systems builds.

## Project 1: Arduino Uno LED Blink

[Open the Arduino sketch](Arduino_LED_Blink/Arduino_LED_Blink.ino)

The sketch toggles the Uno's onboard **L** LED one second on and one second off. An external LED on digital pin 13 can follow the same pattern.

### Build photo

![Arduino Uno connected to a breadboard with the green LED lit](Arduino_LED_Blink/wiring-photo.jpg)

The photo shows the external green LED on during the build.

### Parts

Arduino Uno, USB data cable, breadboard, LED, current-limiting resistor (470 Ω or 1 kΩ), and two jumper wires.

### Wiring

Disconnect USB before wiring. Connect **D13 → resistor → LED long leg** and **LED short leg → GND**. Keep the resistor in series with the LED.

For example, use the A–E side of the breadboard:

| Part | Connection |
| --- | --- |
| Resistor | B15 to B20 |
| LED | Long leg D20, short leg D22 |
| Signal jumper | Uno D13 to D15 |
| Ground jumper | Uno GND to E22 |

### Run and test

1. In Arduino IDE, open the sketch, select **Arduino Uno** and the port that appears when you connect the board, then click **Upload**.
2. Check that **L** blinks first. After wiring the external LED, it should blink in sync.
3. Try 150 ms on and 850 ms off to see the effect of changing the delays. Upload again after editing.
4. If compilation succeeds but Windows cannot open the selected COM port, unplug and reconnect the board, then select the port that reappears.

### Arduino IDE timing experiment

The **150 ms on / 850 ms off** variant compiled for Arduino Uno. The repository sketch keeps the original one-second on/off timing; step 3 above shows how to reproduce this variant.

![Arduino IDE showing successful compilation of the 150 ms on and 850 ms off Blink variant](Arduino_LED_Blink/arduino-ide-timing-test.jpg)
