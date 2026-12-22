#include <bits/stdc++.h>
using namespace std;

void back_track(string &num, int target, int index, long currentval, long preOperand, string path, vector<string> &ans) {
    // Base case
    if (index == num.length()) {
        if (currentval == target) {
            ans.push_back(path);
        }
        return; // Always return when index reaches the end
    }

    for (int i = index; i < num.length(); i++) {
        // Avoid leading zeros
        if (i > index && num[index] == '0') {
            break;   
        }
           
        string current_str = num.substr(index, i - index + 1);
        long curr_num = stol(current_str); // Renamed to avoid shadowing currentval

        if (index == 0) {
            back_track(num, target, i + 1, curr_num, curr_num, current_str, ans);
        } else {
            back_track(num, target, i + 1, currentval + curr_num, curr_num, path + "+" + current_str, ans);
            back_track(num, target, i + 1, currentval - curr_num, -curr_num, path + "-" + current_str, ans);
            back_track(num, target, i + 1, currentval - preOperand + (preOperand * curr_num), preOperand * curr_num, path + "*" + current_str, ans);
        }
    }
}

vector<string> epxx(string &num, int target) {
    vector<string> ans;
    if (num.empty()) return ans;
    back_track(num, target, 0, 0, 0, "", ans);
    return ans;
}

int main() {
    string num = "105";
    int target = 5;
    vector<string> ans = epxx(num, target);
    for (auto i : ans) {
        cout << i << " "; // Output: 1*0+5 10-5
    }
    return 0;
}
