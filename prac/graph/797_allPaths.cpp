#include <iostream>
#include <vector>
using namespace std;

// 100% beats

class Solution {
public:
    vector<vector<int>> paths;
    vector<int> path;
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
            vector<int> isVisited(graph.size(),0);
            dfs(graph,isVisited,0,graph.size()-1);
            return paths;
    }

    void dfs(const vector<vector<int>>& graph, const vector<int>& isVisited, int v, int n) {
        if(v == n ){
            paths.push_back(path);
            return;
        }

        for(int i=0; i<graph[v].size(); i++){
            if(v == 0){
                path.clear();
                path.push_back(v);
            }
            if(!isVisited[graph[v][i]]){
                path.push_back(graph[v][i]);
                dfs(graph,isVisited,graph[v][i],n);
                path.pop_back();
            }
        }
    }
};

int main() {
    Solution sol;

    // 建立圖：graph[i] 表示從節點 i 可以走到哪些節點
    vector<vector<int>> graph = {
        {1, 2},    // 0 -> 1, 2
        {3},       // 1 -> 3
        {3},       // 2 -> 3
        {}         // 3 是終點
    };

    vector<vector<int>> result = sol.allPathsSourceTarget(graph);

    // 印出所有路徑
    for (const auto& path : result) {
        for (int node : path) {
            cout << node << " ";
        }
        cout << endl;
    }

    return 0;
}
