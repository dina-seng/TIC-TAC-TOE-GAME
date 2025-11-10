#include <stdbool.h>
#include <stdio.h>

#define size 5
#define WIN_COUNT 4

#define PLAYER_1_SYMBOL 'X'
#define PLAYER_2_SYMBOL 'O'
#define EMPTY_CELL '-'

char board[size][size];

void initBoard(char board[size][size]) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            board[i][j] = EMPTY_CELL;
}


void displayBoard(char board[size][size]) {
    printf("\n  ");
    for (int j = 0; j < size; j++)
        printf(" %d", j);
    printf("\n");

    for (int i = 0; i < size; i++) {
        printf("%d ", i);
        for (int j = 0; j < size; j++) {
            printf(" %c", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(int row, int col, char board[size][size]) {
    if (row < 0 || row >= size || col < 0 || col >= size) {
        printf("Error: Coordinates out of bounds (0-4).\n");
        return false;
    }
    if (board[row][col] != EMPTY_CELL) {
        printf("Error: Cell already occupied.\n");
        return false;
    }
    return true;
}


void makeMove(int row, int col, bool isPlayer1, char board[size][size]) {
    board[row][col] = isPlayer1 ? PLAYER_1_SYMBOL : PLAYER_2_SYMBOL;
}

bool switchPlayer(bool currentPlayer) {
    return !currentPlayer;
}

bool checkWin(char board[size][size], char symbol) {
    int i, j, k;

    for (i = 0; i < size; i++) {
        for (j = 0; j <= size - WIN_COUNT; j++) {
            bool win = true;
            for (k = 0; k < WIN_COUNT; k++) {
                if (board[i][j + k] != symbol) {
                    win = false;
                    break;
                }
            }
            if (win) return true;
        }
    }


    for (i = 0; i <= size - WIN_COUNT; i++) {
        for (j = 0; j < size; j++) {
            bool win = true;
            for (k = 0; k < WIN_COUNT; k++) {
                if (board[i + k][j] != symbol) {
                    win = false;
                    break;
                }
            }
            if (win) return true;
        }
    }
    for (i = 0; i <= size - WIN_COUNT; i++) {
        for (j = 0; j <= size - WIN_COUNT; j++) {
            bool win = true;
            for (k = 0; k < WIN_COUNT; k++) {
                if (board[i + k][j + k] != symbol) {
                    win = false;
                    break;
                }
            }
            if (win) return true;
        }
    }

    for (i = WIN_COUNT - 1; i < size; i++) {
        for (j = 0; j <= size - WIN_COUNT; j++) {
            bool win = true;
            for (k = 0; k < WIN_COUNT; k++) {
                if (board[i - k][j + k] != symbol) {
                    win = false;
                    break;
                }
            }
            if (win) return true;
        }
    }

    return false;
}

bool isDraw(char board[size][size]) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            if (board[i][j] == EMPTY_CELL)
                return false;
    return true;
}


void startGame() {
    initBoard(board);
    bool isPlayer1Turn = true;
    int row, col;
    char currentPlayerSymbol;
    bool gameOver = false;

    printf("Welcome to 5x5 Tic Tac Toe!\n");
    printf("Player 1: %c | Player 2: %c\n", PLAYER_1_SYMBOL, PLAYER_2_SYMBOL);

    while (!gameOver) {
        displayBoard(board);
        currentPlayerSymbol = isPlayer1Turn ? PLAYER_1_SYMBOL : PLAYER_2_SYMBOL;
        printf("Player %d (%c), enter your move (row column): ",
               isPlayer1Turn ? 1 : 2, currentPlayerSymbol);

        while (scanf("%d %d", &row, &col) != 2 || !isValidMove(row, col, board)) {
            while (getchar() != '\n'); 
            printf("Invalid input. Try again (row column 0-4): ");
        }

        makeMove(row, col, isPlayer1Turn, board);

        if (checkWin(board, currentPlayerSymbol)) {
            displayBoard(board);
            printf(" Congratulations! Player %d (%c) wins!\n", isPlayer1Turn ? 1 : 2, currentPlayerSymbol);
            gameOver = true;
        } else if (isDraw(board)) {
            displayBoard(board);
            printf(" It's a draw! No more moves left.\n");
            gameOver = true;
        } else {
            isPlayer1Turn = switchPlayer(isPlayer1Turn);
        }
    }

    printf("Game Over. Thanks for playing!\n");
}

int main() {
    startGame();
    return 0;
}
