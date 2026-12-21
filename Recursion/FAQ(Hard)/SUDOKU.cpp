#include <iostream>
#include <vector>

using namespace std;  

// Checks if placing digit 'k' at board[row][col] follows Sudoku rules  
bool isVaild(vector<vector<char>> &board, int row, int col, char k) {
    for (int i = 0; i < 9; i++) {
        // 1. Check the entire row (fixed row, scanning columns 0 to 8)
        if (board[row][i] == k) {
            return false;
        }

        // 2. Check the entire column (scanning rows 0 to 8, fixed column)
        if (board[i][col] == k) {
            return false;
        }   

        // 3. Check the 3x3 subgrid:
        //    - 3 * (row / 3) finds the starting row (0, 3, or 6) of the current 3x3 box.
        //    - 3 * (col / 3) finds the starting column (0, 3, or 6) of the current 3x3 box.
        //    - + i / 3 moves down 1 row every 3 steps (0,0,0, 1,1,1, 2,2,2).
        //    - + i % 3 moves right across columns 0, 1, 2 repeatedly (0,1,2, 0,1,2, 0,1,2).
        if (board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == k) {
            return false;
        }
    }

    return true; // Safe to place 'k'
}

// Solves the Sudoku board in-place using recursive backtracking
bool solve(vector<vector<char>> &board) {
    // Traverse every cell in the 9x9 grid
    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[0].size(); j++) {
            
            // Find the next empty cell
            if (board[i][j] == '.') {
                
                // Try placing digits '1' through '9'
                for (char k = '1'; k <= '9'; k++) {
                    if (isVaild(board, i, j, k)) {
                        board[i][j] = k; // Place digit tentatively

                        // Recursively attempt to solve the rest of the board
                        if (solve(board)) {
                            return true; // Solution found!
                        }

                        // Backtrack: reset cell if 'k' led to a dead end
                        board[i][j] = '.';
                    }
                }

                // Trigger backtracking if no digit from '1'-'9' fits here
                return false;
            }
        }
    }

    return true; // All cells filled validly 
}

// Helper function to print the 9x9 board to the console
void printBoard(const vector<vector<char>>& board) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << board[i][j] << " ";
        }
        cout << "\n";
    }
}

// Wrapper function to start the solver
void solveSudoku(vector<vector<char>> &board) {
    solve(board);
}

int main() {
    // Initialize the 9x9 Sudoku puzzle ('.' represents empty cells)
    vector<vector<char>> board = {
        {'5', '3', '.', '.', '7', '.', '.', '.', '.'},
        {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
        {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
        {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
        {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
        {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
        {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
        {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
        {'.', '.', '.', '.', '8', '.', '.', '7', '9'}
    };

    // Solve the Sudoku puzzle
    solveSudoku(board);

    // Display the solved board
    printBoard(board);

    return 0;
}
