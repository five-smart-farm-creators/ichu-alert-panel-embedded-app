#ifndef PARALLEL_LCD_H
#define PARALLEL_LCD_H

#include <stdint.h>

// HD44780 16x2 LCD wired in 4-bit parallel mode, for the prototype LCD that has no I2C backpack.
// RW is tied to GND, so the driver only writes and waits the datasheet times instead of reading the busy flag.
class ParallelLcd {
public:
    ParallelLcd(uint8_t rsPin, uint8_t enablePin, uint8_t d4Pin, uint8_t d5Pin, uint8_t d6Pin, uint8_t d7Pin);

    // Rewrites both rows, padding each one with spaces to 16 characters.
    void showRows(const char* top, const char* bottom) const;

private:
    void initialize() const;
    void command(uint8_t value) const;
    void writeCharacter(char value) const;
    void writeByte(uint8_t value, bool isCharacter) const;
    void writeNibble(uint8_t nibble) const;
    void writeRow(uint8_t address, const char* text) const;

    uint8_t rsPin_;
    uint8_t enablePin_;
    uint8_t dataPins_[4];
};

#endif  // PARALLEL_LCD_H
