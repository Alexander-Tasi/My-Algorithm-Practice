#include<iostream>
#include<string>
#include<vector>

using namespace std;

int m, n;
vector<string> grid;//多個string 的特殊陣列

int dr[] = {-1, 1, 0, 0, -1, 1, -1, 1};//方向儲存
int dc[] = {0, 0, -1, 1, -1, -1, 1, 1};

void dfs(int r, int c){
    grid[r][c] = '*';//改變標記，避免重算

    for(int i = 0; i < 8; i++){//八方嘗試
        int nr = r + dr[i];
        int nc = c + dc[i];

        if(nr >= 0 && nr < m && nc >= 0 && nc < n){//確認邊界
            if(grid[nr][nc] == '@'){// 如果鄰居也是油田 '@'，繼續遞迴搜尋
                dfs(nr, nc);
            }
        }
    }
}

int main(){

    while(cin >> m >> n && m!=0){
        grid.clear();
        grid.resize(m);

        for(int i = 0; i < m; i++){// 讀取地圖
            cin >> grid[i];
        }
        int count = 0;

        // 遍歷每一個格子
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                if(grid[i][j] == '@'){// 如果發現油田 '@'，說明這是一個新的油藏
                    count++;
                    dfs(i, j);// 把與它相連的所有 '@' 都變成 '*'
                }
            }
        }
        cout << count << endl;
    }



    return 0;
}
