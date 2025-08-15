#include <bits/stdc++.h>
using namespace std;

int main(){

    multiset<int> s;
    unordered_map<int, int> m;

    int n;
    cin >> n;
    while(n--){
        string op;
        int x;
        cin >> op >> x;
        if(op == "I"){
            s.insert(x);
            m[x]++;
            cout << " SIZE : "<< m.size() << '\n';
        }else if(op == "D"){
            if(s.count(x)){
                auto it = s.find(x);
                s.erase(it);
                m[x]--;
                if(m[x] == 0){
                    m.erase(x);
                }
            }
            cout << " SIZE : "<< m.size() << '\n';
        }else if(op == "C"){
            if(s.count(x)){
                cout << " COUNT : "<< m[x] << '\n';
            }else{
                cout << " COUNT-NONE : "<< 0 << '\n';
            }
        }else if(op == "L"){
            auto it = s.lower_bound(x);
            if(it == s.end()){
                cout << -1 << '\n';
            }else{
                cout << *it << '\n';
            }
        }else if(op == "U"){
            auto it = s.upper_bound(x);
            if(it == s.end()){
                cout << -1 << '\n';
            }else{
                cout << *it << '\n';
            }
        }
    }

    return 0;
}