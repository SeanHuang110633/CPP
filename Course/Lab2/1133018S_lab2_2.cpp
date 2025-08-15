#include <bits/stdc++.h>
using namespace std;

int main (){
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n,L;
    cin >> n >> L;

    set<int> s = {0,L};
    long long res = 0;

    map<int, int> m;
    for(int i= 1; i<=n; i++){
        int x, t;
        cin >> x >> t;
        m[t] = x;
    }

    for (auto it = m.begin(); it != m.end(); ++it) {
        auto up  = s.upper_bound(it->second);
        auto low = prev(up);
        res = res + *up - *low;
        s.insert(it->second);
    }

    cout << res << endl;
    return 0;
}