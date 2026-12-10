# Nokia Snake

A terminal-based Snake game inspired by the classic Nokia 3310 game. Guide the snake around the board, eat food to grow and earn points, and avoid walls, your body, and obstacles. Player usernames, scores, and levels are saved between sessions.

The project demonstrates introductory C++ concepts: arrays, structs, functions, recursion, pointers, references, loops, and file handling.

## Features

- Nokia-style terminal board (20 × 15) with menus and classic Snake visuals.
- Player usernames with personal best score and highest level.
- Classic Snake gameplay: eat `*` food, grow, and score points.
- Level progression every 50 points; higher levels move faster.
- Obstacles (`#`) appear as levels increase.
- Leaderboard of top players (name, score, level).
- Pause (`P`) and quit to menu (`X`).
- Persistent records stored in `players.txt`.

## Controls

| Key | Action |
|-----|--------|
| W / ↑ | Up |
| S / ↓ | Down |
| A / ← | Left |
| D / → | Right |
| P | Pause |
| X | Quit current game |

Arrow keys work on Windows builds.

## Requirements

- A C++ compiler with C++17 support (`g++` recommended).
- An interactive terminal for keyboard input.
- `make` is optional (macOS/Linux).

## Build and Run

### macOS or Linux

```sh
make
./snake
```

Or:

```sh
g++ -std=c++17 -o snake snake.cpp
./snake
```

### Windows (MinGW)

```sh
g++ -std=c++17 -o snake.exe snake.cpp
.\snake.exe
```

## How to Play

1. Choose **Play** and enter a username (letters, numbers, underscore).
2. Steer the snake and eat food (`*`) for +10 points.
3. Every 50 points you advance a level; speed rises and obstacles (`#`) are added.
4. Hitting a wall, yourself, or an obstacle ends the game.
5. Your best score and highest level are saved automatically (unless you quit with **X**).

Menu options: **Play**, **How to Play**, **Leaderboard**, **Concepts Demo**, **Exit**.

## Saved Data

Player records are stored in `players.txt` as:

```text
Name Score HighestLevel
```

Example:

```text
Ali 120 3
Sara 80 2
```

The older single-value `highscore.txt` is no longer used.

## Project Files

- `snake.cpp` — game implementation
- `makefile` — build / run / clean targets
- `players.txt` — created automatically when scores are saved

## Clean

```sh
make clean
```
