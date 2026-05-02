/**
 * Easy74HC165 - MultipleChips example
 *
 * Reads 16 input pins from two daisy-chained 74HC165 chips and prints
 * their states to the Serial Monitor every 500 ms.
 *
 * Wiring:
 *   Arduino pin 4  --> SH/LD  (pin 1) of both chips (shared)
 *   Arduino pin 5  --> CLK    (pin 2) of both chips (shared)
 *   Arduino pin 6  <-- QH     (pin 9) of the SECOND chip
 *   Chip 1 QH (pin 9) --> Chip 2 SER (pin 10)
 *   GND            --> CLK INH (pin 15) of both chips
 *   VCC            --> VCC   (pin 16) of both chips
 *   GND            --> GND   (pin 8) of both chips
 */

#include <Easy74HC165.h>

// loadPin, clockPin, dataPin, numChips
Easy74HC165 shifter(4, 5, 6, 2);

void setup() {
    Serial.begin(9600);
    shifter.begin();
}

void loop() {
    shifter.read();

    for (uint8_t chip = 0; chip < 2; chip++) {
        Serial.print("Chip ");
        Serial.print(chip);
        Serial.print(" byte: 0b");
        Serial.print(shifter.getByte(chip), BIN);
        Serial.print("  ");
    }

    Serial.print("All pins: ");
    for (uint8_t i = 0; i < shifter.getNumPins(); i++) {
        Serial.print(shifter.getPin(i) ? "1" : "0");
    }
    Serial.println();

    delay(500);
}
