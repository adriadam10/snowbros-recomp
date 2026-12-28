// SPDX-License-Identifier: GPL-3.0-only
// What arcade/cpu/m68000 has to know of this game: its name, its memory and its drawing orders. It is part of what translated code depends
// on, so it hardly changes.
#pragma once

#include <stdint.h>

#define ARCADE_GAME snowbros
#define ARCADE_DRAWS(X) X(Piece) X(Colour)

namespace snowbros {
constexpr uint32_t kRomSize = 0x40000, kRamStart = 0x100000, kRamSize = 0x4000;
} // namespace snowbros
