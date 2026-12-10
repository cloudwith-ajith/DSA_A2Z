//• The Goal. Given a 2D grid of characters (board) and a target string (word), check if word can be formed by connecting adjacent letters.
//• Valid Moves. You can only move horizontally (left, right) or vertically (up, down). Diagonal moves are not allowed.
//• The Restriction. You cannot use the same grid cell more than once in a single path.
//• Core Approach (DFS + Backtracking). Since the word can start anywhere, we scan the grid for the first letter. Whenever we find a match, we launch a Depth-First Search (DFS) to explore all four directions. If a path hits a dead end, we backtrack (undo our step) so other paths can still use those cells.




#include <bits/stdc++.h>
using namespace std;

/**
 * Helper function to explore the grid using Depth-First Search (DFS) and Backtracking.
 *
 * @param board  The 2D grid of characters (passed by reference to avoid copying).
 * @param word   The target word we want to find (passed by reference).
 * @param r      Current row index (passed by value because we pass r+1, r-1).
 * @param c      Current column index (passed by value because we pass c+1, c-1).
 * @param index  The current character index in 'word' that we are trying to match.
 * @return       True if the remaining part of the word can be formed from (r, c).
 */
bool dfs(vector<vector<char>> &board, string &word, int r, int c, int index) {
    // 1. SUCCESS BASE CASE
    // If index reaches word.size(), it means we have matched every character
    // from index 0 to word.size() - 1.
    if (index == word.size()) {
        return true;
    }

    // 2. FAILURE / BOUNDARY BASE CASE
    // Stop searching this path if:
    // - Row 'r' or Column 'c' goes outside the grid boundaries.
    // - The current cell's character does not match word[index] (this also triggers
    //   if the cell is marked '#', preventing us from visiting the same cell twice).
    if (r < 0 || r >= board.size() || c < 0 || c >= board[0].size() || board[r][c] != word[index]) {
        return false;
    }

    // 3. MARK CELL AS VISITED
    // Save the original letter so we can restore it later.
    // Replace it with '#' so future recursive calls in this path know it's already used.
    char temp = board[r][c];
    board[r][c] = '#';

    // 4. EXPLORE ALL 4 DIRECTIONS
    // Try moving Down, Up, Right, and Left for the NEXT character (index + 1).
    // Using '||' (logical OR) ensures that as soon as ONE path returns true,
    // C++ stops checking the remaining directions and immediately returns true.
    bool found = dfs(board, word, r + 1, c, index + 1) || // Down
                 dfs(board, word, r - 1, c, index + 1) || // Up
                 dfs(board, word, r, c + 1, index + 1) || // Right
                 dfs(board, word, r, c - 1, index + 1);   // Left

    // 5. BACKTRACK (RESTORE STATE)
    // Put the original character back into the grid.
    // Even if this path failed, another starting path might need to pass through this cell later.
    board[r][c] = temp;

    return found;
}

/**
 * Main function to scan the grid and trigger DFS from every matching starting letter.
 */
bool exist(vector<vector<char>> &board, string &word) {
    int rows = board.size();
    int cols = board[0].size();

    // Loop through every single cell in the grid
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            // Only start a DFS search if the current cell matches the FIRST letter of 'word'
            if (board[r][c] == word[0] && dfs(board, word, r, c, 0)) {
                return true; // Word found!
            }
        }
    }

    // Checked all possible starting points and none formed the word
    return false;
}

int main() {
    // Define the 3x4 character grid
    vector<vector<char>> board = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}
    };

    string word = "ABCCED";

    // 'boolalpha' prints "true" or "false" instead of 1 or 0
    cout << "Word exists: " << boolalpha << exist(board, word) << endl;

    return 0;
}
