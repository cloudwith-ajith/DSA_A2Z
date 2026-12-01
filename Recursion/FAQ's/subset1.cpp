#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
 * Recursive helper function using Backtracking (Pick / Not-Pick pattern)
 * @param index: Current position we are checking in the array
 * @param sum:   Running total of the subset formed so far
 * @param arr:   Input array of numbers (passed by reference to save memory)
 * @param ans:   Result vector storing all subset sums
 */
void backtrack(int index, int sum, vector<int> &arr, vector<int> &ans) {
    // Base Case: When we have considered all elements in the array
    if (index == arr.size()) {
        ans.push_back(sum); // Store the final sum of this subset
        return;
    }

    // Choice 1 (PICK): Include the current element arr[index] in the sum
    backtrack(index + 1, sum + arr[index], arr, ans);

    // Choice 2 (NOT PICK): Exclude the current element and keep the sum unchanged
    backtrack(index + 1, sum, arr, ans);
}

/*
 * Main logic function to generate and sort all subset sums
 */
vector<int> subset_sum(vector<int> &arr) {
    vector<int> ans;

    // Start recursion from index 0 with an initial sum of 0
    backtrack(0, 0, arr, ans);

    // Sort all generated subset sums in ascending order
    sort(ans.begin(), ans.end());

    return ans;
}

int main() {
    // Example input array
    vector<int> arr = {5, 2, 1};

    // Get all sorted subset sums
    vector<int> x = subset_sum(arr);

    // Print the result: 0 1 2 3 5 6 7 8
    cout << "Subset sums in ascending order: ";
    for (int i : x) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}

// The Time complexity of the code is O(2^n log(2^n))
// The space complexity of the code is O(2 ^ n)
