# Bagh Chal

Bagh Chal ("move the tiger") is a traditional board game from Nepal for two players: one plays
4 tigers and the other plays 20 goats. The tigers try to eat goats by jumping over them, and the
goats try to trap the tigers so they cannot move.

Written in C++ with the [Allegro](https://liballeg.org) game library. It was first made with
Dev-C++ and Allegro 4, and has been ported to Allegro 5 so it runs on current Windows.

![Gameplay: a tiger is selected and its possible moves are marked in yellow](screenshots/gameplay.png)

![End of a game: all four tigers are trapped and the goats win](screenshots/goat_wins.png)

## How to play

The board is a 5×5 grid of points joined by lines. Pieces sit on the points and move along the lines.
Every other point also has diagonal lines.

**Goats** move first.
- In the first part of the game, each goat turn places one new goat on any empty point, until all 20 are on the board.
- After that, a goat turn moves one goat one step along a line to an empty point.
- Goats cannot jump.

**Tigers** start on the four corners.
- A tiger moves one step along a line to an empty point, or
- jumps over a goat to the empty point directly behind it, in a straight line. The goat is eaten.

**Winning**
- The **tigers win** when they have eaten 5 goats.
- The **goats win** when none of the 4 tigers can move or jump.

## Controls

| Action | Input |
| --- | --- |
| Place a goat / select a piece / move it | Left click |
| Cancel the selected piece | Right click |
| Play again after a game | `Y` (or `N` to quit) |
| Quit | `Esc` or close the window |

When you select a piece, yellow squares show where it can go.
The panel on the right shows whose turn it is, how many goats are placed and how many have been eaten.

## Download and run

1. Download `BagChal-<version>-win64.zip` from the releases page.
2. Unzip it anywhere.
3. Double-click `bagh_chal.exe`.

Keep all the files in the zip together: the game needs the `.dll`, `.bmp` and `.WAV` files next to the `.exe`.

## Building from source (Windows)

1. Install [MSYS2](https://www.msys2.org) and open the **MSYS2 UCRT64** terminal.
2. Install the compiler and libraries:
   ```
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-allegro mingw-w64-ucrt-x86_64-pkgconf make zip
   ```
3. In this folder run:
   - `make` to build `bagh_chal.exe` and copy the DLLs it needs next to it
   - `make release` to also create the release zip in `release/`
   - `make clean` to remove build output

## Files

| File | Used for |
| --- | --- |
| `main.cpp` | The whole game |
| `bord.bmp`, `tiger.bmp`, `goat.bmp`, `target.bmp`, `pointer.bmp` | Board, pieces, move marker, mouse pointer |
| `background.WAV`, `tiger.WAV`, `goat.WAV`, `clapping.WAV` | Background music and sound effects |
| `bagh_chal.ico`, `bagh_chal.rc` | Program icon and version info built into the `.exe` |
| `no sound main.cpp` | The original Allegro 4 version without sound (not built) |
| `LICENSES/` | Licenses of the third-party libraries shipped with the release |

## History

- **v1.0**: the original Allegro 4 game, built with Dev-C++ 4.9.9.2.
- **v2.0**: ported to Allegro 5 with several bug fixes, a DOS-style black board, new matching tiger and goat
  sprites, a program icon, right click to cancel a selection, a goats placed/eaten counter, and tigers winning
  at 5 goats instead of 6.

## Third-party libraries

The Windows release includes Allegro 5 and the libraries it uses (OpenAL Soft, libFLAC, libogg, libvorbis,
Opus, DUMB, libwebp) plus the GCC runtime. Their licenses are in [`LICENSES/`](LICENSES/README.md).
