#include <bits/stdc++.h>
using namespace std;

// Helper function to generate unique subsets using backtracking
void backtrack(int index, vector<int> &temp, vector<vector<int>> &ans, vector<int> &arr) {
    // Store the current subset combination into the final answer list
    ans.push_back(temp);

    // Explore further elements starting from the current index
    for (int i = index; i < arr.size(); i++) {
        // Skip duplicate elements at the same recursion depth to avoid duplicate subsets
        if (i != index && arr[i - 1] == arr[i]) {
            continue;
        }

        // Choose: include the current element in the subset
        temp.push_back(arr[i]);
        
        // Explore: move to the next index (i + 1)
        backtrack(i + 1, temp, ans, arr);
        
        // Un-choose (Backtrack): remove the last element before trying the next candidate
        temp.pop_back();
    }
}

// Main wrapper function to prepare data and trigger backtracking
vector<vector<int>> subsettwo(vector<int> &arr) {
    vector<vector<int>> ans; // Stores all unique subsets
    vector<int> temp;        // Tracks the current subset being built
    
    // Sort the array so duplicate numbers sit adjacent to each other
    sort(arr.begin(), arr.end());
    
    // Start backtracking from index 0
    backtrack(0, temp, ans, arr);
    return ans;
}

int main() {
    // Initialize input array with duplicate elements
    vector<int> arr = {1, 2, 2};
    
    // Compute all unique subsets
    vector<vector<int>> x = subsettwo(arr);
    
    // Print each subset in bracketed format
    for (auto i : x) {
        cout << "[ ";
        for (auto j : i) {
            cout << j << " ";
        }
        cout << "] ";
    }
    
    return 0;
}


//The time complexity of the code is O(N.2N)
//The space complexity of the code is O((n)
