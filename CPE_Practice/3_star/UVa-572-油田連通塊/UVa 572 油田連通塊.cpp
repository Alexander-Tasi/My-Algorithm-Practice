#include<iostream>
#include<string>
#include<vector>

using namespace std;

int m, n;
vector<string> grid;//Using string to store each row

// Define the 8 directional offsets
int dr[] = {-1, 1, 0, 0, -1, 1, -1, 1};
int dc[] = {0, 0, -1, 1, -1, -1, 1, 1};

void dfs(int r, int c){
    // Mark the current position-> it has been visited
    grid[r][c] = '*';

    for(int i = 0; i < 8; i++){//Check 8 adjacent directions
        int nr = r + dr[i];
        int nc = c + dc[i];

        // Boundary check (new position)
        if(nr >= 0 && nr < m && nc >= 0 && nc < n){
            // If the adjacent cell is also '@', recursively visit it
            if(grid[nr][nc] == '@'){
                dfs(nr, nc);
            }
        }
    }
}

int main(){

    while(cin >> m >> n && m!=0){
        grid.clear();
        grid.resize(m);

        for(int i = 0; i < m; i++){//Read the grid map
            cin >> grid[i];
        }
        int count = 0;

        // Iterate through every cell in the grid
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                // If an unvisited oil deposit is found, it's a new connected component
                if(grid[i][j] == '@'){
                    count++;
                    dfs(i, j); //Use DFS to mark all connected '@' as '*'
                }
            }
        }
        cout << count << endl;
    }



    return 0;
}
