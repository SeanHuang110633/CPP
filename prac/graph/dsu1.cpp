#include <iostream>
#include <vector>

using namespace std;

struct DSU {
    vector<int> boss;
    vector<int> size;
    DSU(int n) {
        boss.resize(n);
        for(int i=0; i<n; i++){
            boss[i] = i;
        }
        size.resize(n,1);
    }

    int Find(int x){
        if(x != boss[x]) boss[x] = Find(boss[x]);
        return boss[x];
    }

    void Union(int x, int y, int& maxsize, int& com){
        int xb = Find(x);
        int yb = Find(y);
        if(xb == yb) return ;
        if(size[xb] < size[yb]) swap(xb,yb);
        boss[yb] = xb;
        size[xb] += size[yb];
        maxsize = max(maxsize,size[xb]);
        com--; 
    }
};


int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n,m;
    cin >> n >> m;
    DSU dsu(n);

    int COM = n;
    int MAX = 1;

    while(m--){
        int x,y;
        cin >> x >> y;
        x--, y--;

        
        dsu.Union(x,y,MAX,COM);
        
        
        cout << COM << " " << MAX <<'\n';
    }
    
}
