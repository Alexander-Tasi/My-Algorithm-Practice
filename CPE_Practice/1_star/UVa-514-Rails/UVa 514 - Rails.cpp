#include<iostream>
#include<vector>
#include<stack>
using namespace std;

void solve(){
    int N;
    // Outer loop: Read N (Total number of coaches)
    while(cin >> N && N != 0){
        while(true){// Inner loop: Read each test case (Target Permutation)
            vector<int> target(N);
            cin >> target[0];

            if(target[0] == 0){// Problem rule: If the first number is 0, the test cases for this N are finished
                cout << endl;// Print an empty line after each block
                break;
            }

            for(int i=1; i<N; i++){
                cin >> target[i];
            }

            stack<int> station;
            int targetIndex = 0;

            for(int currTrain = 1; currTrain <= N; currTrain++){// Simulate coaches 1 to N entering the station sequentially
                station.push(currTrain);

                // Check if the coach can leave the station (Pop)
                // While station is not empty AND the top coach == the current required target coach
                if(!station.empty() && target[targetIndex] == currTrain){
                    targetIndex++;// Move to next target
                    station.pop();
                }
            }

            // If the station is empty at the end, it means all coaches are successfully ordered
            if(station.empty()){
                cout << "YES" << endl;
            }else{
                cout << "NO" << endl;
            }
        }
    }
}

int main(){
    solve();
    return 0;
}
