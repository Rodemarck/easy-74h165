#include "Easy74HC165.h"

Easy74HC165::Easy74HC165(uint8_t loadPin, uint8_t clockPin, uint8_t dataPin,
                         uint8_t numChips, int8_t clkInhPin)
    : _loadPin(loadPin),
      _clockPin(clockPin),
      _dataPin(dataPin),
      _numChips(numChips > 0 ? numChips : 1),
      _clkInhPin(clkInhPin),
      _data(nullptr)
{
}

void Easy74HC165::begin()
{
    pinMode(_loadPin,  OUTPUT);
    pinMode(_clockPin, OUTPUT);
    pinMode(_dataPin,  INPUT);

    if (_clkInhPin >= 0) {
        pinMode(static_cast<uint8_t>(_clkInhPin), OUTPUT);
        digitalWrite(static_cast<uint8_t>(_clkInhPin), LOW); // enable clock
    }

    digitalWrite(_loadPin,  HIGH); // idle: shift mode
    digitalWrite(_clockPin, LOW);

    if (_data == nullptr) {
        _data = new uint8_t[_numChips]();
    }
}

void Easy74HC165::read()
{
    if (_data == nullptr) {
        return;
    }

    // Pulse SH/LD LOW to latch parallel inputs into the register
    digitalWrite(_loadPin, LOW);
    delayMicroseconds(5);
    digitalWrite(_loadPin, HIGH);

    // Shift out all bits, MSB first (QA first)
    for (uint8_t chip = 0; chip < _numChips; chip++) {
        uint8_t value = 0;
        for (uint8_t bit = 0; bit < 8; bit++) {
            // Sample current bit
            if (digitalRead(_dataPin) == HIGH) {
                value |= (1 << (7 - bit));
            }
            // Clock next bit out
            digitalWrite(_clockPin, HIGH);
            delayMicroseconds(5);
            digitalWrite(_clockPin, LOW);
            delayMicroseconds(5);
        }
        _data[chip] = value;
    }
}

bool Easy74HC165::getPin(uint8_t pin) const
{
    if (_data == nullptr || pin >= static_cast<uint8_t>(_numChips) * 8u) {
        return false;
    }
    uint8_t chipIndex = pin / 8;
    uint8_t bitIndex  = pin % 8;
    return (_data[chipIndex] >> (7 - bitIndex)) & 0x01;
}

uint8_t Easy74HC165::getByte(uint8_t chipIndex) const
{
    if (_data == nullptr || chipIndex >= _numChips) {
        return 0;
    }
    return _data[chipIndex];
}

uint8_t Easy74HC165::getNumPins() const
{
    return static_cast<uint8_t>(_numChips * 8u);
}
