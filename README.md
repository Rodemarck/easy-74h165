# easy-74h165

Simple and efficient Arduino library for reading **74HC165** parallel-in/serial-out shift registers, allowing multiple digital inputs using only 3 Arduino pins.

---

## Features

- Read **8 digital inputs** per chip using only 3 Arduino pins
- Support for **multiple daisy-chained** 74HC165 chips (16, 24, 32 … inputs)
- Optional control of the **CLK INH** pin for precise timing
- Simple, intuitive API: `begin()`, `read()`, `getPin()`, `getByte()`
- Compatible with **all Arduino boards** (AVR, ARM, ESP8266, ESP32, …)

---

## Installation

### Arduino Library Manager
1. Open the Arduino IDE
2. Go to **Sketch → Include Library → Manage Libraries…**
3. Search for `Easy74HC165` and click **Install**

### Manual Installation
1. Download this repository as a ZIP file
2. In the Arduino IDE go to **Sketch → Include Library → Add .ZIP Library…**
3. Select the downloaded ZIP file

---

## Wiring

### Single Chip

| Arduino Pin | 74HC165 Pin        |
|-------------|--------------------|
| `loadPin`   | SH/LD (pin 1)      |
| `clockPin`  | CLK   (pin 2)      |
| `dataPin`   | QH    (pin 9)      |
| GND         | CLK INH (pin 15)   |
| VCC (5 V)   | VCC   (pin 16)     |
| GND         | GND   (pin 8)      |

Connect your input buttons/sensors to pins **A–H (pins 11–14, 3–6)** of the 74HC165. Use pull-down (or pull-up) resistors as appropriate.

### Multiple Daisy-Chained Chips

All chips share the same `loadPin` and `clockPin` lines. Connect the serial output of each chip to the serial input of the next:

```
74HC165 (chip 0)         74HC165 (chip 1)
QH (pin 9) ---------> SER (pin 10)
```

The Arduino `dataPin` is connected to **QH of the last chip** in the chain.

---

## API Reference

### Constructor

```cpp
Easy74HC165(uint8_t loadPin, uint8_t clockPin, uint8_t dataPin,
            uint8_t numChips = 1, int8_t clkInhPin = -1);
```

| Parameter   | Description                                                                 |
|-------------|-----------------------------------------------------------------------------|
| `loadPin`   | Arduino pin connected to SH/LD of the first chip                           |
| `clockPin`  | Arduino pin connected to CLK of all chips                                  |
| `dataPin`   | Arduino pin connected to QH of the **last** chip                           |
| `numChips`  | Number of 74HC165 chips chained together (default: `1`)                    |
| `clkInhPin` | Arduino pin connected to CLK INH. Pass `-1` (default) if tied to GND      |

---

### `void begin()`

Configures GPIO pins and allocates internal state. Call once in `setup()`.

---

### `void read()`

Latches the current state of all input pins and shifts the data in. Call this in `loop()` before reading pin states.

---

### `bool getPin(uint8_t pin)`

Returns the last-read state of a single input pin.

- **pin** – Zero-based index across all chips. Pin `0` = QA of chip 0, pin `7` = QH of chip 0, pin `8` = QA of chip 1, etc.
- Returns `true` (HIGH) or `false` (LOW). Returns `false` for out-of-range indices.

---

### `uint8_t getByte(uint8_t chipIndex = 0)`

Returns the last-read raw byte for a specific chip (bit 7 = QA, bit 0 = QH). Returns `0` for out-of-range chip indices.

---

### `uint8_t getNumPins()`

Returns the total number of readable input pins (`numChips × 8`).

---

## Examples

### Single Chip

```cpp
#include <Easy74HC165.h>

Easy74HC165 shifter(4, 5, 6); // loadPin, clockPin, dataPin

void setup() {
    Serial.begin(9600);
    shifter.begin();
}

void loop() {
    shifter.read();

    // Print raw byte value
    Serial.print("Byte: 0b");
    Serial.println(shifter.getByte(), BIN);

    // Print individual pin states
    for (uint8_t i = 0; i < shifter.getNumPins(); i++) {
        Serial.print(shifter.getPin(i) ? "1" : "0");
    }
    Serial.println();

    delay(500);
}
```

### Two Daisy-Chained Chips (16 inputs)

```cpp
#include <Easy74HC165.h>

Easy74HC165 shifter(4, 5, 6, 2); // loadPin, clockPin, dataPin, numChips

void setup() {
    Serial.begin(9600);
    shifter.begin();
}

void loop() {
    shifter.read();

    for (uint8_t chip = 0; chip < 2; chip++) {
        Serial.print("Chip ");
        Serial.print(chip);
        Serial.print(": 0b");
        Serial.println(shifter.getByte(chip), BIN);
    }

    delay(500);
}
```

---

## License

MIT License — see [LICENSE](LICENSE) for details.
