# include <bits/stdc++.h>
using namespace std;

int main(){
    multiset<int> s;
    s.insert(2);
    s.insert(2);
    s.insert(2);
    s.insert(1);
    s.insert(1);
    s.insert(3);

    auto a = s.equal_range(2);
    for(auto i= a.first; i != a.second; i++){
        cout << *i << " ";
    }

    char[] a = char[2];
    for(int i= 0; i<2; i++){
        cout << a[i] << endl;
    }

    return 0;
}