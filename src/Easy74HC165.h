#ifndef EASY_74HC165_H
#define EASY_74HC165_H

#include <Arduino.h>

/**
 * @file Easy74HC165.h
 * @brief Arduino library for reading 74HC165 parallel-in/serial-out shift registers.
 *
 * The 74HC165 is an 8-bit shift register commonly used to expand digital inputs.
 * Multiple chips can be daisy-chained to read more than 8 inputs while still
 * using only 3 Arduino pins (plus an optional clock-inhibit pin).
 *
 * Typical wiring (single chip):
 *   Arduino          74HC165
 *   -------          -------
 *   loadPin  ------> SH/LD (pin 1)
 *   clockPin ------> CLK   (pin 2)
 *   dataPin  <------ QH    (pin 9)
 *   GND      ------> CLK INH (pin 15) [tie low to enable clock]
 *   VCC      ------> VCC   (pin 16)
 *   GND      ------> GND   (pin 8)
 *
 * For chained chips connect QH of chip N to SER (pin 10) of chip N+1.
 * All chips share the same CLK and SH/LD lines.
 */
class Easy74HC165 {
public:
    /**
     * @brief Construct a new Easy74HC165 object.
     *
     * @param loadPin   Arduino pin connected to SH/LD (pin 1) of the first chip.
     * @param clockPin  Arduino pin connected to CLK (pin 2) of all chips.
     * @param dataPin   Arduino pin connected to QH (pin 9) of the last chip in the chain.
     * @param numChips  Number of 74HC165 chips daisy-chained together (default: 1).
     * @param clkInhPin Arduino pin connected to CLK INH (pin 15). Pass -1 (default)
     *                  if CLK INH is permanently tied to GND.
     */
    Easy74HC165(uint8_t loadPin, uint8_t clockPin, uint8_t dataPin,
                uint8_t numChips = 1, int8_t clkInhPin = -1);

    /**
     * @brief Initialize the GPIO pins. Call once in setup().
     */
    void begin();

    /**
     * @brief Latch and shift in data from all chained chips.
     *
     * Must be called before getPin() or getByte() to capture the
     * current state of the input pins.
     */
    void read();

    /**
     * @brief Get the last-read state of a single input pin.
     *
     * @param pin Zero-based pin index across all chained chips.
     *            Pin 0 is QA of the first chip, pin 7 is QH of the first
     *            chip, pin 8 is QA of the second chip, and so on.
     * @return true if the pin is HIGH, false if LOW.
     *         Returns false for out-of-range indices.
     */
    bool getPin(uint8_t pin) const;

    /**
     * @brief Get the last-read raw byte for a specific chip.
     *
     * Bit 7 (MSB) corresponds to pin QA and bit 0 (LSB) to pin QH of
     * the requested chip, matching the shift-out order of the 74HC165.
     *
     * @param chipIndex Zero-based chip index (default: 0).
     * @return 8-bit value representing the 8 inputs of the chip.
     *         Returns 0 for out-of-range indices.
     */
    uint8_t getByte(uint8_t chipIndex = 0) const;

    /**
     * @brief Get the total number of readable input pins.
     *
     * @return numChips * 8
     */
    uint8_t getNumPins() const;

private:
    uint8_t  _loadPin;
    uint8_t  _clockPin;
    uint8_t  _dataPin;
    uint8_t  _numChips;
    int8_t   _clkInhPin;
    uint8_t* _data;   ///< Buffer holding one byte per chip (heap-allocated in begin())
};

#endif // EASY_74HC165_H
