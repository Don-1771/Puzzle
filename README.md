# 15 Puzzle (Sliding Tile Game in C++)

## Project Overview

This project is a console-based implementation of the classic 15-puzzle (sliding tile puzzle) written in C++.

The goal of the game is to arrange numbered tiles in ascending order by sliding them into the empty space.

This project was created for educational purposes to practice:
- Object-oriented programming
- Grid-based logic
- Operator overloading
- Input handling
- Randomization
- Game state validation

---

## Game Rules

- The board is a 4×4 grid containing tiles numbered 1 to 15 and one empty space
- The player can move tiles into the empty space using directional input
- Valid moves:
  - `w` — move up
  - `s` — move down
  - `a` — move left
  - `d` — move right
- The goal is to restore the correct order:

---

## Features

- Fully playable sliding puzzle in console
- Random board shuffling at startup
- Movement system based on empty tile position
- Win condition detection
- Operator overloading for clean output formatting
- Structured object-oriented design

---

## Architecture

### Direction
Handles user input and movement commands:
- Maps input characters (`w`, `a`, `s`, `d`, `q`) to movement directions
- Supports random direction generation
- Overloaded input/output operators

---

### Tile
Represents a single cell on the board:
- Stores tile number (0 represents empty space)
- Supports formatted console output

---

### Point
Represents coordinates on the board:
- Stores X and Y position
- Handles movement logic relative to directions

---

### Board
Core game class:
- 4×4 grid of `Tile`
- Tracks empty tile position
- Handles tile movement
- Checks win condition
- Displays current state

---

## Game Flow

1. Board is initialized in a solved state
2. Tiles are shuffled using random moves
3. Player controls the empty space using WASD keys
4. After each move, board state is displayed
5. Game ends when tiles are arranged in correct order

---

## Controls

| Key | Action |
|-----|--------|
| W   | Move up |
| S   | Move down |
| A   | Move left |
| D   | Move right |
| Q   | Exit game |

---

## Build and Run

### Requirements
- C++20 or higher (uses `<format>`)
- Modern compiler (GCC, Clang, MSVC)

### Compilation
```bash
g++ main.cpp -std=c++20 -o puzzle
