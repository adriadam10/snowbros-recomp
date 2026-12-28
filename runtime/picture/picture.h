// SPDX-License-Identifier: GPL-3.0-only
// The game's picture, as its drawing orders leave it: 512 pieces, one over another, and 256 colours. There is nothing else in this
// game: its floors, its walls and its letters are pieces too.
#pragma once

#include "timing.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace snowbros {

constexpr int kFirstLine = 16; // the game's coordinates start this many lines above the picture

// A piece of 16 x 16
struct Piece {
    uint16_t drawing = 0;
    uint8_t palette = 0;           // of sixteen
    bool follows = false;          // its place is counted from the piece before
    bool mirrored = false, upsideDown = false;
    uint16_t x = 0, y = 0;         // of nine bits: past 255 it comes in from the other side
};

// The game's drawings, a byte a dot, as tools/rom/drawings.py leaves them
struct Drawings {
    static constexpr size_t kCount = 4096, kSize = kCount * 256;
    explicit Drawings(std::vector<uint8_t> file);
    const uint8_t *Piece(unsigned n) const { return &m_file[(n % kCount) * 256]; }

private:
    std::vector<uint8_t> m_file;
};

class Picture {
public:
    static constexpr unsigned kPieces = 512, kColours = 256;

    // It ends: what is drawn from now on is for the next
    void End();
    // What the player sees, 0xAARRGGBB
    void Compose(const Drawings &drawings, uint32_t *out) const;

    // What the game draws on
    std::array<Piece, kPieces> pieces{};
    std::array<uint16_t, kColours> colours{}; // blue, green and red, five bits each
    bool upsideDown = false;                  // for a cabinet with its screen that way

private:
    // The same as the picture ended, which is what is seen. The pieces are seen a picture later: they were put together while the one
    // before was being shown
    std::array<Piece, kPieces> m_shown{}, m_next{};
    std::array<uint16_t, kColours> m_colours{};
    bool m_upsideDown = false;
};

} // namespace snowbros
