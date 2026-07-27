#include<iostream>
#include<vector>
#include<queue>

using namespace std;

bool solve(){
    int n, m;
    cin>>n;
    if(n==0) return false;
    cin>>m;

    vector<vector<int>> adj(n);

    for(int i=0; i<m; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // 初始化bfs 狀態
    vector<int> color(n , 0);

    // 判斷是否發生衝突
    bool isBi = true;

    queue<int> q;

    color[0] = 1;
    q.push(0);

    while(!q.empty()){
        int u = q.front();
        q.pop();

        for(int v : adj[u]){

            if(color[v] == 0){

                color[v] = -color[u];

                q.push(v);
            }else{
                if(color[u] == color[v]){

                    isBi = false;

                    break;
                }
            }
        }
        if(!isBi) break;
    }
    if(isBi){
        cout << "BICOLORABLE" << endl;
    }else{
        cout << "NOT BICOLORABLE" << endl;
    }

    return true;
}

int main(){
    while(solve());
    return 0;
}
