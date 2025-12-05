#include <iostream>
using namespace std;

const int SIZE = 9;

// Function to print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    cout << "\n   ---- SUDOKU ----\n\n";
    for (int i = 0; i < SIZE; i++) {
        if (i % 3 == 0)
            cout << "-------------------------\n";

        for (int j = 0; j < SIZE; j++) {
            if (j % 3 == 0)
                cout << "| ";

            if (board[i][j] == 0)
                cout << ". ";
            else
                cout << board[i][j] << " ";
        }
        cout << "|\n";
    }
    cout << "-------------------------\n";
}

// Check if a number can be placed safely
bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {

    // Check row
    for (int x = 0; x < SIZE; x++)
        if (board[row][x] == num)
            return false;

    // Check column
    for (int x = 0; x < SIZE; x++)
        if (board[x][col] == num)
            return false;

    // Check 3x3 grid
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[startRow + i][startCol + j] == num)
                return false;

    return true;
}

int main() {
    int board[SIZE][SIZE] = {
        {5,3,0, 0,7,0, 0,0,0},
        {6,0,0, 1,9,5, 0,0,0},
        {0,9,8, 0,0,0, 0,6,0},

        {8,0,0, 0,6,0, 0,0,3},
        {4,0,0, 8,0,3, 0,0,1},
        {7,0,0, 0,2,0, 0,0,6},

        {0,6,0, 0,0,0, 2,8,0},
        {0,0,0, 4,1,9, 0,0,5},
        {0,0,0, 0,8,0, 0,7,9}  // fixed spacing
    };

    int row, col, num;

    while (true) {
        printBoard(board);

        cout << "\nEnter row (0-8), column (0-8) and number (1-9)\n";
        cout << "Enter -1 to exit.\n";

        cout << "Row: ";
        cin >> row;
        if (row == -1) break;

        cout << "Column: ";
        cin >> col;

        cout << "Number: ";
        cin >> num;

        if (row < 0 || row > 8 || col < 0 || col > 8 || num < 1 || num > 9) {
            cout << "Invalid input! Try again.\n";
            continue;
        }

        if (board[row][col] != 0) {
            cout << "Cell already filled! Try another spot.\n";
            continue;
        }

        if (isSafe(board, row, col, num)) {
            board[row][col] = num;
            cout << "Move accepted!\n";
        } else {
            cout << "Invalid move! Number cannot be placed here.\n";
        }
    }

    cout << "\nThanks for playing Sudoku!\n";
    return 0;
}
