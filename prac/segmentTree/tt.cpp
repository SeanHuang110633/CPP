#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct comp {
    bool operator()(const pair<int, int>& a, const pair<int, int>& b){
        if(a.first != b.first){
            return  a.first > b.first;
        }else{
            return a.second > b.second;
        }
    }
};

int main(){
    int q;
    cin >> q;
    priority_queue<pair<int,int>, vector<pair<int,int>>, comp> pq;

    while(q--){
        int op;
        cin >> op;
        if(op == 1){
            int pri, pid;
            cin >> pri >> pid;
            pq.push({pri,pid});
        }else if(op == 2){
            auto& proccess = pq.top();
            cout << proccess.first << " " << proccess.second << '\n';
            pq.pop();
        }else{
            cout << pq.size() << '\n';
        }
    }

    return 0;

}