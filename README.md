# Word Guessing Game in C

A simple yet robust terminal-based **Word Guessing Game** written in ANSI C. The player must guess a hidden word within a limited number of attempts using single-letter or full-word guesses. The project emphasizes **string manipulation**, **control structures**, and **modular design**.

---

## Features

* Random word selection from a built-in dictionary
* Letter-by-letter guessing with repeated-guess detection
* Optional full-word guess at any time
* Limited number of wrong attempts (configurable)
* Clear game status display after each turn
* Simple, portable ANSI C (C11) codebase
* Modular structure suitable for teaching and extension

---

## Project Structure

```text
word-guessing-game-c/
├─ src/
│  ├─ main.c          # Entry point, menu, and game loop orchestration
│  ├─ game.c          # Core game logic (state updates, validation)
│  ├─ game.h          # Game state structures and function prototypes
│  ├─ word_list.c     # Built-in word dictionary and random selection
│  ├─ word_list.h     # Word list API
│  ├─ io_utils.c      # Input/output helpers and UI messages
│  └─ io_utils.h      # I/O utility function prototypes
├─ Makefile           # Build configuration
└─ README.md          # Project documentation (this file)
```

---

## Build Instructions

### Prerequisites

* C compiler supporting C11 (e.g., `gcc`, `clang`, or MSVC)
* `make` (recommended on Linux/macOS; on Windows, use MinGW/MSYS or WSL)

### Build (Linux/macOS/WSL)

```bash
make
```

This will produce an executable named `word_guess` in the project root.

### Build (Windows with MinGW)

```bash
mingw32-make
```

Or, if `make` is aliased:

```bash
make
```

Then run:

```bash
word_guess.exe
```

---

## Run Instructions

After a successful build:

```bash
./word_guess
```

On Windows (CMD/PowerShell):

```bash
word_guess.exe
```

---

## Gameplay Overview

1. On startup, a menu is displayed:

   * **1** – Start a new game
   * **2** – View instructions
   * **0** – Exit
2. When a game starts:

   * A random word is chosen from the internal dictionary.
   * The word is displayed as underscores (one per letter).
   * You have a fixed number of wrong attempts (e.g., 6).
3. On each turn, you can:

   * **Guess a letter** (e.g., `a`) and see if it appears in the word.
   * **Guess the full word** at once.
4. The game ends when:

   * All letters are revealed (**you win**), or
   * You exceed the maximum allowed wrong attempts (**you lose**).

The game will then ask if you want to play another round.

---

## Implementation Details

### Core Concepts

* **Game state** is encapsulated in a `GameState` struct (`game.h`):

  * `secret_word` – The current hidden word (pointer into the dictionary)
  * `masked_word[]` – The visible representation with underscores
  * `remaining_attempts` – How many mistakes are allowed
  * `used_letters[]` – Letters guessed so far to avoid repetition
  * `used_count` – Number of used letters
  * `game_over`, `won` – Status flags

* **Game loop** (`main.c`):

  * Initializes `GameState` using a random word from `word_list.c`.
  * Repeatedly prints the current state and prompts for player action.
  * Delegates logic to `game.c` (letter/word guessing, win/loss checks).

* **Randomness** (`word_list.c` / `main.c`):

  * Uses `rand()` seeded with `time(NULL)` once at program start.
  * Selects a random index in the dictionary.

* **Input handling** (`io_utils.c`):

  * Reads whole lines using `fgets` for safety.
  * Normalizes letters to lowercase.
  * Rejects invalid or empty inputs.

---

## Extending the Project

Some ideas for future improvements:

* Add difficulty levels (easy/medium/hard word sets)
* Add scoring based on attempts and word length
* Persist high scores to a file
* Allow loading custom word lists from a text file
* Add rudimentary ASCII-art hangman display

---

## Author

* **Author:** Mobin Yousefi
* **GitHub:** [https://github.com/mobinyousefi-cs](https://github.com/mobinyousefi-cs)

---

## License

This project is released under the **MIT License**. Feel free to use, modify, and distribute it for personal or educational purposes.
