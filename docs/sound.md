# Sound

The board has a Z80 for the sound with an FM chip (YM3812), and no recorded voices. Neither is in the program: `make-sounds`
([tools/sound/](../tools/sound/), on [arcade/sound/](../arcade/sound/)) plays every sound once when the game is set up, from the player's
copy, and `runtime/sound/` plays those files.

## What the game asks for

One number at a time. `01` to `20` are effects, `21` to `2F` songs, `FE` is silence. Each number has four bytes at `30A6` of the sound's
program: how many voices it takes, the first one's score, which percussions, a bit each, and the first one's score.
`06`, `0E`, `0F`, `14` to `1A` and `1E` have nothing in them.

## Who sounds

Read in the sound's program (`1B9` to `280`), and kept in `runtime/sound/sound.cpp`:

- There are six voices and five percussions. Songs take three voices and all the percussions, but for the last two, which take all six.
- Nobody takes them from anybody. What does not fit waits until there is room, and while it waits, the numbers after it are forgotten.
- Each voice is free as soon as its own score ends, not when the whole sound does.
- The program looks at what was asked every 472 samples of the chip (11.3 ms), and only at the last number.

## The files

`game/sounds/` in the player's data: a WAV for each number, 16 bits at 41,666 samples a second (the FM chip's), and `sounds.txt`, a
line for each: number, the sample it goes on from after the last or -1, the samples at which each voice and percussion is free, how many
voices, and the percussions. A song's loop is exact: the converter stops when the memory of its scores is as it was before.

## How close it is

`tests/sound/` plays the orders of a game on the board and in the program, and on the board again, switched on a moment earlier, because
no two times are the same there. The whole game with its ending, 4,864 orders and 27 minutes (2026-12-27): the same level, -0.07 dB, 95 %
of the time within 2.3 (the board against itself, 1.2); of 30,838 stretches of 50 ms, 14 are heard in only one of the two (the board
against itself, 5).
