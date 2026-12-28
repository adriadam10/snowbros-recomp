// SPDX-License-Identifier: GPL-3.0-only
// Make the audio files the game plays, from the player's copy (arcade/setup/prepare.py runs this).
// Usage: make-sounds CHIPS OUT    CHIPS: the folder with sbros-4.29. In OUT, a WAV for each number and sounds.txt
//                                     (arcade/sound/make.h says what its columns are, and runtime/sound/sound.h the last two)
#include "soundboard.h"

#include <cstdio>
namespace {

using namespace snowbros::sound;

// The six voices and five percussions, 1A bytes each: the first byte is 0 when nobody has it
constexpr size_t kPlaces = 0x44, kEach = 0x1A;

class One : public arcade::sound::Alone {
public:
    One(const std::vector<uint8_t> &program, unsigned number) : m_board(program) {
        for (unsigned i = 0; i < kRate; i++) {
            m_board.Next();
        }
        m_board.Command(static_cast<uint8_t>(number));
        do { // (until its tick takes the order, which leaves FF in its place, and has done with it)
            m_board.Next();
        } while (m_board.Ram()[0] != 0xFF || !Waiting());
    }
    int Next() override { return m_board.Next(); }
    bool Waiting() const override { return m_board.Waiting(); }
    uint32_t Held() const override {
        uint32_t held = 0;
        for (unsigned n = 0; n < 11; n++) {
            held |= m_board.Ram()[kPlaces + n * kEach] ? 1u << n : 0;
        }
        return held;
    }
    std::string State() const override { return {m_board.Ram().begin() + 3, m_board.Ram().begin() + 0x162}; }

private:
    Soundboard m_board;
};

} // namespace

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "usage: make-sounds CHIPS OUT\n");
        return 2;
    }
    try {
        const auto program = arcade::sound::Read(std::filesystem::path(argv[1]) / "sbros-4.29", 0x8000);
        std::vector<arcade::sound::Numbered> table; // (four bytes each: voices, the first one's score, percussions, theirs)
        for (unsigned number = 0x2F; number; number--) { // (the songs are the last and the longest)
            const size_t at = 0x30A6 + number * 4;
            const unsigned voices = program[at], percussions = program[at + 2] & 0xF8u;
            uint32_t takes = (1u << voices) - 1;
            for (unsigned n = 0; n < 5; n++) { // (the first one is the highest bit)
                takes |= percussions >> (7 - n) & 1 ? 1u << (6 + n) : 0;
            }
            table.push_back({number, takes, std::to_string(voices) + " " + std::to_string(percussions)});
        }
        arcade::sound::Make(argv[2], kRate, table, [&](unsigned number) { return std::make_unique<One>(program, number); });
    } catch (const std::exception &error) {
        fprintf(stderr, "make-sounds: %s\n", error.what());
        return 1;
    }
}
