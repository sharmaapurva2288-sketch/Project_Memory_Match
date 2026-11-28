#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define TOTAL (ROWS * COLS)

int board[ROWS][COLS];   // the hidden numbers
int matched[ROWS][COLS]; // 1 = pair already found

// Throw away anything left on the input line (used after bad input)
void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Fill the board with pairs (1..8) and shuffle them randomly
void initBoard() {
    int values[TOTAL];
    int i, j, k = 0;

    for (i = 1; i <= TOTAL / 2; i++) {
        values[k++] = i;
        values[k++] = i;
    }

    // Fisher-Yates shuffle
    for (i = TOTAL - 1; i > 0; i--) {
        j = rand() % (i + 1);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    k = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = values[k++];
            matched[i][j] = 0;
        }
    }
}

// Show the grid. pos1 and pos2 are positions (1-16) flipped this turn (0 = none)
void displayBoard(int pos1, int pos2) {
    int i, j;
    printf("\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int pos = i * COLS + j + 1;
            if (matched[i][j] || pos == pos1 || pos == pos2)
                printf("[ %d]", board[i][j]);
            else
                printf("[%2d]", pos);   // hidden: show position number
            printf(" ");
        }
        printf("\n");
    }
    printf("\n");
}

// Ask the player for a valid position (1-16) that is not already matched.
// Returns -1 if the player types q (quit the current game).
int getPosition(const char *prompt, int avoid) {
    int pos;
    char line[64];
    char first;
    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL)
            return -1;   // input closed, treat as quit
        if (sscanf(line, " %c", &first) == 1 && (first == 'q' || first == 'Q'))
            return -1;   // player wants to quit
        if (sscanf(line, "%d", &pos) != 1) {
            printf("Please enter a number (or q to quit).\n");
            continue;
        }
        if (pos < 1 || pos > TOTAL) {
            printf("Position must be between 1 and %d.\n", TOTAL);
        } else if (matched[(pos - 1) / COLS][(pos - 1) % COLS]) {
            printf("That pair is already found. Choose another.\n");
        } else if (pos == avoid) {
            printf("You already picked that one. Choose a different position.\n");
        } else {
            return pos;
        }
    }
}

// Search the board: are all cells matched?
int allMatched() {
    int i, j;
    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            if (!matched[i][j])
                return 0;
    return 1;
}

// Print blank lines so the player has to remember the numbers
void hideScreen() {
    int i;
    for (i = 0; i < 30; i++)
        printf("\n");
}

// Main menu: returns the player's choice (1-3)
int showMenu() {
    int choice;
    char line[64];
    char first;
    while (1) {
        printf("\n=== MEMORY MATCH ===\n");
        printf("1. Play\n");
        printf("2. Instructions\n");
        printf("3. Quit (or type Q)\n");
        printf("Enter your choice (1-3): ");
        if (fgets(line, sizeof(line), stdin) == NULL)
            return 3;   // input closed, quit
        if (sscanf(line, " %c", &first) == 1 && (first == 'q' || first == 'Q'))
            return 3;   // q or Q also quits
        if (sscanf(line, "%d", &choice) != 1) {
            printf("Please enter 1, 2, 3 or Q.\n");
            continue;
        }
        if (choice >= 1 && choice <= 3)
            return choice;
        printf("Invalid choice. Please pick 1, 2, 3 or Q.\n");
    }
}

// Explain how to play
void showInstructions() {
    printf("\n--- HOW TO PLAY ---\n");
    printf("1. There are %d cards face down, forming %d hidden pairs (numbers 1 to %d).\n",
           TOTAL, TOTAL / 2, TOTAL / 2);
    printf("2. Each card is shown by its position number (1-%d).\n", TOTAL);
    printf("3. Each turn, pick two positions to flip two cards.\n");
    printf("4. If the numbers match, that pair stays open.\n");
    printf("5. If they don't match, they hide again - so remember them!\n");
    printf("6. Find all pairs in as few moves as you can.\n");
    printf("7. Type q (or Q) at any prompt to quit - during a game or at the main menu.\n");
    printf("-------------------\n");
}

// Play one full game. Returns 1 if finished, 0 if the player quit midway.
int playGame() {
    int moves = 0, pairsFound = 0;
    int p1, p2, r1, c1, r2, c2;
    char dummy;

    initBoard();

    printf("\nFind all %d pairs in the fewest moves.\n", TOTAL / 2);
    printf("Enter the position number (1-%d) to flip a card, or q to quit.\n", TOTAL);

    while (!allMatched()) {
        displayBoard(0, 0);

        p1 = getPosition("Pick first position (q to quit): ", 0);
        if (p1 == -1) {
            printf("\nYou quit the game. Returning to the main menu.\n");
            return 0;
        }
        displayBoard(p1, 0);
        p2 = getPosition("Pick second position (q to quit): ", p1);
        if (p2 == -1) {
            printf("\nYou quit the game. Returning to the main menu.\n");
            return 0;
        }

        r1 = (p1 - 1) / COLS;  c1 = (p1 - 1) % COLS;
        r2 = (p2 - 1) / COLS;  c2 = (p2 - 1) % COLS;

        moves++;
        displayBoard(p1, p2);

        if (board[r1][c1] == board[r2][c2]) {
            printf("It's a match!\n");
            matched[r1][c1] = 1;
            matched[r2][c2] = 1;
            pairsFound++;
        } else {
            printf("No match. Remember those numbers!\n");
            printf("Type any letter and press Enter to continue: ");
            scanf(" %c", &dummy);
            clearInput();
            hideScreen();
        }
    }

    displayBoard(0, 0);
    printf("Congratulations! You found all %d pairs.\n", pairsFound);
    printf("Total moves: %d\n", moves);

    if (moves <= 10)
        printf("Rating: Excellent memory!\n");
    else if (moves <= 16)
        printf("Rating: Good job!\n");
    else
        printf("Rating: Keep practising!\n");

    return 1;
}

// Ask "Play again? (y/n)" until the player gives a valid answer
int askPlayAgain() {
    char answer;
    while (1) {
        printf("\nPlay again? (y/n): ");
        if (scanf(" %c", &answer) != 1) {
            return 0;   // input closed, stop
        }
        clearInput();
        if (answer == 'y' || answer == 'Y')
            return 1;
        if (answer == 'n' || answer == 'N')
            return 0;
        printf("Please type y or n.\n");
    }
}

int main() {
    int choice;

    srand((unsigned) time(NULL));

    while (1) {
        choice = showMenu();

        if (choice == 1) {
            // If the player quits midway, skip "play again" and go to the menu
            while (playGame() && askPlayAgain());
            // 'n' (or quitting) returns to the main menu
        } else if (choice == 2) {
            showInstructions();
        } else {
            printf("\nThanks for playing. Goodbye!\n");
            break;
        }
    }

    return 0;
}
