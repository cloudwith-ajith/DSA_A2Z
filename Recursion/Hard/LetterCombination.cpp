#include <bits/stdc++.h> // Includes all standard C++ libraries (vector, string, unordered_map, iostream, etc.)
using namespace std;

// Helper function that uses backtracking to build all possible letter combinations
// index     : Current position in the input 'digits' string we are processing
// digits    : The original input string of digits (e.g., "34")
// current   : The temporary string combination built so far along the current path
// ans       : Reference (&) to the final list storing all valid combinations
// numbermap : Reference (&) to the hash map linking each digit to its keypad letters
void backtrack(int index, string digits, string current, vector<string> &ans, unordered_map<char, string> &numbermap) {
    
    // Base Case: If we have processed every digit in the input string,
    // 'current' now holds a complete combination. Save it and stop this branch.
    if (index == digits.length()) {
        ans.push_back(current);
        return;
    }     

    // Look up the string of letters mapped to the current digit (e.g., '3' -> "def")
    string letters = numbermap[digits[index]];

    // Loop through each possible letter for the current digit
    for (auto letter : letters) {
        // 1. Choose: Append the current letter to our temporary combination
        current.push_back(letter);

        // 2. Explore: Move to the next digit (index + 1) to continue building the string
        backtrack(index + 1, digits, current, ans, numbermap);

        // 3. Un-choose (Backtrack): Remove the last added letter so the loop can 
        // cleanly try the next letter in the next iteration
        current.pop_back();
    }
}

// Main solver function that sets up the keypad mapping and starts backtracking
vector<string> LetterCombination(string digits) {
    vector<string> ans; // Stores all generated letter combinations

    // Edge Case: If the input string is empty, return an empty list immediately
    if (digits.empty()) return ans;

    string current = ""; // Tracks a single combination as it is being formed

    // Hash map mapping each phone digit ('2'-'9') to its corresponding letters
    unordered_map<char, string> numbermap = {
        {'2', "abc"},
        {'3', "def"},
        {'4', "ghi"},
        {'5', "jkl"},
        {'6', "mno"},
        {'7', "pqrs"},
        {'8', "tuv"},
        {'9', "wxyz"}
    };

    // Start the recursive backtracking process from index 0
    backtrack(0, digits, current, ans, numbermap);

    return ans; // Return the complete list of combinations
}

int main() {
    string digits = "34"; // Sample input digits
    
    // Call the function to generate all combinations for "34"
    vector<string> x = LetterCombination(digits);

    // Print each generated combination on a new line
    for (auto i : x) {
        cout << i << " ";
        cout << endl;
    }

    return 0; // Indicate successful program execution
}
