#include <bits/stdc++.h>
using namespace std;

// Recursive backtracking function to place queens column by column   
void back_track(int cols, vector<string> &board, vector<vector<string>> &ans,    
                vector<bool> &col, vector<bool> &lower_diagonal, vector<bool> &upper_diagonal, int n) {
      
    // BASE CASE: If we have successfully placed queens in all 'n' columns (0 to n-1)
    if (cols == n) {
        ans.push_back(board); // Save the current valid board configuration
        return;               // Backtrack to find other possible solutions
    }
     
    // Try placing a queen in every 'row' of the current column ('cols')   
    for (int row = 0; row < n; row++) {
        
        // SAFETY CHECK (O(1) time): Ensure no other queen can attack cell (row, cols)
        // 1. !col[row]                        -> No queen in the same horizontal row to the left
        // 2. !lower_diagonal[cols + row]      -> No queen on the bottom-left (/) diagonal
        // 3. !upper_diagonal[n - 1 + cols - row] -> No queen on the top-left (\) diagonal
        if (!col[row] && !lower_diagonal[cols + row] && !upper_diagonal[n - 1 + cols - row]) {
            
            // STEP 1: PLACE THE QUEEN & MARK ATTACK PATHS
            board[row][cols] = 'Q';
            col[row] = true;
            lower_diagonal[cols + row] = true;
            upper_diagonal[n - 1 + cols - row] = true;

            // STEP 2: RECURSE to place a queen in the next column (cols + 1)
            back_track(cols + 1, board, ans, col, lower_diagonal, upper_diagonal, n);

            // STEP 3: BACKTRACK (Undo the move)
            // Remove the queen and unmark paths so we can test the next 'row' in the loop
            board[row][cols] = '.';
            col[row] = false;
            lower_diagonal[cols + row] = false;
            upper_diagonal[n - 1 + cols - row] = false;
        }
    }
}

// Helper function to initialize data structures and start the solver
vector<vector<string>> N_Queens(int n) {
    vector<vector<string>> ans;              // Stores all valid board solutions
    vector<string> board(n, string(n, '.')); // Create an n x n board filled with '.' (empty cells)

    // Hashing arrays to track attacked lines in O(1) time instead of scanning the board repeatedly
    vector<bool> col(n, false);                  // Tracks occupied rows (size: n)
    vector<bool> lower_diagonal(2 * n - 1, false); // Tracks '/' diagonals (size: 2n - 1)
    vector<bool> upper_diagonal(2 * n - 1, false); // Tracks '\' diagonals (size: 2n - 1)

    // Start placing queens from column 0
    back_track(0, board, ans, col, lower_diagonal, upper_diagonal, n);

    return ans;
}

int main() {
    int n = 4; // Solve for a 4x4 chessboard
    vector<vector<string>> x = N_Queens(n);

    // Print all valid board solutions
    for (auto i : x) {
        cout << "outcomes: " << endl;
        for (auto j : i) {
            cout << j << endl; // Print each row of the board
        }
        cout << endl; // Blank line between different solutions
    }
    return 0;
}


// the time complexiyt of the code is O(N!)
// thw sapce complexity of the code is O(n^2)
