#include <bits/stdc++.h>
using namespace std;

int main(){
    multiset<int> s ={1,1,12,3,4,1,2,3,4,4,4,4,4};
    multimap<int, string> m;

    m.insert({1,"Sean"});
    m.insert({1,"Grace"});
    m.insert({2,"A"});
    m.insert({2,"B"});
    m.insert({2,"BB"});
    m.insert({2,"BA"});
    m.insert({3,"C"});

    for(int x : s){
        cout << x << " ";
    }

    cout << '\n';

    // auto up = s.upper_bound(2);
    // auto low = s.lower_bound(2);
    // cout << *up << '\n';
    // cout << *low << '\n';

    // auto r = s.equal_range(4);
    // for(auto i= r.first; i != r.second; i++){
    //     cout << *i << " ";
    // }

    cout << '\n';

    for(auto [k,v] : m){
        cout << k << " : " << v << '\n';
        if(k == 1) v="Bad";
    }

    auto up = m.upper_bound(2);
    auto low = m.lower_bound(2);
    for(auto i= low; i != up; i++){
        cout << i->first << " : " << i->second << '\n';
    }

    for(auto [k,v] : m){
        cout << k << " : " << v << '\n';
    }

    return 0;
}