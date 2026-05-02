/**
 * Easy74HC165 - SingleChip example
 *
 * Reads all 8 input pins from a single 74HC165 chip and prints their
 * states to the Serial Monitor every 500 ms.
 *
 * Wiring:
 *   Arduino pin 4  --> SH/LD (pin 1)
 *   Arduino pin 5  --> CLK   (pin 2)
 *   Arduino pin 6  <-- QH    (pin 9)
 *   GND            --> CLK INH (pin 15)
 *   VCC            --> VCC   (pin 16)
 *   GND            --> GND   (pin 8)
 */

#include <Easy74HC165.h>

// loadPin, clockPin, dataPin
Easy74HC165 shifter(4, 5, 6);

void setup() {
    Serial.begin(9600);
    shifter.begin();
}

void loop() {
    shifter.read();

    Serial.print("Byte: 0b");
    Serial.print(shifter.getByte(), BIN);
    Serial.print("  Pins: ");

    for (uint8_t i = 0; i < shifter.getNumPins(); i++) {
        Serial.print(shifter.getPin(i) ? "1" : "0");
    }
    Serial.println();

    delay(500);
}
