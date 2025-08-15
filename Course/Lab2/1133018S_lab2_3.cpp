#include <bits/stdc++.h>
using namespace std;



int main(){
    multiset<int> ms;
    unordered_map<int, int> cnt;

    int n;
    cin >> n;
    while(n--){
        char op;
        int val;
        cin >> op >> val;
        if(op == 'I'){
            ms.insert(val);
            cnt[val]++;
            cout << cnt.size() << '\n'; 
        }else if(op == 'D'){
            auto it = ms.find(val);
            if(it != ms.end()){
                ms.erase(it);
                cnt[val]--;
                if(cnt[val] == 0){
                    cnt.erase(val);
                }
            }
            cout << cnt.size() << '\n';
        }else if(op == 'C'){
            cout << ms.count(val) << '\n';
        }else if(op == 'L'){
            auto it = ms.lower_bound(val);
            if(it != ms.end()) cout << *it << '\n';
            else cout << -1 << '\n';
        }else if(op == 'U'){
            auto it = ms.upper_bound(val);
            if(it != ms.end()) cout << *it << '\n';
            else cout << -1 << '\n';
        }
    }

    return 0;
}