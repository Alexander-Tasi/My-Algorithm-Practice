#include<iostream>
#include<vector>
#include<cmath>

using namespace std;

// Store all valid solution
// Each solution is a vector of 8 integers
vector<vector<int>> all_sol;

// Temporarily store the current board being built
int current_board[8];

// Checks if placing a queen at 'c' and 'r' conflicts with previously placed queens.
bool isSafe(int c, int r){

    for(int pre_c = 0; int pre_c < c; pre_c++){

        int pre_r = current_board[pre_c];

        if(pre_r == r){
            return false;
        }
        // Check if they share the same diagonal
        if(abs(pre_c - c) == abs(pre_r - r)){
            return false;
        }
    }
    return true;
}

// Genera all valid solution starting from column 'c'(backtracking)
void generateSolution(int c){

    // If c == 8, all 8 queens have been successfully placed (columns 0 to 7)
    if(c == 8){
        vector<int> sol;
        for(int i = 0; i < 8; i++){
            sol.push_back(current_board[i]);
        }
        all_sol.push_back(sol);// Save the valid solution to the global list
        return;
    }

    // Try placing the queen in every possible row (1 to 8) for the current column 'c'.
    for(int r = 1; r <= 8; r++){

        if(isSafe(c, r)){

            current_board[c] = r;

            generateSolution(c + 1);

            // [Backtracking], When generateSolution(c+1) return (Whether find a new solution or fail to move),
            // the loop try the next row -> r+1, We don't need to reset current_board[c]
            // it will be overwritten
        }

    }
}

int main(){
    // 1. [Pre-computation]
    // Generate all valid solution before any input
    generateSolution(0);

    int input_board[8];
    int caseNum = 1;

    // Process each test case until End of File (EOF)
    while(cin >> input_board[0]){

        for(int i = 1; i < 8; i++){
            cin >> input_board[i];
        }

        int min_move = 99;

        // 2. [Compare with Solution]
         for(int k = 0; k < all_sol.size(); k++){

            int move_needed = 0;

            // Compare column by column
            for(int i = 0; i < 8; i++){
                if(input_board[i] != all_sol[k][i]){
                    move_needed++;
                }
            }
            if(move_needed < min_move){
                min_move = move_needed;
            }
         }
         cout << "Case " << caseNum++ << ": " << min_move << endl;
    }
     return 0;
}
