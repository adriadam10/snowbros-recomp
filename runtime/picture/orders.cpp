// SPDX-License-Identifier: GPL-3.0-only
// The game's drawing orders: what its instructions listed in tools/translate/drawing.txt call instead of writing to the board. An order
// names its piece or colour the way the game counts them: by its place in the board's memory, which is not here.
#include "board.h"

namespace snowbros::native {

namespace {

// The picture to draw on, `later` cycles from now: this one, or the next if this one has ended
Picture &Drawn(const Cpu &c, unsigned later) {
    Board &board = Board::Current();
    board.EndPicture(c, later);
    return board.picture;
}

} // namespace

void DrawColour(Cpu &c, uint32_t at, uint32_t value, unsigned later) {
    const uint32_t n = ((at & 0xFFFFFF) - 0x600000) / 2;
    if (n >= Picture::kColours) {
        Fatal(c, "a colour there is not", at);
    }
    Drawn(c, later).colours[n] = static_cast<uint16_t>(value);
}

// A piece comes in five orders: how it is, across, down, and which drawing in two
void DrawPiece(Cpu &c, uint32_t at, uint32_t value, unsigned later) {
    at &= 0xFFFFFF;
    const uint32_t n = (at - 0x700000) / 2;
    if (n / 8 >= Picture::kPieces) {
        return; // when it is switched on, it puts away 64 more than there are (3F094)
    }
    Piece &piece = Drawn(c, later).pieces[n / 8];
    const auto low = static_cast<uint16_t>(value & 0xFF);
    switch (n % 8) {
    case 3:
        piece.palette = static_cast<uint8_t>(low >> 4);
        piece.follows = low & 4;
        piece.x = static_cast<uint16_t>((piece.x & 0xFF) | (low & 1) << 8);
        piece.y = static_cast<uint16_t>((piece.y & 0xFF) | (low & 2) << 7);
        break;
    case 4: piece.x = static_cast<uint16_t>((piece.x & 0x100) | low); break;
    case 5: piece.y = static_cast<uint16_t>((piece.y & 0x100) | low); break;
    case 6: piece.drawing = static_cast<uint16_t>((piece.drawing & 0x3F00) | low); break;
    case 7:
        piece.drawing = static_cast<uint16_t>((piece.drawing & 0xFF) | (low & 0x3F) << 8);
        piece.mirrored = low & 0x80;
        piece.upsideDown = low & 0x40;
        break;
    default: break; // (three that say nothing)
    }
}

} // namespace snowbros::native
