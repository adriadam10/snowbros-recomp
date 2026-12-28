// SPDX-License-Identifier: GPL-3.0-only
#include "board.h"

namespace snowbros {

void Board::RunFrame(const Controls &now) {
    controls = now;
    commands.clear();
    Run();
}

uint32_t IoRead(Cpu &c, uint32_t address, unsigned bytes) {
    const Controls &now = Board::Current().controls;
    uint32_t word = 0;
    switch (address & ~1u) {
    case 0x300000: word = 3; break; // the sound's processor: it has found itself well (it has by far when the game first asks)
    case 0x500000: word = static_cast<uint32_t>((~now.players[0] & 0x7F) << 8 | now.switches[0]); break;
    case 0x500002: word = static_cast<uint32_t>((~now.players[1] & 0x7F) << 8 | now.switches[1]); break;
    case 0x500004: word = static_cast<uint32_t>((~now.others & 0xFF) << 8); break;
    case 0x800000: case 0x900000: case 0xA00000: break; // (`clr` reads what it is about to clear)
    default: Nowhere(c, "read of", address);
    }
    return bytes == 2 ? word : (address & 1) ? word & 0xFF : word >> 8;
}

void IoWrite(Cpu &c, uint32_t address, unsigned, uint32_t value) {
    Board &board = Board::Current();
    switch (address & ~1u) {
    case 0x200000: break; // the lights of the coin slots, and a sign of life
    case 0x300000: board.commands.push_back(static_cast<uint8_t>(value)); break;
    case 0x400000: board.picture.upsideDown = !(value & 0x8000); break;
    case 0x800000: board.Attended(4); break;
    case 0x900000: board.Attended(3); break;
    case 0xA00000: board.Attended(2); break;
    default: Nowhere(c, "write to", address);
    }
}

// When it is switched on, the game tries the memory of the picture, which is not here. It is always well, and takes as long as it did:
// counted from the routine's own instructions, for each of its two calls
bool RunHook(Cpu &c, uint32_t address) {
    if (address != 0x9F4) {
        Fatal(c, "a hook with no native routine", address);
    }
    const uint32_t words = (c.d[4] & 0xFFFF) + 1;
    c.a[2] = c.a[0] + c.d[2];
    c.a[1] = c.a[0] + words * c.d[2];
    c.flagC = false;
    c.pc = native::R32(c, c.a[7]);
    c.a[7] += 4;
    c.Spend(words == 0xF00 ? 4'859'026 : 648'002);
    return true;
}

} // namespace snowbros
