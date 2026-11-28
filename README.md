# Conway's Game of Life

[![CI](https://github.com/jtravesi/ConwayGameOfLife/actions/workflows/ci.yml/badge.svg)](https://github.com/jtravesi/ConwayGameOfLife/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

[Conway's Game of Life](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life) written in C++ with [SFML](https://www.sfml-dev.org/). Draw cells with the mouse, start the simulation and watch them evolve.

![A glider gun, a pulsar and a pentadecathlon](docs/gameplay.gif)

## Download

Ready-to-run builds for Linux, Windows and macOS are attached to every [release](https://github.com/jtravesi/ConwayGameOfLife/releases/latest). Unpack the archive and run `life` (`life.exe` on Windows), keeping the `Resources` folder next to it.

- **Linux:** x86_64, built on a recent Ubuntu. It only needs X11 and OpenGL, which any desktop has, and runs on Wayland through XWayland. Distributions much older than the build machine may lack the glibc it needs; build from source there.
- **Windows:** 64-bit. No installer and nothing else to install.
- **macOS:** Apple Silicon. The app is not signed, so macOS refuses to open it the first time: right-click `life`, choose **Open** and confirm.

## Controls

| Input | Action |
|---|---|
| <kbd>Space</kbd> | Run or pause |
| <kbd>N</kbd> | Next generation, while paused |
| <kbd>C</kbd> | Clear the board |
| <kbd>R</kbd> | Fill the board at random |
| <kbd>+</kbd> / <kbd>-</kbd> | Faster or slower: 1, 2, 5, 10, 20, 30 or 60 generations per second |
| Left click | Draw cells (hold and drag to draw more) |
| Right click | Erase cells |
| <kbd>Esc</kbd> | Quit |

You can draw and erase at any time, running or paused. The side panel shows whether the simulation is running, the generation, the population and the speed.

## The rules

The board is a grid of cells, each alive or dead. In every generation, each cell looks at its eight neighbours:

- A live cell with two or three live neighbours survives. Any other live cell dies.
- A dead cell with exactly three live neighbours comes to life.

Every cell changes at the same time. The board doesn't wrap around: cells beyond the border count as dead.

## Settings

[`Resources/settings.ini`](Resources/settings.ini) sets the board and the starting speed. Change the value under each line; the program looks for the comment lines, so leave them as they are.

| Setting | Default | Meaning |
|---|---|---|
| Cell size | `12.0f` | Size of a cell, in pixels |
| Board width | `80` | Width of the board, in cells |
| Board height | `60` | Height of the board, in cells |
| Initial patron random | `0` | `1` to start with a random board, `0` for an empty one |
| Time step | `0.1f` | Seconds per generation at startup (0.1 is 10 per second) |

The window is sized to fit the board, so very large boards or cells need a large screen. If the file is missing, the defaults above are used.

## Building from source

You need **CMake 3.28+** and a **C++17 compiler** (GCC, Clang or MSVC). CMake downloads and builds SFML 3 for you, so there is nothing else to install on Windows or macOS. On Linux, install the X11, OpenGL and udev development files first:

```bash
# Debian / Ubuntu
sudo apt install libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev

# Arch / CachyOS
sudo pacman -S --needed libx11 libxrandr libxcursor libxi systemd-libs mesa
```

Then build and run:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/life
```

On Windows the same commands leave the program in `build\Release\life.exe`. Visual Studio can also open the folder directly, since it understands `CMakeLists.txt`.

If you already have SFML 3 installed, configure with `-DLIFE_USE_SYSTEM_SFML=ON` to use it instead of downloading it.

## Project structure

| Path | What it contains |
|---|---|
| `src/main.cpp` | Window and main loop |
| `src/Application` | Settings, controls, timing and the side panel |
| `src/Board` | The grid of cells and the rules of the game |
| `src/Resources` | Finds the `Resources` folder next to the executable |
| `Resources/` | Font and `settings.ini` |

## Credits

- Font: [Roboto](https://fonts.google.com/specimen/Roboto) by Christian Robertson, [Apache License 2.0](Resources/Fonts/Roboto-LICENSE.txt).
- The Game of Life was devised by the mathematician John Horton Conway in 1970.

## License

The code is released under the [MIT License](LICENSE). The font keeps its own license.
