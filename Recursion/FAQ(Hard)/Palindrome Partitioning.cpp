#include<bits/stdc++.h>
using namespace std;

// Helper function to check if a substring from 'start' to 'end' is a palindrome
bool isPalindrome(const string &s, int start, int end) {
    while (start <= end) {
        // Compare characters from both ends moving inward
        if (s[start++] != s[end--]) {
            return false; // Not a palindrome if characters don't match
        }
    }
    return true; // All characters matched, so it is a palindrome
}

// Recursive function to generate all possible palindrome partitions
// index: current starting position in the string
// temp: stores the current list of palindrome substrings being built
// ans: stores all complete, valid lists of palindrome partitions
void backtrack(int index, const string &s, vector<string> &temp, vector<vector<string>> &ans) {
    // Base Case: If we have reached the end of the string, 
    // save the current partition list to the final answer
    if (index == s.length()) {
        ans.push_back(temp);
        return;
    }
    
    // Try partitioning the string at every possible ending index 'i' starting from 'index'
    for (int i = index; i < s.length(); i++) {
        // Only proceed if the current substring s[index...i] is a palindrome
        if (isPalindrome(s, index, i)) {
            // 1. Choose: Extract the palindrome substring and add it to the current path
            temp.push_back(s.substr(index, i - index + 1));
            
            // 2. Explore: Recursively partition the remaining string starting from 'i + 1'
            backtrack(i + 1, s, temp, ans);
            
            // 3. Un-choose (Backtrack): Remove the last added substring to try other partitions
            temp.pop_back();
        }
    }
}

// Main wrapper function to initialize variables and start backtracking
vector<vector<string>> palindrome(string s) {
    vector<vector<string>> ans; // Final 2D vector to hold all valid partitions
    vector<string> temp;        // Temporary vector for a single partition combination

    backtrack(0, s, temp, ans); // Start recursion from index 0
    return ans;
}

int main() {
    string s = "aabb";
    
    // Get all palindrome partitions of the string
    vector<vector<string>> result = palindrome(s);
    
    // Print each valid partition list
    for (const auto &partition : result) {
        cout << "[ ";
        for (const auto &word : partition) {
            cout << word << " ";
        }
        cout << "] ";
    }
    
    return 0;
}

// The time complexity of the code is O(n . 2^n)
// The space complexity of the code is O(n)
