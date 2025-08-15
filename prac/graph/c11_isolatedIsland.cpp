// 孤島總面積
#include <iostream>
#include <vector>
#include <deque>

using namespace std;

int dx[] = {-1,0,1,0};
int dy[] = {0,1,0,-1};
void bfs(vector<vector<int>>& g, int row, int col){
    deque<pair<int,int>> q;
    g[row][col] = 0;
    q.push_back(pair<int, int>{row, col});
    while(!q.empty()){
        auto p = q.front();
        q.pop_front();
        for(int i=0; i<4; i++){
            int n_row = p.first + dx[i];
            int n_col = p.second + dy[i];
            if(n_row < 0 || n_row >= g.size() || n_col<0 || n_col >= g[0].size()) continue;
            if(g[n_row][n_col] == 1) {
                g[n_row][n_col] = 0;
                q.push_back(pair<int, int> {n_row, n_col});
            }
        }
    }
}


int main(){
    int n,m;
    cin >> n >>m;

    vector<vector<int>> g(n,vector<int>(m,0));

    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            cin >> g[i][j];
        }
    }

    // top
    for(int i=0; i<m; i++){
        if(g[0][i] == 1){
            bfs(g,0,i);
        }
    }
    // bottom
    for(int i=0; i<m; i++){
        if(g[n-1][i] == 1){
            bfs(g,n-1,i);
        }
    }
    // left
    for(int i=1; i<n-1; i++){
        if(g[i][0] == 1){
            bfs(g,i,0);
        }
    }
    // right
    for(int i=1; i<n-1; i++){
        if(g[i][m-1] == 1){
            bfs(g,i,m-1);
        }
    }

    int count = 0;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(g[i][j] == 1) count++;        
        }
    }

    cout << count;
    return 0;
}