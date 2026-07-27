#include<iostream>
#include<vector>
using namespace std;

// Function to check if a given 'm' allows station 13 to be the last survivor.
// Note: This logic applies AFTER station 1 has already been removed.
bool check(int N, int m){
    int survivor = 0;// 0-based index. When only 1 station left, its index is 0.

    // Stimulate the Josephus probliem for (N-1) stations.
    // We build solution bottom-up, from 2 to (N-1) stations.
    for(int i = 2; i<= N-1; i++){
        survivor = (survivor + m) % i;
    }
    
    return survivor == 11;
}

int main(){
    int N;
    while(cin >> N && N != 0){
        int m = 1;
        
        while (true) {
            if (check(N, m)) {
                cout << m << endl;
                break;
            }
            m++;
        }
    }
    return 0;
}
