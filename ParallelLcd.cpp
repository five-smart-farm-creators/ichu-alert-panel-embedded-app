#include "ParallelLcd.h"

#include <Arduino.h>

namespace {

constexpr uint8_t kColumnCount = 16;
constexpr uint8_t kRow0Address = 0x80;
constexpr uint8_t kRow1Address = 0xC0;

}  // namespace

ParallelLcd::ParallelLcd(const uint8_t rsPin, const uint8_t enablePin, const uint8_t d4Pin, const uint8_t d5Pin,
                         const uint8_t d6Pin, const uint8_t d7Pin)
    : rsPin_(rsPin), enablePin_(enablePin), dataPins_{d4Pin, d5Pin, d6Pin, d7Pin} {
    initialize();
}

void ParallelLcd::showRows(const char* top, const char* bottom) const {
    writeRow(kRow0Address, top);
    writeRow(kRow1Address, bottom);
}

// HD44780 datasheet, figure 24: three 8-bit function sets reset the controller from any state before 4-bit mode.
void ParallelLcd::initialize() const {
    pinMode(rsPin_, OUTPUT);
    pinMode(enablePin_, OUTPUT);
    for (const uint8_t pin : dataPins_) {
        pinMode(pin, OUTPUT);
    }
    digitalWrite(rsPin_, LOW);
    digitalWrite(enablePin_, LOW);
    delay(50);
    writeNibble(0x03);
    delayMicroseconds(4500);
    writeNibble(0x03);
    delayMicroseconds(4500);
    writeNibble(0x03);
    delayMicroseconds(150);
    writeNibble(0x02);
    command(0x28);  // 4-bit bus, 2 lines, 5x8 font
    command(0x0C);  // display on, cursor off
    command(0x06);  // move the cursor right after each character
    command(0x01);  // clear
    delay(2);
}

void ParallelLcd::command(const uint8_t value) const {
    writeByte(value, false);
}

void ParallelLcd::writeCharacter(const char value) const {
    writeByte(static_cast<uint8_t>(value), true);
}

void ParallelLcd::writeByte(const uint8_t value, const bool isCharacter) const {
    digitalWrite(rsPin_, isCharacter ? HIGH : LOW);
    writeNibble(value >> 4);
    writeNibble(value & 0x0F);
}

void ParallelLcd::writeNibble(const uint8_t nibble) const {
    for (uint8_t bit = 0; bit < 4; ++bit) {
        digitalWrite(dataPins_[bit], (nibble >> bit) & 0x01 ? HIGH : LOW);
    }
    digitalWrite(enablePin_, HIGH);
    delayMicroseconds(1);
    digitalWrite(enablePin_, LOW);
    // Most instructions take 37 us; without the busy flag the driver waits a safe margin.
    delayMicroseconds(100);
}

void ParallelLcd::writeRow(const uint8_t address, const char* text) const {
    command(address);
    uint8_t column = 0;
    for (; column < kColumnCount && text[column] != '\0'; ++column) {
        writeCharacter(text[column]);
    }
    for (; column < kColumnCount; ++column) {
        writeCharacter(' ');
    }
}
