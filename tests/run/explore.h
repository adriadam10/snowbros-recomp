// SPDX-License-Identifier: GPL-3.0-only
// What arcade/tests/run/explore.cpp has to know of this game. A stretch is a floor: it is over when the game goes on to the next one.
#pragma once

#include "play.h"

#include <cstdlib>
#include <iterator>
#include <random>
#include <tuple>

namespace snowbros::explore {

constexpr uint32_t kFloor = 0x101572, kLeft = 0x101574; // which one it is, from 0, and the enemies left in it
constexpr uint32_t kPlayer = 0x1015B2, kEnemies = 0x101632, kEach = 0x40; // the objects; an object's place is at 6 and 8, its state at 16
constexpr uint32_t kSnow = 0x22; // of an enemy: FF without any, 3 more each throw and a ball from 18 on (all hex); it melts on its own
constexpr unsigned kMost = 10;
constexpr uint32_t kBosses[] = {0x1018B2, 0x1018F2}; // the same, for the big ones there are every ten floors, with their energy at 18
constexpr uint32_t kBeaten = 0xFFFF;                 // it goes from 0 to this
inline bool Fights(const Board &board, uint32_t boss) {
    return board.Word(boss + 0x16) & 0x8000 && board.Word(boss + 0x18) != kBeaten;
}

// (what a player does here: throw snow a lot, and push)
struct Play {
    const char *keys;
    unsigned long least, most;
};
constexpr Play kPlays[] = {
    {"left", 4, 40}, {"right", 4, 40}, {"left+jump", 4, 24}, {"right+jump", 4, 24}, {"jump", 2, 20}, {"left", 1, 6}, {"right", 1, 6},
    {"left+shoot", 1, 3}, {"right+shoot", 1, 3}, {"shoot", 1, 3}, {"shoot", 1, 3}, {"shoot", 1, 3}, {"shoot", 1, 3},
    {"third", 2, 6}, {"third", 2, 6}, {"third", 2, 6}, // (a button this game does not use: letting go, to throw again)
};
// The two lives it starts with, again and again
constexpr const char *kAlive = "";

// At random, or after the nearest enemy: up to its floor, near it, snow until it is a ball, and against it
inline Play Next(const Board &board, std::mt19937 &random) {
    static bool threw = false; // (letting go comes after each throw)
    const Play any = kPlays[random() % std::size(kPlays)];
    if (threw) {
        threw = false;
        return {"third", 2, 3};
    }
    // (straight after an enemy one gets stuck where there are walls between: one time in three it goes anywhere for a while)
    static bool wanders = false;
    if (random() % 10 == 0) {
        wanders = random() % 3 == 0;
    }
    if (wanders || random() % 4 == 0) {
        return any;
    }
    const auto place = [&](uint32_t object, uint32_t at) { return static_cast<int>(board.Word(object + at)); };
    const int x = place(kPlayer, 6), y = place(kPlayer, 8);
    int nearest = 1 << 30, across = 0, up = 0;
    bool ball = false;
    for (unsigned n = 0; n < kMost; n++) {
        const uint32_t enemy = kEnemies + n * kEach;
        if (!(board.Word(enemy + 0x16) & 0x8000)) {
            continue;
        }
        const int dx = place(enemy, 6) - x, dy = place(enemy, 8) - y, far = std::abs(dx) + 3 * std::abs(dy);
        if (far < nearest) {
            const uint32_t snow = board.Word(enemy + kSnow);
            nearest = far, across = dx, up = dy, ball = snow >= 0x18 && snow < 0xFF;
        }
    }
    const uint32_t boss = kBosses[!Fights(board, kBosses[0]) || (Fights(board, kBosses[1]) && random() % 2)];
    if (board.Word(kFloor) % 10 == 9 && Fights(board, boss) && !ball && random() % 2) { // snow at the boss, from its height
        const int dx = place(boss, 6) - x, dy = place(boss, 8) - y;
        if (std::abs(dy) < 0x1800) {
            if (std::abs(dx) > 0x3800) {
                return dx > 0 ? Play{"right", 6, 16} : Play{"left", 6, 16};
            }
            threw = true;
            return dx > 0 ? Play{"right+shoot", 2, 3} : Play{"left+shoot", 2, 3};
        }
        nearest = 0, across = dx, up = dy;
    }
    if (nearest == 1 << 30) {
        return any;
    }
    const bool right = across > 0;
    if (up > 0x600) {
        return random() % 3 == 0 ? Play{"jump", 10, 30} : right ? Play{"right+jump", 8, 30} : Play{"left+jump", 8, 30};
    }
    if (up < -0x600) { // (down is over an edge, on whichever side it is)
        return random() % 2 ? Play{"right", 10, 60} : Play{"left", 10, 60};
    }
    if (ball || std::abs(across) > 0x1800) {
        return right ? Play{"right", 6, 20} : Play{"left", 6, 20};
    }
    threw = true;
    return right ? Play{"right+shoot", 2, 3} : Play{"left+shoot", 2, 3};
}

using Key = std::tuple<int, int, int, int, int>; // the bosses' energy, enemies left, how covered they are, where the player is

inline Key Where(const Board &board) {
    int snow = 0;
    for (unsigned n = 0; n < kMost; n++) {
        const uint32_t enemy = kEnemies + n * kEach, on = board.Word(enemy + kSnow);
        if ((board.Word(enemy + 0x16) & 0x8000) && on && on < 0xFF) {
            snow += on >= 0x18 ? 4 : 1 + static_cast<int>(on / 8);
        }
    }
    int energy = 0;
    if (board.Word(kFloor) % 10 == 9) {
        for (const uint32_t boss : kBosses) {
            energy += Fights(board, boss) ? static_cast<int>(board.Word(boss + 0x18)) + 1 : 0;
        }
        // (before the first one comes, there is nothing to read: that is not to have beaten it)
        energy = board.Word(kBosses[0] + 0x16) & 0x8000 ? energy : 0xFFFF;
    }
    return {energy, static_cast<int>(board.Word(kLeft)), snow, static_cast<int>(board.Word(kPlayer + 6) >> 11), static_cast<int>(board.Word(kPlayer + 8) >> 11)};
}
inline long Near(const Key &key) { return -200L * std::get<0>(key) - 20L * std::get<1>(key) + std::get<2>(key); }
inline long Near(const Board &board) { return Near(Where(board)); }

inline uint32_t Begin(const Board &board) { return board.Word(kFloor); }
// 1 when the stretch is over, -1 when the game is, 0 while it goes on
inline int Ended(uint32_t first, const Board &board) {
    const uint32_t now = board.Word(kFloor);
    return now == first ? 0 : now == first + 1 ? 1 : -1;
}

} // namespace snowbros::explore
