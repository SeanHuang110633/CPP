#include <bits/stdc++.h>
using namespace std;


int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    list<int> ls;

    int n;
    cin >> n;
    while(n--){
        string op;
        cin >> op;
        if(op[0] == 'I'){
            int i;
            cin >> i;
            if(op[1] == 'H'){
                ls.push_front(i);
            }else if(op[1]== 'T'){
                ls.push_back(i);
            }
        }else if(op[0] == 'R'){
            if(ls.empty()) continue;
            if(op[1] == 'H'){
                ls.pop_front();
            }else if(op[1 == 'T']){
                ls.pop_back();
            }
        }else if(op[0]=='S'){
            int i;
            cin >> i;
            if(!ls.empty()){
                string res = "N";
                for(int x : ls){
                    if(x == i){
                        res = "Y";
                        break;
                    }   
                }
                cout << res <<'\n';
            }else{
                cout << "E" << '\n';
            }
        }else if (op[0] == 'O'){
            if(!ls.empty()){
                for(int x : ls){
                    cout << x << " ";  
                }
                cout << '\n';
            }else{
                cout << "E" << '\n';
            }
        }
    }

    return 0;
}