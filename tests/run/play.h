// SPDX-License-Identifier: GPL-3.0-only
// What arcade/tests/run has to know of this game: the names of its keys, what there is in a dump and the orders of its own.
#pragma once

#include "board.h"

#include <fstream>
#include <map>
#include <sstream>
#include <string>

namespace snowbros::play {

constexpr size_t kShared = kRamSize; // of the memory, what the game itself uses

inline bool Press(Controls &controls, const std::string &key) {
    static const std::map<std::string, uint8_t> kPlayer = {{"up", 1}, {"down", 2}, {"left", 4}, {"right", 8}, {"shoot", 16}, {"jump", 32}, {"third", 64}},
                                                kOthers = {{"start", 1}, {"start2", 2}, {"coin", 4}, {"coin2", 8}};
    if (const auto found = kOthers.find(key); found != kOthers.end()) {
        controls.others |= found->second;
        return true;
    }
    const bool second = !key.empty() && key.back() == '2'; // up2, shoot2...
    const auto found = kPlayer.find(second ? key.substr(0, key.size() - 1) : key);
    if (found == kPlayer.end()) {
        return false;
    }
    controls.players[second] |= found->second;
    return true;
}

// A DIP switch, by the name MAME gives it, with the value of its bits there
inline bool Dip(Controls &controls, const std::string &name, unsigned long value) {
    if (name != "Invulnerability") {
        return false;
    }
    controls.switches[1] = static_cast<uint8_t>((controls.switches[1] & ~0x40u) | (value & 0x40));
    return true;
}

inline void Dump(const Board &board, const std::string &path) {
    std::ofstream(path, std::ios::binary).write(reinterpret_cast<const char *>(board.ram.data()), kRamSize);
}

inline bool More(Board &, const Drawings &, const std::string &, std::istringstream &) {
    return false;
}

} // namespace snowbros::play
