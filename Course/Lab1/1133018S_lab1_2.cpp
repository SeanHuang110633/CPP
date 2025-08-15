#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> friends(n);

    // build the friendship
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        friends[u].push_back(v);
        friends[v].push_back(u);
    }

    // show the friend lists
    for (int i = 0; i < n; ++i) {
        cout << i << ":";
        if (!friends[i].empty()) {
            sort(friends[i].begin(), friends[i].end());
            for (int f : friends[i]) {
                cout << " " << f;
            }
        }
        cout << "\n";
    }

    return 0;
}
