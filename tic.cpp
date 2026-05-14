#include <iostream>
using namespace std;

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

char currentPlayer = 'X';

// Display Board
void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << "\n";

        if (i < 2)
            cout << "---|---|---\n";
    }
    cout << "\n";
}

// Check Winner
bool checkWinner() {

    // Rows and Columns
    for (int i = 0; i < 3; i++) {

        // Rows
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return true;

        // Columns
        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return true;
    }

    // Diagonals
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return true;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return true;

    return false;
}

// Check Draw
bool checkDraw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] != 'X' &&
                board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

// Player Move
void playerMove() {
    int choice;
    int row, col;

    cout << "Player " << currentPlayer
         << ", Enter your choice (1-9): ";
    cin >> choice;

    row = (choice - 1) / 3;
    col = (choice - 1) % 3;

    // Validate Move
    if (choice < 1 || choice > 9 ||
        board[row][col] == 'X' ||
        board[row][col] == 'O') {

        cout << "Invalid Move! Try Again.\n";
        playerMove();
        return;
    }

    board[row][col] = currentPlayer;
}

// Switch Player
void switchPlayer() {
    if (currentPlayer == 'X')
        currentPlayer = 'O';
    else
        currentPlayer = 'X';
}

// Reset Board
void resetBoard() {
    char start = '1';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = start++;
        }
    }

    currentPlayer = 'X';
}

int main() {

    char replay;

    do {
        resetBoard();

        bool gameOver = false;

        cout << "\n===== TIC TAC TOE GAME =====\n";

        while (!gameOver) {

            displayBoard();

            playerMove();

            // Check Winner
            if (checkWinner()) {
                displayBoard();
                cout << "Player "
                     << currentPlayer
                     << " Wins!\n";
                gameOver = true;
            }

            // Check Draw
            else if (checkDraw()) {
                displayBoard();
                cout << "Game Draw!\n";
                gameOver = true;
            }

            else {
                switchPlayer();
            }
        }

        cout << "\nDo you want to play again? (y/n): ";
        cin >> replay;

    } while (replay == 'y' || replay == 'Y');

    cout << "\nThanks for Playing!\n";

    return 0;
}