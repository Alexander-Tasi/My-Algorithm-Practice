/*
    題目描述：想像有一個火車站，結構像是一個 "T" 字型。
    火車車廂從 A 方向 進站，順序永遠是 1, 2, 3,  N。
    車廂可以選擇：直接從 A 開往 B 方向（如果車站沒擋路）。
    進入 車站 (Station) 暫存。一旦車廂進入車站，它只能往 B 方向 出去（不能退回 A）。
    車站就是一個 Stack，先進去的車廂被壓在下面，後進去的才能先出來

    目標：
    給定車廂數量 N 以及一組目標出站順序（例如 5 4 1 2 3），
    請判斷是否能透過車站的調度，讓車廂依照該順序開往 B 方向。若可以輸出 Yes，否則輸出 No。
*/
#include<iostream>
#include<vector>
#include<stack>
using namespace std;

void solve(){
    int N;
    // 外層迴圈：讀取 N (車廂總數)
    while(cin >> N && N != 0){
        while(true){// 內層迴圈：讀取每一組測試數據 (Target Permutation)
            vector<int> target(N);
            cin >> target[0];

            if(target[0] == 0){// 題目規定：若第一個數字是 0，代表該 N 的測試結束
                cout << endl;// 每個 Block 結束後空一行
                break;
            }

            for(int i=1; i<N; i++){
                cin >> target[i];
            }

            stack<int> station;
            int targetIndex = 0;

            for(int currTrain = 1; currTrain <= N; currTrain++){// 模擬車廂 1 到 N 依序進站
                station.push(currTrain);

                // 2. 檢查能否出站 (Pop)
                // 當車站不為空 且 車站頂端車廂 == 目前目標需要的車廂
                if(!station.empty() && target[targetIndex] == currTrain){
                    targetIndex++;
                    station.pop();
                }
            }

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
