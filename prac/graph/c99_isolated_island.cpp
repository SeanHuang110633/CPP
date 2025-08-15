#include <iostream>
#include <vector>
#include <deque>
using namespace std;

int dx[4] = {-1, 0, 1, 0};  
int dy[4] = {0, 1, 0, -1}; 

void dfs(const vector<vector<int>>& g, vector<vector<int>>& v, int row, int col){
    if(g[row][col] == 0 || v[row][col] == 1){
        return;
    }
    // turn to visited
    v[row][col] = 1;
    for(int i=0; i < 4; i++){
        // up, right, down, left
        int nrow = row + dx[i];
        int ncol = col + dy[i];
        // boundry check
        if(nrow < 0 || nrow >= g.size() || ncol < 0 || ncol >= g[0].size()){
            continue;
        }
        dfs(g,v,nrow,ncol);
    }
}


void bfs(const vector<vector<int>>& g, vector<vector<int>>& v, int row, int col){
    deque<pair<int, int>> q;
    q.push_back(pair<int, int>{row, col});
    while(!q.empty()){
        pair<int, int> cur = q.front();
        q.pop_front();
        for(int i=0; i < 4; i++){
            // up, right, down, left
            int nrow = cur.first + dx[i];
            int ncol = cur.second + dy[i];
            // boundry check
            if(nrow < 0 || nrow >= g.size() || ncol < 0 || ncol >= g[0].size()){
                continue;
            }

            if(g[nrow][ncol] == 1 && v[nrow][ncol] == 0){
                v[nrow][ncol] = 1;
                q.push_back(pair<int, int>{nrow, ncol});
            }
        }
    }
}


int main(){
    int n,m;
    cin >> n >> m;

    vector<vector<int>> graph(n,vector<int>(m,0));
    vector<vector<int>> visited(n,vector<int>(m,0));

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin >> graph[i][j];
        }
    }

     
    int count = 0;

    // for(int i=0;i<n;i++){
    //     for(int j=0;j<m;j++){
    //        if(visited[i][j] == 0 && graph[i][j] == 1){
    //             dfs(graph,visited,i,j);
    //             count++;
    //        }
    //     }
    // }


    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
           if(visited[i][j] == 0 && graph[i][j] == 1){
                bfs(graph,visited,i,j);
                count++;
           }
        }
    }

    cout << count << '\n';

    return 0;
}