// SPDX-License-Identifier: GPL-3.0-only
// Who sounds when there is no room for all, as the board's own program had it (sbros-4.29, 1B9 to 280): six voices and five percussions,
// and nobody takes them from anybody. What each sound takes is in sounds.txt: how many voices, and its percussions, a bit each.
#pragma once

#include "mixer.h"

namespace snowbros {

using arcade::LoadSounds;
using arcade::Sounds;
constexpr int kSoundRate = 3000000 / 72; // samples a second, of every file

class Player : public arcade::Mixer {
public:
    explicit Player(const Sounds &sounds);
    // A sound's number, or FE for silence. The board looks at it at its next tick, and only at the last one if there are more
    void Order(unsigned number) override { m_order = number; }

private:
    void Tick() override;
    void Freed(Playing &sound, size_t part) override;

    static constexpr unsigned kVoices = 6, kNumbers = 0x30;
    unsigned m_order = 0, m_voices = 0, m_percussions = 0;
    bool m_wanted[kNumbers] = {}; // asked for and not begun yet: it waits until it fits
};

} // namespace snowbros
