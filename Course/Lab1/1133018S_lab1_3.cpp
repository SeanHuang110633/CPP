#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    list<int> li;
    // operations number
    int n;
    cin >> n;
    for(int i=1; i<= n ;i++){
        string op;
        cin >> op;
        int x;
        if(op == "IH"){          
            cin >> x;
            li.push_front(x);
        }
        else if(op == "IT"){
            cin >> x;
            li.push_back(x);
        }
        else if(op == "RH"){
            if(li.empty()){
                continue;
            }
            li.pop_front();
        }
        else if(op == "RT"){
            if(li.empty()){
                continue;
            }
            li.pop_back();
        }
        else if( op == "S"){
            int x;
            cin >> x;
            if(li.empty()){
                cout << "E\n";;
                continue;
            }
            string found = "N";
            for(int t : li){
                if(x==t){
                    found = "Y";
                    break;
                }
            }
            cout << found << '\n';
        }else if(op == "O"){
            if(li.empty()){
                cout << "E\n";
                continue;
            }
            for(auto it = li.begin(); it != li.end(); ++it){
                if(it != li.begin()) cout << " ";
                cout << *it;
            }
            cout << '\n';
        }else {
            cout << "wrong input !!!" << '\n';
            continue;
        }
    }
    return 0;
}