# Nokia 3310 Snake

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Build tools](https://img.shields.io/badge/build-g%2B%2B%20%2B%20Make-blue?logo=gnu)](https://www.gnu.org/software/make/)
[![Platforms](https://img.shields.io/badge/platform-macOS%20%7C%20Linux%20%7C%20Windows-lightgrey)](#requirements)
[![Game type](https://img.shields.io/badge/type-terminal%20game-2ea44f)](#gameplay)
[![Course](https://img.shields.io/badge/course-CS--101-orange)](#project-concepts)

A classic Snake game for the terminal, built as a CS-101 semester project. Guide the snake around a 20 × 15 board, collect food, avoid collisions, and try to beat the saved high scores.

## Features

- **Classic Snake gameplay** with a growing snake and keyboard controls.
- **Player profiles** that save each player's best score and highest level.
- **Progressive difficulty:** levels advance every 50 points, the snake speeds up, and obstacles are added.
- **Leaderboard** showing the top 10 saved players and the overall highest score.
- **Game screens:** title menu, instructions, leaderboard, concepts demo, and game-over screen.
- **Cross-platform input:** WASD on all supported builds; arrow keys are also supported on Windows.
- **Persistent data** stored in `players.txt` in the current working directory.

## Requirements

- A C++ compiler with C++17 support. `g++` is used by the included Makefile.
- An interactive terminal that accepts keyboard input.
- `make` for the Makefile commands on macOS or Linux.

On macOS and Linux, launch the game from Terminal so it can read key presses. Windows builds can be compiled with MinGW-w64 or another compiler that supports the Windows console APIs used by the game.

## Build and run

### macOS or Linux

From the project directory:

```sh
make
./snake
```

The Makefile also provides a combined run command:

```sh
make run
```

To compile without `make`:

```sh
g++ -std=c++17 -o snake snake.cpp
./snake
```

### Windows with MinGW

From Command Prompt or PowerShell:

```powershell
g++ -std=c++17 -o snake.exe snake.cpp
.\snake.exe
```

## Controls

| Key | Action |
| --- | --- |
| `W` / `A` / `S` / `D` | Move up / left / down / right |
| Arrow keys | Move (Windows builds) |
| `P` | Pause; press a key to resume |
| `X` | Quit the current game without saving that run's score |

## Gameplay

1. Select **Play** from the menu and enter a username using letters, numbers, or underscores.
2. Move the snake to collect `*` food. Each food adds 10 points and one body segment.
3. Every 50 points advances the level. Higher levels increase the game speed and add obstacles (`#`), up to 12.
4. Avoid the board edges, the snake's body, and obstacles. A collision ends the game.
5. After a loss, the game displays the current score, personal best, and overall top score. Press any key to return to the menu.
6. Scores are saved after a loss. Using `X` exits the run without saving its score.

### Board symbols

| Symbol | Meaning |
| --- | --- |
| `O` | Snake's head |
| `o` | Snake's body |
| `*` | Food |
| `#` | Obstacle |

## Saved player data

Player records are read from and written to `players.txt`. Each line contains a username, high score, and highest level, separated by spaces:

```text
Name Score HighestLevel
```

For example:

```text
Hamza 120 3
Abdullah 40 1
```

The file is created when a game result is saved. The older `highscore.txt` file is not used by the current game.

## Project concepts

The project demonstrates:

- Fixed-size one-dimensional and two-dimensional arrays
- Structs and enums
- Functions, parameters, and return values
- Pointers and references, including pass-by-value and pass-by-reference
- Recursion for snake-segment output and finding the highest score
- Loops, conditionals, and `switch` statements
- File input/output for persistent player records
- Randomized food and obstacle placement

## Project files

| File | Purpose |
| --- | --- |
| `snake.cpp` | Game implementation |
| `makefile` | Build, run, and clean targets |
| `players.txt` | Saved player records; created when a result is saved |
| `text.txt` | Feature and programming-concept summary |

## Clean build output

Remove the compiled executable with:

```sh
make clean
```
