// SPDX-License-Identifier: GPL-3.0-only
#include "sound.h"

#include <algorithm>
#include <iterator>

namespace snowbros {

namespace {

constexpr unsigned kTick = 472;      // the FM chip's timer: 118 times 4 samples
constexpr float kLoudest = 32768;    // what is a 1 in the mix
constexpr float kSilenced = 6000;    // decibels a second of what is silenced: gone in a hundredth of one

} // namespace

Player::Player(const Sounds &sounds) : Mixer(sounds, kSoundRate, kLoudest, kTick) {}

void Player::Freed(Playing &sound, size_t part) {
    const unsigned voices = sound.sound->about[0];
    if (part < voices) {
        m_voices--;
    } else { // (the first percussion is the highest bit)
        unsigned bit = 0x80;
        for (size_t before = part - voices; !(sound.sound->about[1] & bit) || before--;) {
            bit >>= 1;
        }
        m_percussions &= ~bit;
    }
    sound.left = std::none_of(sound.sound->held.begin(), sound.sound->held.end(), [&](long at) { return at < 0 || at > sound.at; });
}

void Player::Tick() {
    if (m_order == 0xFE) {
        for (Playing &p : m_playing) {
            p.left = true;
            Fade(p, kSilenced);
        }
        m_voices = m_percussions = 0;
        std::fill(std::begin(m_wanted), std::end(m_wanted), false);
    } else if (m_order && m_order < kNumbers) {
        m_wanted[m_order] = true;
    }
    m_order = 0;
    for (unsigned number = 1; number < kNumbers; number++) {
        const auto found = m_wanted[number] ? m_sounds.find(number) : m_sounds.end();
        if (found == m_sounds.end()) {
            continue;
        }
        const unsigned voices = found->second.about[0], percussions = found->second.about[1];
        if (voices + m_voices > kVoices || (percussions & m_percussions)) { // it waits, and those after it are forgotten
            std::fill(m_wanted + number + 1, std::end(m_wanted), false);
            return;
        }
        m_wanted[number] = false;
        m_voices += voices;
        m_percussions |= percussions;
        m_playing.push_back({&found->second, 0});
    }
}

} // namespace snowbros
