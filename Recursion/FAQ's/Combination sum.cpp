#include <bits/stdc++.h>
using namespace std;

/*    
 * PROBLEM: Combination Sum (Unlimited Supply)     
 * Given an array of distinct integers 'arr' and a 'target' sum, find all unique 
 * combinations where the chosen numbers sum up to 'target'. 
 * Note: The same number may be chosen an unlimited number of times.
 * 
 * PATTERN: Backtracking (Pick / Not-Pick Recursion)
 * At every index, we make two choices:
 *   1. PICK the current element (if it doesn't exceed the remaining target) and stay at the same index.
 *   2. NOT PICK (skip) the current element and move to the next index.
 */

void backtrack(int index, int sum, vector<int> &arr, vector<vector<int>> &ans, vector<int> &temp) {
    // BASE CASE: Reached the end of the array
    if (index == arr.size()) {
        // If remaining sum is 0, we found a valid combination
        if (sum == 0) {
            ans.push_back(temp);
        }
        return;
    }

    // CHOICE 1: PICK the current element
    // Only pick if the current number is less than or equal to the remaining sum
    if (arr[index] <= sum) {
        temp.push_back(arr[index]); // Include element in current combination
        
        // Recurse with reduced sum; stay at 'index' because we can reuse the same element
        backtrack(index, sum - arr[index], arr, ans, temp);
        
        temp.pop_back(); // BACKTRACK: Remove the element to explore other paths cleanly
    }

    // CHOICE 2: NOT PICK (Skip) the current element
    // Move to 'index + 1' and keep 'sum' unchanged
    backtrack(index + 1, sum, arr, ans, temp);
}

vector<vector<int>> combination(vector<int> &arr, int target) {
    vector<vector<int>> ans;  // Stores all valid combinations
    vector<int> temp;         // Temporary list to build one combination at a time
    
    // Start recursion from index 0 with the full target sum
    backtrack(0, target, arr, ans, temp);
    
    return ans;
}

int main() {
    vector<int> arr = {2, 3, 5, 4};
    int target = 7;

    // Fetch all combinations that add up to target
    vector<vector<int>> ans = combination(arr, target);

    // Print the resulting 2D vector
    cout << "Valid Combinations for target " << target << ":\n";
    for (auto i : ans) {
        cout << "[ ";
        for (auto j : i) {
            cout << j << " ";
        }
        cout << "] ";
    }
    
    return 0;
}

 // the time complexity of the code is O(2^target * k)
// the space complexity of the code is O(k * n)
