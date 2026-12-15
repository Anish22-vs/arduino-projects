
## Project 1: Arduino Uno LED Blink and Manual Switch

This project started with a timed LED blink and was extended to control the LED with a manual jumper switch. Both stages are part of **Project 1**.

- [Current manual-switch sketch](Arduino_LED_Blink/Arduino_LED_Blink.ino)
- [Original timed Blink sketch](Arduino_LED_Blink/examples/Original_Blink/Original_Blink.ino)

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
