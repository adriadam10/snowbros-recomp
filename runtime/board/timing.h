// SPDX-License-Identifier: GPL-3.0-only
// The board's times, for arcade/board: the processor at 8 MHz, 57.5 pictures a second, and three interrupts in each.
#pragma once

#include <cstdint>

namespace snowbros {

constexpr int kWidth = 256, kHeight = 224;
constexpr uint64_t kClock = 8'000'000;                         // cycles a second
constexpr unsigned kLines = 262;                               // of a picture, with the ones that are not shown
constexpr uint64_t kPictureCycles = 16'000'000, kPictures = 115; // so many cycles for so many pictures

struct Asks {
    unsigned level, after; // an interrupt, and how many lines after the picture's last one
};
constexpr Asks kInterrupts[] = {{2, 0}, {4, 54}, {3, 150}}; // the picture has ended; lines 32 and 128 of the board's count
constexpr bool kUntilAttended = true;                       // it goes on asking until the game tells it to stop

} // namespace snowbros
