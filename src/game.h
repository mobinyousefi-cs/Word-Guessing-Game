/*
 * Project: Word Guessing Game in C
 * File: game.h
 * Author: Mobin Yousefi
 * GitHub: https://github.com/mobinyousefi-cs
 * License: MIT
 *
 * Description:
 *   Public API for the game logic. Defines the GameState structure
 *   and function prototypes for initializing and updating the game.
 */

#ifndef GAME_H
#define GAME_H

#include <stddef.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 32
#define MAX_WRONG_ATTEMPTS 6

typedef struct
{
    const char *secret_word;                 /* Pointer to the word being guessed */
    char masked_word[MAX_WORD_LENGTH];       /* Underscores and revealed letters */
    int remaining_attempts;                  /* Wrong attempts left */
    char used_letters[26];                   /* Alphabet letters already guessed */
    size_t used_count;                       /* Number of used letters */
    bool game_over;                          /* True if the round has ended */
    bool won;                                /* True if the player has won */
} GameState;

/*
 * Initialize the game state for a new round.
 * Returns true on success, false if the word is invalid or too long.
 */
bool game_init(GameState *state, const char *word);

/*
 * Process a letter guess. Returns true if the letter is in the word,
 * false otherwise. Updates the game state (remaining attempts, masked
 * word, and win/loss conditions).
 */
bool game_guess_letter(GameState *state, char letter);

/*
 * Process a full-word guess. Returns true if the guess matches the
 * secret word, false otherwise. On a wrong guess, remaining attempts
 * are decreased.
 */
bool game_guess_word(GameState *state, const char *guess);

/*
 * Check whether a character is a valid alphabetic letter.
 */
bool game_is_valid_letter(char c);

/*
 * Check whether the given letter has already been tried.
 */
bool game_has_been_tried(const GameState *state, char letter);

/*
 * Print the current game state to stdout: masked word, remaining
 * attempts, and list of used letters.
 */
void game_print_state(const GameState *state);

#endif /* GAME_H */
