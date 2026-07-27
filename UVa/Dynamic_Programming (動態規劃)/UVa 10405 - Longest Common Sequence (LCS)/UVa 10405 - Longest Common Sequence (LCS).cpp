#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
using namespace std;

int main(){
    string a, b;

    while(getline(cin, a) && getline(cin, b)){
        int m = a.length();
        int n = b.length();

        // Create a DP table of size (M+1) * (N+1) and initialize with 0
        vector<vector<int>> dp(m+1, vector<int>(n+1, 0));

        // Fill the DP table
        for(int i = 1; i <= m; i++){
            for(int j = 1; j <= n; j++){
                if(a[i-1] == b[j-1]){
                    // Character match: +1 to the best solution of both prefix (top-left diagonal)
                    dp[i][j] = dp[i-1][j-1] + 1;
                }else{
                    // Character differ: Take the max length from either ignoring current char of A or B
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }
        // The bottom-right cell contain the length of the Longest Common Subsequence
        cout << dp[m][n] << endl;
    }
    return 0;
}
