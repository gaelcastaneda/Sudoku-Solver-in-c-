# Sudoku Game and Generator in C++

Interactive Sudoku game developed in C++ with a graphical interface using `graphics.h`. The program automatically generates a valid Sudoku board, removes numbers to create a playable puzzle, and allows the user to solve it using mouse and keyboard input.

## Features

* Generates a complete valid 9x9 Sudoku board.
* Creates a playable puzzle by removing numbers from the completed board.
* Uses recursive backtracking to fill the board.
* Validates each move according to Sudoku rules.
* Graphical user interface built with `graphics.h`.
* Mouse-based cell selection.
* Keyboard input for entering numbers from 1 to 9.
* Visual feedback for invalid moves.
* Custom loading screen with animated progress bar.

## Technologies Used

* C++
* Recursion
* Backtracking Algorithm
* Matrix Manipulation
* Event Handling (Mouse and Keyboard)
* `graphics.h`

## Core Algorithms

### Sudoku Validation

Checks whether a number can be placed in a specific position by verifying:

* Row constraints
* Column constraints
* 3x3 subgrid constraints

### Recursive Board Generation

Uses a backtracking algorithm to generate a complete and valid Sudoku solution.

### Puzzle Creation

Randomly removes numbers from the solved board while preserving a playable configuration.

## User Interaction

* Click on any empty cell to select it.
* Press a number from 1 to 9 to attempt a move.
* Invalid moves are rejected and an error message is displayed.
* Press `Esc` to exit the game.

## What I Learned

* Recursive problem solving
* Backtracking techniques
* Matrix operations
* Graphical programming in C++
* Mouse and keyboard event handling
* Game logic and validation

## Academic Context

This project was developed as a final academic project for the Computer Systems Engineering program at ESCOM - Instituto Politécnico Nacional.

## Author

Gael Ignacio Castañeda Noguerón
