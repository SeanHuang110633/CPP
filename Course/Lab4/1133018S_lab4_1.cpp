#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct comp{
    bool operator()(const pair<int, int>& a, const pair<int,int>& b){
        if(a.first != b.first) {
            return a.first > b.first;
        }else{
            return a.second > b.second;
        }
    }
};


int main(){
    ios :: sync_with_stdio(false);
    cin.tie(0);

    int q;
    cin >> q;

    priority_queue<pair<int,int>,vector<pair<int,int>>,comp> heap;

    while(q--){
        int op;
        cin >> op;
        if(op == 1){
            int prio, pid;
            cin >> prio >> pid;
            pair<int, int> process = {prio, pid};
            heap.push(process);
        }else if(op == 2){
            pair<int, int> cur = heap.top();
            heap.pop();
            cout << cur.first <<" "<< cur.second << '\n';
        }else if( op == 3){
            cout << heap.size() << '\n'; 
        }
    }

    return 0;
}