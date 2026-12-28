// SPDX-License-Identifier: GPL-3.0-only
// Who sounds when there is no room for all (runtime/sound/sound.h), with sounds of our own: it needs nothing of the game.
// Usage: ctest --test-dir build -R player
#include "sound.h"

#include <cmath>
#include <cstdio>
#include <initializer_list>

namespace {

constexpr size_t kTick = 472, kLong = 20000;
int g_wrong = 0;

// Each sound is one value all along, so that the mix says which are sounding. Its voices and its percussions are free at `held`
arcade::Sound Flat(unsigned voices, unsigned percussions, int value, long loop = -1, std::initializer_list<long> held = {}) {
    std::vector<long> until(held);
    for (unsigned n = voices + static_cast<unsigned>(__builtin_popcount(percussions)); until.size() < n;) {
        until.push_back(loop < 0 ? static_cast<long>(kLong) : -1);
    }
    return {loop, until, {voices, percussions}, std::vector<int16_t>(kLong, static_cast<int16_t>(value))};
}

const arcade::Sounds kSounds = {
    {0x01, Flat(1, 0, 1)}, {0x02, Flat(2, 0, 10)}, {0x03, Flat(4, 0, 100, -1, {900, 900, kLong, kLong})}, {0x21, Flat(3, 0xF8, 1000, 0)}, {0x22, Flat(3, 0xF8, 2000, 0)},
};

struct Try {
    snowbros::Player player{kSounds};
    // The orders, one a tick, and how loud it is `ticks` after the last
    int After(std::initializer_list<unsigned> orders, size_t ticks = 2) {
        std::vector<float> out(kTick);
        for (const unsigned order : orders) {
            player.Order(order);
            player.Mix(out.data(), kTick);
        }
        while (ticks--) {
            player.Mix(out.data(), kTick);
        }
        return static_cast<int>(std::lround(out.back() * 32768));
    }
};

void Check(const char *what, int got, int want) {
    printf("%s %s: %d, should be %d\n", got == want ? "ok " : "NO ", what, got, want);
    g_wrong += got != want;
}

} // namespace

int main() {
    Check("a song and three voices more", Try().After({0x21, 0x02, 0x01}), 1011);
    Check("a fourth does not fit", Try().After({0x21, 0x02, 0x01, 0x01}), 1011);
    Try waits;
    waits.After({0x21, 0x02, 0x02}, 1);
    Check("it waits until there is room", waits.After({}, 50), 1010);
    Check("a second song, never", Try().After({0x21, 0x22}, 200), 1000);
    Check("after silence, it does", Try().After({0x21, 0xFE, 0x22}), 2000);
    Check("silence", Try().After({0x21, 0x01, 0xFE}, 20), 0);
    Check("two voices let go before the end leave room", Try().After({0x03, 0x02, 0x01}, 2), 110 + 1 - 0);
    Check("a song goes on after its last sample", Try().After({0x21}, 100), 1000);
    Check("an effect ends", Try().After({0x01}, 100), 0);
    Check("numbers that are no sound", Try().After({0x01, 0x90, 0x30, 0xFF}), 1);
    printf("%s\n", g_wrong ? "WRONG" : "all well");
    return g_wrong != 0;
}
