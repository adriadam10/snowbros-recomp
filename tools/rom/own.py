"""What arcade/setup has to know of this game: its names, and the chips of its board, as MAME names them, with what is made of them."""

APP = "snowbros-recomp"
COMMENT = "Snow Bros., the arcade game, recompiled for PC"
COPY = "snowbros.zip"
SET = "Snow Bros. - Nick & Tom (set 1)"
CHIPS = {
    "sn6.bin": 0x4899DDCF,  # the program: its even bytes and its odd ones
    "sn5.bin": 0xAD310D3F,
    "sbros-1.41": 0x16F06B3A,  # the drawings
    "sbros-4.29": 0xE6EAB4E4,  # the sound
}
SOUND = ("sbros-4.29",)  # what tools/sound/convert.cpp reads

DOTS = [bytes((b >> 4, b & 15)) for b in range(256)]


def program(chips: dict[str, bytes]) -> bytes:
    """As the processor sees it."""
    even, odd = chips["sn6.bin"], chips["sn5.bin"]
    out = bytearray(len(even) * 2)
    out[::2], out[1::2] = even, odd
    return bytes(out)


def drawings(chips: dict[str, bytes]) -> bytes:
    """4096 pieces of 16 x 16, a byte a dot: the chip has two dots in each byte, in squares of 8 x 8, four to a piece."""
    dots = b"".join(map(DOTS.__getitem__, chips["sbros-1.41"]))
    rows = [dots[at : at + 8] for at in range(0, len(dots), 8)]  # of a square: eight of them, then the square at its right
    order = [n + half + y + side for n in range(0, len(rows), 32) for half in (0, 16) for y in range(8) for side in (0, 8)]
    return b"".join(map(rows.__getitem__, order))
