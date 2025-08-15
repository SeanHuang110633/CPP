#include <iostream>
#include <vector>

using namespace std;

struct Dsu{
    vector<int> boss;
    Dsu(int size) {
        boss.resize(size);
        for(int i=0; i<size; i++){
            boss[i] = i;
        }
    }

    int Find(int x){
        if(boss[x] != x) return Find(boss[x]);
        return x;
    }

    void Union(int x, int y){
        int xb = Find(x);
        int yb = Find(y);
        if(xb == yb) return;
        if(xb < yb){
            boss[yb] = xb;
        }else{
            boss[xb] = yb;
        }
    }
};

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n,m;
    cin >> n >> m;

    vector<int> cities(n);
    for(int i =0; i<n; i++){
        cities[i] = i;
    }
    Dsu dsu(n);

    while(m--){
        int i,j;
        cin >> i >> j;
        i--;
        j--;
        dsu.Union(i,j);
    }

    vector<int> res;
    for(int i = 0; i<n; i++){
        if(dsu.boss[i] == i){
            res.push_back(i+1);
        }
    }

    cout << res.size()-1 << '\n';
    for(int i=1; i< res.size(); i++){
        cout << res[0] << " " << res[i] << '\n';
    }

    return 0;
}