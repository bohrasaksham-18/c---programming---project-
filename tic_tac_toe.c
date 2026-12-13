#include <stdio.h>

char board[3][3];

void initializeBoard(void) {
    char value = '1';
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            board[i][j] = value++;
        }
    }
}

void displayBoard(void) {
    int i;
    printf("\n");
    for (i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n",
               board[i][0], board[i][1], board[i][2]);
        if (i < 2)
            printf("---+---+---\n");
    }
    printf("\n");
}

int checkWin(void) {
    int i;

    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return 1;

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return 1;
    }

    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return 1;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return 1;

    return 0;
}

int checkDraw(void) {
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return 0;
        }
    }
    return 1;
}

int main(void) {
    int row, col;
    char currentPlayer = 'X';

    initializeBoard();

    printf("===== TIC TAC TOE GAME =====\n");
    printf("Player 1: X    Player 2: O\n");
    printf("Enter row and column values from 1 to 3.\n");

    while (1) {
        displayBoard();

        printf("Player %c, enter row and column (1-3): ",
               currentPlayer);

        if (scanf("%d %d", &row, &col) != 2) {
            printf("Invalid input. Please restart and enter numbers.\n");
            return 0;
        }

        row--;
        col--;

        if (row < 0 || row > 2 || col < 0 || col > 2) {
            printf("Invalid position. Try again.\n");
            continue;
        }

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            printf("Cell already occupied. Try again.\n");
            continue;
        }

        board[row][col] = currentPlayer;

        if (checkWin()) {
            displayBoard();
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

        if (checkDraw()) {
            displayBoard();
            printf("Game is a draw!\n");
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    printf("\nPress Enter to exit...");
    getchar();
    getchar();
    return 0;
}