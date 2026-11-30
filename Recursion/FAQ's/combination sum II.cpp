#include <bits/stdc++.h>
using namespace std;

void backtrack(int index, int target, vector<vector<int>>& ans, vector<int>& temp, vector<int>& arr) {
    if (target == 0) {
        ans.push_back(temp);
        return;
    }

    for (int i = index; i < arr.size(); i++) {
        // Skip duplicate elements at the same recursion level
        if (i > index && arr[i - 1] == arr[i]) {
            continue;
        }
        // Stop early since the array is sorted
        if (arr[i] > target) {
            break;
        }

        temp.push_back(arr[i]);
        // Pass i + 1 and subtract arr[i] from target
        backtrack(i + 1, target - arr[i], ans, temp, arr);
        temp.pop_back();
    }
}

vector<vector<int>> combination(vector<int>& arr, int target) {
    // Sort the array first to handle duplicates and enable pruning
    sort(arr.begin(), arr.end());
    
    vector<vector<int>> ans;
    vector<int> temp;
    backtrack(0, target, ans, temp, arr);
    return ans;
}

int main() {
    vector<int> arr = {2, 1, 2, 7, 6, 1, 5};
    int target = 8;
    vector<vector<int>> ans = combination(arr, target);
    
    for (auto i : ans) {
        cout << "[ ";
        for (auto j : i) {
            cout << j << " ";
        }
        cout << "] ";
    }
    return 0;
}
