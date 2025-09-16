#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;


void Print_LCS(int i, int j, const vector<vector<char>>& D, const string& A, const string& B) {
    if (i == 0 || j == 0) {
        return;
    } else {
        if (D[i][j] == 'd') {
            Print_LCS(i - 1, j - 1, D, A, B);
            cout << A[i - 1];  // Print the common character
        } else if (D[i][j] == 'u') {
            Print_LCS(i - 1, j, D, A, B);
        } else {
            Print_LCS(i, j - 1, D, A, B);
        }
    }
}

int main() {
    string A = "AGCCCTAAGGGCTACCTAGCTT";
    string B = "GACAGCCTACAAGCGTTAGCTTG";
    
    int m = A.length();
    int n = B.length();
    
    vector<vector<int>> C(m + 1, vector<int>(n + 1, 0));
    vector<vector<char>> D(m + 1, vector<char>(n + 1, ' '));  
    
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (A[i - 1] == B[j - 1]) {
                D[i][j] = 'd';  
                C[i][j] = 1 + C[i - 1][j - 1];  
            } else {
                C[i][j] = max(C[i - 1][j], C[i][j - 1]);  // Take the maximum of left and top
                if (C[i - 1][j] > C[i][j - 1]) {
                    D[i][j] = 'u';  // Move up
                } else {
                    D[i][j] = 'l';  // Move left
                }
            }
        }
    }

    // Output the LCS length
    cout << "The Length of the Longest Common Subsequence is: " << C[m][n] << endl;
    cout << "The Longest Common Subsequence is: ";
    
    // Call the Print_LCS function to print the sequence
    Print_LCS(m, n, D, A, B);
    cout << endl;

    return 0;
}
