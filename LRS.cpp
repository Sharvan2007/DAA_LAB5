#include <iostream>
#include <vector>
#include <string>

using namespace std;


int longestRepeatingSubsequence(const string &S, vector<vector<int>> &dp) {
    int n = S.length();
    
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (S[i - 1] == S[j - 1] && i != j) {
                dp[i][j] = dp[i - 1][j - 1] + 1;  
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    
    return dp[n][n];
}

void printLRS(const string &S, const vector<vector<int>> &dp) {
    int n = S.length();
    string lrs = "";
    
    int i = n, j = n;
    

    while (i > 0 && j > 0) {
        if (S[i - 1] == S[j - 1] && i != j) {
           
            lrs = S[i - 1] + lrs;  
            i--; j--;  
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;  
        } else {
            j--;  
        }
    }
    
    cout << "Longest Repeating Subsequence: " << lrs << endl;
}

int main() {
    string S;
    cout << "Enter the string: ";
    cin >> S;
    
    int n = S.length();
    
  
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    
  
    int lrsLength = longestRepeatingSubsequence(S, dp);
    cout << "Length of Longest Repeating Subsequence: " << lrsLength << endl;
    
    // Print the LRS
    printLRS(S, dp);
    
    return 0;
}
