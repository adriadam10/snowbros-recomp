// SPDX-License-Identifier: GPL-3.0-only
// The sound board of Snow Bros., for the set-up and the tests: a Z80 at 6 MHz and a YM3812 at 3 MHz. Facts from MAME's snowbros.cpp
// and from its own program (sbros-4.29).
#pragma once

#include "board.h"
#include "make.h"
#include "ym3812.h"

#include <array>
#include <vector>

namespace snowbros::sound {

constexpr unsigned kRate = 3000000 / 72;

class Soundboard : public arcade::sound::Board<arcade::sound::Ym3812> {
public:
    explicit Soundboard(std::vector<uint8_t> program) : Board(2), m_program(std::move(program)) { m_cpu.Reset(); }

    void Command(uint8_t number) override {
        m_latch = number;
        m_cpu.Nmi();
    }
    int Next() {
        int sum = 0;
        for (const int channel : NextFm()) {
            sum += channel;
        }
        return sum;
    }
    const std::array<uint8_t, 0x800> &Ram() const { return m_ram; }
    // Its program has done all it had to and waits for the next tick (19C)
    bool Waiting() const { return m_cpu.pc >= 0x19C && m_cpu.pc <= 0x19D; }

    uint8_t Read(uint16_t a) override { return a < 0x8000 ? m_program[a] : a < 0x8800 ? m_ram[a - 0x8000] : 0xFF; }
    void Write(uint16_t a, uint8_t value) override {
        if (a >= 0x8000 && a < 0x8800) {
            m_ram[a - 0x8000] = value;
        }
    }
    uint8_t In(uint16_t port) override { return (port & 0xFF) == 2 ? m_fm.read_status() : (port & 0xFF) == 4 ? m_latch : 0xFF; }
    void Out(uint16_t port, uint8_t value) override {
        if ((port & 0xFF) == 2) {
            m_fm.write_address(value);
        } else if ((port & 0xFF) == 3) {
            m_fm.write_data(value);
        }
    }

private:
    std::vector<uint8_t> m_program;
    std::array<uint8_t, 0x800> m_ram{};
    uint8_t m_latch = 0;
};

} // namespace snowbros::sound
