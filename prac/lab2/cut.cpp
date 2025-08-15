#include <bits/stdc++.h>
using namespace std;

int main(){

    int n, L;
    cin >> n >> L;

    int r[n+1] = {};
    set<int> s = {0,L};

    long long sum = 0;
    
    for(int j=1 ; j<=n; j++){
        int x,i;
        cin >> x >> i;
        r[i] = x; 
    }

    for(int i=1; i<=n; i++){
        s.insert(r[i]);
        auto it = s.lower_bound(r[i]);
        it--;
        auto after = s.upper_bound(r[i]);
        sum += *after - *it;
    }

    cout <<sum << '\n';

    return 0;
}