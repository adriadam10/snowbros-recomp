# runtime

What replaces the board, on the pieces of [arcade/](../arcade/README.md).

- `cpu/`: the game's memory and the names of its drawing orders, as translated code sees them.
- `board/`: its times, its controls and what it asks of the sound.
- `picture/`: its picture. The instructions that drew on the board call its orders (`orders.cpp`), and `Compose` (`picture.cpp`) puts together
  what they leave: up to 512 pieces, one over another. The board's memory for them does not exist.
- `sound/`: who sounds when there is no room for all: the board's rules ([docs/sound.md](../docs/sound.md)).
- `app/`: its names, words, switches and records, for the program.
