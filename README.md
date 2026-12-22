# Conway's Game of Life Simulator

A terminal-based Conway's Game of Life simulator implemented in C.

## Overview

The program reads an initial cell pattern from `seed.txt`, dynamically allocates two-dimensional grids, counts the eight surrounding neighbours of each cell, and calculates successive generations using double buffering.

## Features

- Dynamic memory allocation for two-dimensional grids
- Reads the initial pattern from a text file
- Counts live neighbours around each cell
- Applies Conway's Game of Life rules
- Uses two grids and swaps their cell pointers between generations
- Displays each generation in the terminal
- Releases allocated memory before exiting

## Game Rules

1. A live cell with fewer than two live neighbours dies.
2. A live cell with two or three live neighbours survives.
3. A live cell with more than three live neighbours dies.
4. A dead cell with exactly three live neighbours becomes alive.

## Project Files

- `game_of_life.c` — C source code
- `seed.txt` — initial grid dimensions and cell values
- `sample_output.txt` — sample run for four generations
- `Conway_Game_of_Life_Report.docx` — project report and flowchart

## Requirements

- GCC compiler
- C99-compatible compiler
- Terminal or command prompt

## Compile

```bash
gcc -std=c99 -Wall -Wextra game_of_life.c -o game_of_life
```

## Run

On Linux or macOS:

```bash
./game_of_life
```

On Windows:

```bash
game_of_life.exe
```

Run the executable from the directory containing `seed.txt`. When prompted, enter the number of generations to simulate.

## Input Format

The first line of `seed.txt` contains the number of rows and columns. The following values represent the grid:

- `0` = dead cell
- `1` = living cell

Example:

```text
5 5
0 0 0 0 0
0 0 1 0 0
0 0 0 1 0
0 1 1 1 0
0 0 0 0 0
```

## Concepts Demonstrated

C structures, functions, pointers, loops, conditional statements, dynamic memory allocation, two-dimensional arrays, and file handling.

## License

No license has been specified. Add a license if you want to define how others may use, modify, and distribute this project.
