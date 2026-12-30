<p align="center"><img src="packaging/icon.svg" width="128" alt="snowbros-recomp logo"></p>

<h1 align="center">snowbros-recomp</h1>

<p align="center"><b><i>Snow Bros.</i> (Arcade) recompiled to run natively.</b></p>

<p align="center">
  <a href="https://recomplauncher.com/game/snowbros-recomp"><img src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" alt="Get it on RecompLauncher" height="56"></a>
</p>

<p align="center">
  <b><a href="https://github.com/adriadam10/snowbros-recomp/releases">Releases</a></b> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://github.com/adriadam10/snowbros-recomp/issues">Issues</a> ·
  <a href="docs/">Docs</a>
</p>

You need your own copy of the game, dumped from your own board: nothing of the game is in this repository or its
releases. It is a recompilation, not an emulator. Not affiliated with or endorsed by the game's publisher.

## Status

The whole game is there, from the launcher to the ending. A game of all fifty floors, played on its own from switching the board on to
the table of records after the ending (27 minutes), gives the same pictures as MAME, each at the same moment: 93,593 of 93,648
(2026-12-27). The other 55 are the board testing its memory as it is switched on, which is not imitated. That game was played with the
board's own switch for not dying. Its sound, all 4,864 orders, is at the board's level (-0.07 dB; 95 % of the time within 2.3).

## Installing

**Easy Setup**: install it from [RecompLauncher](https://recomplauncher.com/game/snowbros-recomp), pick your copy and press
Play. The launcher brings the updates and keeps your saves.

**On its own**:

1. Have your copy ready: `snowbros.zip`, the set MAME calls *Snow Bros. - Nick & Tom (set 1)*. Another version is refused, and it says why.
2. Download the file for your system from the [releases](https://github.com/adriadam10/snowbros-recomp/releases). Leave a gigabyte free.
   - **Windows** 10 (version 1809) or newer: unpack the `.zip` and open `snowbros-recomp.exe`.
   - **Linux** from 2022 or newer: make the `.AppImage` executable and open it, or unpack the `.tar.xz`.
3. Choose your copy or drop it on the window. It builds the game's code and its sounds on your PC, in about a minute; you install no
   compiler or anything else.

When a new version is out it tells you, and updates itself if you accept.

## Playing

| Arcade | Keyboard | Controller |
|---|---|---|
| Stick | Arrows | D-pad or left stick |
| Throw, jump | Z, X | West or east, south or north |
| Coin, start | C, Return | Back, Start |
| Second player's coin, start | 6, 2 | Back, Start of the second one |
| Menu: settings and quit | Escape | Guide |

Everything it writes goes to `~/.local/share/snowbros-recomp`, or `%LOCALAPPDATA%\snowbros-recomp` on Windows.

The table of records is kept from one day to the next, which the board did not do, and the picture can have the lines of a tube. Both
are in the settings, with the board's own options.

**Mods**: a folder for each one in `mods/`, there too. A WAV named as one of the game's sounds (`sounds/21.wav`) is heard in its
place, and a `drawings.bin` is used for the game's drawings.

## Building

With SDL 3, CMake and a C++20 compiler:

```console
$ git submodule update --init
$ cmake -S . -B build && cmake --build build
$ python3 arcade/setup/prepare.py --game=snowbros.zip --data data
$ build/snowbros-recomp --data data
```

## Layout

| Folder | What is in it |
|---|---|
| [runtime/](runtime/) | What replaces the board: its picture, who sounds, its controls and its words |
| [arcade/](arcade/) | What any arcade game on a 68000 needs: the translator, the program, the set-up and the tests |
| [tools/](tools/) | What is this game's in the set-up: its chips, its drawing orders, its sound board |
| [tests/](tests/) | The same for the tests |
| [docs/](docs/) | The board, the research and the sources |

After cloning: `git config core.hooksPath tools/git`.
