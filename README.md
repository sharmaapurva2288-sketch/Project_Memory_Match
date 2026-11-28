# Pairadox: Memory Match

A console-based Memory Match game written in C for the FOCP-I (C Programming) mini project.

## Team: Pairadox

| Name | GitHub Profile |
|------|----------------|
| Apurva Sharma | https://github.com/sharmaapurva2288-sketch |
| Riya Narang | https://github.com/riyanarang1207 |
| Himanshi Yadav | https://github.com/himansshhhiiii |
| Tanishka Chauhan | https://github.com/Taaniishkaaa |

## Description

Memory Match is a number-pair matching game. Sixteen cards are placed face down on a 4x4 grid, hiding 8 pairs of numbers (1 to 8) in random positions. Each turn the player picks two positions to flip. If the numbers match, the pair stays revealed. If not, the cards are hidden again and the player has to remember where they were. The goal is to find all 8 pairs in the fewest moves.

## Features

- Menu-driven interface: Play, Instructions, Quit
- 4x4 grid with 8 pairs, shuffled randomly every game (Fisher-Yates shuffle)
- Two card selections per turn, with matching and non-matching detection
- Move counter and a final rating based on the number of moves
- Input validation: rejects letters, positions outside 1-16, already matched cards, and picking the same card twice in one turn
- Type `q` or `Q` to quit, during a game or at the main menu
- "Play again?" prompt after each completed game
- Code organised into user-defined functions

## How to Compile and Run

Requires a C compiler such as GCC.

```
gcc -Wall memory_match.c -o memory_match
```

Run it:

- Windows: `.\memory_match.exe`
- Linux / macOS: `./memory_match`

The program compiles with no warnings under `-Wall`.

## How to Play

1. Choose **1** from the main menu to start.
2. The board shows each hidden card as its position number (1-16).
3. Enter a position to flip the first card, then another to flip the second.
4. If the two numbers match, they stay revealed. If not, remember them, press a letter and Enter, and the screen clears.
5. Keep going until all 8 pairs are found. Your total moves and rating are shown at the end.
6. Type `q` at any prompt to quit.

## C Concepts Used

- 2D arrays (`board` and `matched`)
- Functions (`initBoard`, `displayBoard`, `getPosition`, `allMatched`, `showMenu`, `showInstructions`, `playGame`, `askPlayAgain`)
- Nested loops and searching (checking whether every cell is matched)
- Random number generation (`rand()`, `srand()`, `time()`)
- Conditional statements and input validation

## Project Structure

```
Project_Memory_Match/
├── README.md
├── memory_match.c
├── screenshots/
│   ├── menu.png
│   ├── instructions.png
│   ├── gameplay_no_match.png
│   └── gameplay_match.png
└── docs/
    └── <Project Documentation Template>
```

## Screenshots

Screenshots of the main menu, the instructions screen and gameplay (a non-matching turn and a matching turn) are in the `screenshots/` folder.
