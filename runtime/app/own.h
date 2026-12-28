// SPDX-License-Identifier: GPL-3.0-only
// What arcade/app has to know of this game: its names, its switches, its words, where its records are, and how its board is given the
// controls and its picture is shown.
#pragma once

#include <SDL3/SDL.h>

#include <cstdint>

#include "board.h"
#include "controls.h"
#include "menu/words.h"

namespace own {

inline constexpr const char *kId = "snowbros-recomp";  // the package's name, the program's, the data folder's
inline constexpr const char *kTitle = "Snow Bros.";
inline constexpr const char *kRepo = "adriadam10/snowbros-recomp";  // on GitHub: where an update comes from
inline constexpr const char *kCopy = "snowbros.zip";                // the player's copy, in the data folder's game/
inline constexpr const char *kFirst = "SHOOT", *kSecond = "JUMP";   // its two buttons, for the orders of live.h

// The board's switches, the first group in the low byte: the usual ones, and the settings that change some, as recomplauncher.json names them
struct Switch {
    const char *name;
    unsigned mask;
};
inline constexpr unsigned kUsual = 0xFFFE;
inline constexpr Switch kSwitches[] = {{"demo_sounds", 0x0008}, {"difficulty", 0x0300}, {"bonus_life", 0x0C00}, {"lives", 0x3000}, {"continue", 0x8000}};

// The records: the score to beat, and five scores with their floors and names. They are there when the first and last bytes are these
struct Record {
    uint32_t at, size;
    uint8_t first, last;
};
inline constexpr Record kRecords[] = {{0x1001CA, 0x40, 0x00, 0x4F}};

// They have just been put back. The game has already written the score to beat, seven figures at the top of the picture, and does not do it
// again until a game starts: as its routine at 681C does, with nothing (1F) in the place of the zeros before the first figure
inline void Restored(snowbros::Board &board) {
    const uint32_t score = board.Word(0x1001CA) << 16 | board.Word(0x1001CC);
    bool begun = false;
    for (int n = 0; n < 8; n++) {
        const uint32_t figure = score >> (28 - 4 * n) & 15;
        begun |= figure || n == 7;
        board.ram[0x1014A2 - snowbros::kRamStart + 10 * n + 1] = static_cast<uint8_t>(begun ? figure + 4 : 0x1F);
    }
}

inline constexpr rmenu::Phrase kWords[] = {
    {"Your copy of Snow Bros. (snowbros.zip)", "Tu copia de Snow Bros. (snowbros.zip)", "Votre copie de Snow Bros. (snowbros.zip)",
     "Deine Kopie von Snow Bros. (snowbros.zip)", "La tua copia di Snow Bros. (snowbros.zip)"},
    {"100,000 and every 200,000", "100.000 y cada 200.000", "100 000 puis tous les 200 000", "100.000 und alle 200.000", "100.000 e ogni 200.000"},
    {"Never", "Nunca", "Jamais", "Nie", "Mai"},
};

// How large what Show gives can be, and how many of the game's dots it is across
inline constexpr int kMostWidth = snowbros::kWidth, kMostHeight = snowbros::kHeight;
inline int Columns() { return snowbros::kWidth; }
// The picture to `out`, 0xAARRGGBB, and its size
inline SDL_Point Show(const snowbros::Board &board, const snowbros::Drawings &drawings, bool, float, uint32_t *out) {
    board.picture.Compose(drawings, out);
    return {snowbros::kWidth, snowbros::kHeight};
}
// What the board is told for a picture, of what each player holds and held the one before
inline snowbros::Controls Say(const uint32_t (&held)[controls::kPlayers], const uint32_t (&)[controls::kPlayers], uint16_t switches) {
    snowbros::Controls out;
    for (int player = 0; player < controls::kPlayers; player++) {
        out.players[player] = static_cast<uint8_t>(held[player] & 0x3F);  // (the same bits as controls.h's)
        out.others |= static_cast<uint8_t>((held[player] & controls::Start ? 1 << player : 0) | (held[player] & controls::Coin ? 4 << player : 0));
    }
    out.switches[0] = static_cast<uint8_t>(switches), out.switches[1] = static_cast<uint8_t>(switches >> 8);
    return out;
}

}  // namespace own
