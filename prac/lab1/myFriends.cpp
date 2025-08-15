#include <bits/stdc++.h>
using namespace std;

int main() {
    int n,m;
    cin >> n >> m;
    vector<vector<int>> r(n);

    while(m--){
        int u, v;
        cin >> u >> v;
        r[u].push_back(v);
        r[v].push_back(u);
    }

    for(int i = 0; i<n; i++){
        cout << i << " : " ;
        sort(r[i].begin(), r[i].end());
        for(int x : r[i]){
            cout << x << " ";;
        }
        cout << '\n';
    }

    return 0;
}