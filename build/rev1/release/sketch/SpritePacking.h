#line 1 "/home/mike/code/chgame/roguecrystals/SpritePacking.h"
#pragma once

#include <stdint.h>

// Frequent palette/run pairs use 2, 4, or 6 bits. A 2-bit escape precedes rare bytes.
static constexpr uint8_t SpriteRuns[] = {
    0x10, 0x00, 0x11, 0x01, 0x02, 0x20, 0x60, 0x30, 0x03, 0x40, 0x12,
    0x04, 0xa0, 0x31, 0x21, 0x32, 0x70, 0x50, 0x80, 0x61, 0x05
};

constexpr uint8_t spriteRunCode(uint8_t value) {
    for (uint8_t i = 0; i < sizeof SpriteRuns; ++i)
        if (SpriteRuns[i] == value)
            return i;
    return sizeof SpriteRuns;
}

template <unsigned N>
constexpr unsigned spritePackedSize(const uint8_t (&runs)[N]) {
    unsigned bits = 0;
    for (uint8_t run : runs) {
        const uint8_t code = spriteRunCode(run);
        bits += code == 0 ? 2 : code < 5 ? 4 : code < 21 ? 6 : 10;
    }
    return (bits + 7) / 8 + 1;
}

template <unsigned Size>
struct PackedSprite {
    uint8_t data[Size]{};

    constexpr void append(unsigned &index, uint16_t code, uint8_t width) {
        const uint16_t shifted = code << (index & 7);
        data[index / 8] |= uint8_t(shifted);
        data[index / 8 + 1] |= uint8_t(shifted >> 8);
        index += width;
    }

    template <unsigned N>
    constexpr explicit PackedSprite(const uint8_t (&runs)[N]) {
        unsigned index = 0;
        for (uint8_t run : runs) {
            const uint8_t code = spriteRunCode(run);
            if (code == 0)
                append(index, 0, 2);
            else if (code < 5)
                append(index, 1 | ((code - 1) << 2), 4);
            else if (code < 21)
                append(index, 2 | ((code - 5) << 2), 6);
            else {
                append(index, 3, 2);
                append(index, run, 8);
            }
        }
    }
};

#define PACK_SPRITE(name) \
    static constexpr PackedSprite<spritePackedSize(name##Runs)> name##Packed(name##Runs); \
    static constexpr const uint8_t *name = name##Packed.data

struct SpriteReader {
    const uint8_t *data;
    uint16_t index = 0;

    uint8_t read(uint8_t width) {
        const uint16_t pair = data[index / 8] | (uint16_t(data[index / 8 + 1]) << 8);
        const uint8_t code = (pair >> (index & 7)) & ((1u << width) - 1);
        index += width;
        return code;
    }

    uint8_t next() {
        switch (read(2)) {
        case 0: return SpriteRuns[0];
        case 1: return SpriteRuns[1 + read(2)];
        case 2: return SpriteRuns[5 + read(4)];
        default: return read(8);
        }
    }
};
