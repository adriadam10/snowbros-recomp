// SPDX-License-Identifier: GPL-3.0-only
// A game heard by the board and by the program (arcade/tests/sound/compare.h says how).
// Usage: sound-compare CHIPS SOUNDS OUT < ORDERS    CHIPS: the folder with sbros-4.29; SOUNDS: what make-sounds made
#include "compare.h"
#include "sound.h"
#include "soundboard.h"
#include "timing.h"

#include <memory>

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "usage: sound-compare CHIPS SOUNDS OUT < ORDERS\n");
        return 2;
    }
    const auto program = arcade::sound::Read(std::filesystem::path(argv[1]) / "sbros-4.29", 0x8000);
    const auto sounds = snowbros::LoadSounds(argv[2]);
    const auto board = [&](const char *name, int before) {
        auto played = std::make_shared<snowbros::sound::Soundboard>(program);
        for (int i = 0; i < before; i++) {
            played->Next();
        }
        return arcade::sound::Heard{name, [played](unsigned n) { played->Command(static_cast<uint8_t>(n)); }, [played] { return played->Next(); }};
    };
    auto player = std::make_shared<snowbros::Player>(sounds);
    const auto next = [player] {
        float one;
        player->Mix(&one, 1);
        return static_cast<int>(one * 32768);
    };
    const double picture = static_cast<double>(snowbros::kPictureCycles) / snowbros::kPictures / 8e6 * snowbros::kSoundRate;
    return arcade::sound::Compare(argv[3], snowbros::kSoundRate, picture,
                                  {board("board-fm", snowbros::kSoundRate), board("again-fm", snowbros::kSoundRate + 333),
                                   {"native-fm", [player](unsigned n) { player->Order(n); }, next}});
}
