#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int cnt = 0;

int dx[] = {-1,0,1,0};
int dy[] = {0,1,0,-1};

void dfs(const vector<vector<int>>& g, vector<vector<int>>& v, int row, int col){
    if(g[row][col] == 0 || v[row][col] == 1){
        return;
    }
    v[row][col] = 1;
    cnt++;
    for(int i=0; i<4; i++){
        int n_row = row + dx[i];
        int n_col = col + dy[i];
        if(n_row < 0 || n_row >= g.size() || n_col < 0 || n_col >= g[0].size()) continue;
        dfs(g,v,n_row, n_col);
    }

}

int main(){

    int n,m;
    cin >> n >> m;

    vector<vector<int>> g(n,vector<int>(m,0));
    vector<vector<int>> v(n,vector<int>(m,0));
    for(auto& row : g){
        for(int i=0; i<row.size(); i++){
            cin >> row[i];
        }
    }

    int result = 0;
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            if(g[i][j] == 1 && v[i][j] == 0){
                cnt = 0;
                dfs(g,v,i,j);
                result = max(result, cnt);
            }
        }
    }

    cout << result << '\n';
    return 0;
}