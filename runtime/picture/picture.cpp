// SPDX-License-Identifier: GPL-3.0-only
#include "picture.h"

#include <algorithm>
#include <stdexcept>

namespace snowbros {

Drawings::Drawings(std::vector<uint8_t> file) : m_file(std::move(file)) {
    if (m_file.size() != kSize) {
        throw std::runtime_error("the drawings are not the size they should be");
    }
}

void Picture::End() {
    m_shown = m_next;
    m_next = pieces;
    m_colours = colours;
    m_upsideDown = upsideDown;
}

void Picture::Compose(const Drawings &drawings, uint32_t *out) const {
    std::array<uint32_t, kColours> seen;
    for (unsigned n = 0; n < kColours; n++) {
        const auto part = [&](unsigned from) {
            const uint32_t five = m_colours[n] >> from & 31u;
            return five << 3 | five >> 2;
        };
        seen[n] = 0xFF000000u | part(0) << 16 | part(5) << 8 | part(10);
    }
    constexpr unsigned kNothing = 0xF0; // the colour behind everything
    std::fill(out, out + kWidth * kHeight, seen[kNothing]);
    unsigned atX = 0, atY = 0;
    for (const Piece &piece : m_shown) {
        atX = piece.x + (piece.follows ? atX : 0);
        atY = piece.y + (piece.follows ? atY : 0);
        const auto place = [&](unsigned at) {
            at = (m_upsideDown ? 240 - at : at) & 0x1FF;
            return static_cast<int>(at) - (at >= 0x100 ? 0x200 : 0);
        };
        const int left = place(atX), top = place(atY) - kFirstLine;
        const unsigned across = piece.mirrored != m_upsideDown ? 15 : 0, down = piece.upsideDown != m_upsideDown ? 15 : 0;
        const uint8_t *drawing = drawings.Piece(piece.drawing);
        for (int y = std::max(0, -top); y < std::min(16, kHeight - top); y++) {
            const uint8_t *row = drawing + (static_cast<unsigned>(y) ^ down) * 16;
            uint32_t *to = out + (top + y) * kWidth + left;
            for (int x = std::max(0, -left); x < std::min(16, kWidth - left); x++) {
                if (const uint8_t dot = row[static_cast<unsigned>(x) ^ across]) {
                    to[x] = seen[piece.palette * 16u + dot];
                }
            }
        }
    }
}

} // namespace snowbros
