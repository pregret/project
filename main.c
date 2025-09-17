#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Function to choose a random word from the list
const char* choose_word() {
    // Array of words for the game
    const char* words[] = {
        "programming",
        "computer",
        "keyboard",
        "developer",
        "variable",
        "algorithm",
        "function",
        "database",
        "internet",
        "terminal",
        "repository"
    };
    int num_words = sizeof(words) / sizeof(words[0]);

    // Seed the random number generator
    srand(time(NULL));

    // Choose a random word
    return words[rand() % num_words];
}

// Function to draw the hangman based on the number of incorrect guesses
void draw_hangman(int incorrect_guesses) {
    printf("\n");
    printf("   +---+\n");
    printf("   |   |\n");
    printf("   %c   |\n", (incorrect_guesses > 0) ? 'O' : ' ');
    printf("  %c%c%c  |\n", (incorrect_guesses > 2) ? '/' : ' ', (incorrect_guesses > 1) ? '|' : ' ', (incorrect_guesses > 3) ? '\\' : ' ');
    printf("   %c   |\n", (incorrect_guesses > 1) ? '|' : ' ');
    printf("  %c %c  |\n", (incorrect_guesses > 4) ? '/' : ' ', (incorrect_guesses > 5) ? '\\' : ' ');
    printf("       |\n");
    printf("=========\n");
}

int main() {
    const char* secret_word = choose_word();
    int word_length = strlen(secret_word);

    // Create a buffer for the guessed word, initialized with underscores
    char guessed_word[word_length + 1];
    for (int i = 0; i < word_length; ++i) {
        guessed_word[i] = '_';
    }
    guessed_word[word_length] = '\0';

    int incorrect_guesses = 0;
    int max_guesses = 6;
    int letters_left = word_length;

    char guess;
    int found;

    printf("Welcome to Hangman!\n");

    while (incorrect_guesses < max_guesses && letters_left > 0) {
        draw_hangman(incorrect_guesses);
        printf("\nWord: %s\n", guessed_word);
        printf("Incorrect guesses: %d/%d\n", incorrect_guesses, max_guesses);
        printf("Guess a letter: ");
        scanf(" %c", &guess);
        guess = tolower(guess);

        found = 0;
        for (int i = 0; i < word_length; ++i) {
            if (secret_word[i] == guess && guessed_word[i] == '_') {
                guessed_word[i] = guess;
                letters_left--;
                found = 1;
            }
        }

        if (!found) {
            incorrect_guesses++;
            printf("Incorrect guess!\n");
        } else {
            printf("Correct guess!\n");
        }
    }

    if (letters_left == 0) {
        printf("\nCongratulations! You guessed the word: %s\n", secret_word);
    } else {
        draw_hangman(incorrect_guesses);
        printf("\nGame Over! The word was: %s\n", secret_word);
    }

    return 0;
}
