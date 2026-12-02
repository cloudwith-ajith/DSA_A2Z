#include <bits/stdc++.h>
using namespace std;

/**
 * Recursive helper function to find valid combinations using backtracking.
 * 
 * @param number Current digit being considered (from 1 to 9)
 * @param sum    Current sum of numbers in 'temp'
 * @param n      Target sum we want to reach
 * @param k      Required count of numbers in each combination
 * @param temp   Current combination being built
 * @param ans    Stores all valid combinations found so far
 */
void backtrack(int number, int sum, int n, int k, vector<int> &temp, vector<vector<int>> &ans) {
    // Base Case 1: Success! We picked 'k' numbers and their sum equals 'n'.
    if (temp.size() == k && sum == n) {
        ans.push_back(temp); // Save the valid combination
        return;
    }

    // Base Case 2: Pruning / Invalid state. Stop exploring this path if:
    // 1. We went past the allowed digit 9
    // 2. We picked more than 'k' numbers
    // 3. Our current sum already exceeded the target 'n'
    if (number > 9 || temp.size() > k || sum > n) {
        return;
    }

    // --- CHOICE 1: PICK THE CURRENT NUMBER ---
    temp.push_back(number);                                  // Add 'number' to our current list
    backtrack(number + 1, sum + number, n, k, temp, ans);    // Move to the next digit with updated sum

    // --- BACKTRACK (UNDO THE CHOICE) ---
    temp.pop_back();                                         // Remove 'number' so we can try other options

    // --- CHOICE 2: SKIP THE CURRENT NUMBER ---
    backtrack(number + 1, sum, n, k, temp, ans);             // Move to the next digit without changing sum
}

/**
 * Main solver function for Combination Sum III.
 * Finds all valid combinations of 'k' unique numbers (1-9) that sum up to 'n'.
 */
vector<vector<int>> combinationSum3(int k, int n) {
    vector<vector<int>> ans; // Final list of all valid combinations
    vector<int> temp;        // Temporary list to track one combination at a time

    // Start recursion from digit 1 with an initial sum of 0
    backtrack(1, 0, n, k, temp, ans);

    return ans;
}

int main() {
    int k = 3; // Number of elements required in each combination
    int n = 9; // Target sum

    // Get all valid combinations
    vector<vector<int>> result = combinationSum3(k, n);

    // Print each combination in the format: [ a b c ]
    for (auto combination : result) {
        cout << "[ ";
        for (auto num : combination) {
            cout << num << " ";
        }
        cout << "] ";
    }

    return 0;
}


//---------------------using the for loop pattern 


#include <bits/stdc++.h>
using namespace std;

/**
 * Recursive helper function to find valid combinations using backtracking.
 * 
 * @param number Current digit being considered (from 1 to 9)
 * @param sum    Current sum of numbers in 'temp'
 * @param n      Target sum we want to reach
 * @param k      Required count of numbers in each combination
 * @param temp   Current combination being built
 * @param ans    Stores all valid combinations found so far
 */
void backtrack(int number, int sum, int n, int k, vector<int> &temp, vector<vector<int>> &ans) {
    // Base Case 1: Success! We picked 'k' numbers and their sum equals 'n'.
    if (temp.size() == k && sum == n) {
        ans.push_back(temp); // Save the valid combination
        return;
    }

    // Base Case 2: Pruning / Invalid state. Stop exploring this path if:
    // 1. We went past the allowed digit 9
    // 2. We picked more than 'k' numbers
    // 3. Our current sum already exceeded the target 'n'
    if (number > 9 || temp.size() > k || sum > n) {
        return;
    }

    // --- CHOICE 1: PICK THE CURRENT NUMBER ---
    temp.push_back(number);                                  // Add 'number' to our current list
    backtrack(number + 1, sum + number, n, k, temp, ans);    // Move to the next digit with updated sum

    // --- BACKTRACK (UNDO THE CHOICE) ---
    temp.pop_back();                                         // Remove 'number' so we can try other options

    // --- CHOICE 2: SKIP THE CURRENT NUMBER ---
    backtrack(number + 1, sum, n, k, temp, ans);             // Move to the next digit without changing sum
}

/**
 * Main solver function for Combination Sum III.
 * Finds all valid combinations of 'k' unique numbers (1-9) that sum up to 'n'.
 */
vector<vector<int>> combinationSum3(int k, int n) {
    vector<vector<int>> ans; // Final list of all valid combinations
    vector<int> temp;        // Temporary list to track one combination at a time

    // Start recursion from digit 1 with an initial sum of 0
    backtrack(1, 0, n, k, temp, ans);

    return ans;
}

int main() {
    int k = 3; // Number of elements required in each combination
    int n = 9; // Target sum

    // Get all valid combinations
    vector<vector<int>> result = combinationSum3(k, n);

    // Print each combination in the format: [ a b c ]
    for (auto combination : result) {
        cout << "[ ";
        for (auto num : combination) {
            cout << num << " ";
        }
        cout << "] ";
    }

    return 0;
}


// the time compleity of the code is O(k.9^K)
// the space  complexity of the code is O(k)
