# tests

Most of them are in [arcade/](../arcade/tests/README.md), and run from this repository. Here, what they have to know of this game. Its code goes
inside them: `arcade/setup/translate.sh --chips game/snowbros.zip`, and then the target.

| File | Needs the game | What it is |
|---|---|---|
| [board.json](board.json) | | The board, for the ones in `arcade/`: every block against Unicorn, and every picture and its moment against MAME |
| [run/play.h](run/play.h), [explore.h](run/explore.h) | | The keys, and what the explorer goes after: the next enemy, up to the end of a floor |
| [sound/player.cpp](sound/player.cpp) | No | Who sounds when there is no room for all |
| [sound/compare.cpp](sound/compare.cpp) | Yes | A game's sound by the board and by the program; `arcade/tests/sound/measure.py` says how far apart they are |
