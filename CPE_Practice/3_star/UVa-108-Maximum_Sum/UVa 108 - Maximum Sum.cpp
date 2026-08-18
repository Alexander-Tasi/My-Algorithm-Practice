#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int main(){
    int N;

    while(cin >> N ){
        vector<vector<int>> matrix(N, vector<int>(N));

        // Read N * N elements into the matrix
        for(int i = 0; i < N; i++){
            for(int j = 0; j < N; j++){
                cin >> matrix[i][j];
            }
        }

        // Initialize with a small negative number (avoid all element are negative)
        int max_sum = -1e9;

        // Step 1: Fix the upper bound of the sub-matrix
        for(int top = 0; top < N; top++){

            // 1D array store the sum of elements for each col between top and bottom
            vector<int> col_sum(N, 0);

            // Step 1: Fix the lower bound of the sub-matrix
            for(int bottom = top; bottom < N; bottom++){
                // save the current boundary's(top and bottom) col_sum's continuous adding value
                // ex: col_sum = 1 2 3 4 -> current_max = 1 3 6 10(keep changing its value)
                int current_max = 0;
                // save the current boundary's(top and bottom) biggist current_max
                int local_max = -1e9;

                // Step 2: Apply 1D Kadane's Algorithm on the compressed column sum
                for(int col = 0; col < N; col++){
                    // Compress the 2D col into a 1D array by adding the current row's element
                    col_sum[col] += matrix[bottom][col];

                    // Kadane's logic: drop the previous subarray(col_sum) if its sum is negative
                    if(current_max > 0){
                        current_max += col_sum[col];
                    }else{
                        current_max = col_sum[col];
                    }
                    // Track the max subarray sum for the current top-bottom boundary
                    local_max = max(local_max, current_max);
                }
                // Update the global max sum across all possible boundary
                max_sum = max(max_sum, local_max);
            }
        }
        cout << max_sum << endl;
    }
    return 0;
}
