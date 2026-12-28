// SPDX-License-Identifier: GPL-3.0-only
// The game running: its controls, what it asks of the sound and the picture it draws, on arcade/board's machine.
#pragma once

#include "machine.h"
#include "picture.h"

#include <vector>

namespace snowbros {

struct Controls {
    // What is held, a bit each: up, down, left, right, throw, jump and the third button, for each player
    uint8_t players[2] = {};
    uint8_t others = 0; // start of one and of two players, and a coin in each slot
    // The board's two groups of DIP switches, as it reads them; these are the ones it left the factory with
    uint8_t switches[2] = {0xFE, 0xFF};
};

class Board : public Machine {
public:
    using Machine::Machine;
    // The game up to its next picture
    void RunFrame(const Controls &controls);
    static Board &Current() { return static_cast<Board &>(Machine::Current()); }

    Controls controls;
    std::vector<uint8_t> commands; // what the game asked of the sound since the last picture
    Picture picture;

private:
    void Began() override {}
    void Ended() override { picture.End(); }
};

} // namespace snowbros
