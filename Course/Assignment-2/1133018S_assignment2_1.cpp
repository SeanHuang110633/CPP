#include <iostream>
#include <vector>
using namespace std;

class DJS{
public:
    DJS(int n){
        size.resize(n,1);
        parents.resize(n);
        for(int i=0; i<n; i++){
            parents[i] = i;
        }
    }

    int Find(int val){
        if(parents[val] != val){
            return Find(parents[val]);
        }
        return parents[val];
    }

    void Union(int x, int y){
        int rootX = Find(x);
        int rootY = Find(y);
        if(rootX == rootY) return;
        // smaller is unioned into bigger
        if(size[rootX] >= size[rootY]){
            parents[rootY] = rootX;
            size[rootX] += size[rootY];
        }else{
            parents[rootX] = rootY;
            size[rootY] += size[rootX];
        }
    }

    int count(){
        int res =0;
        for(int i=0 ; i < 26; i++){
            if(Find(i) == i){
                res += size[i]-1;
            }
        }
        return res;
    }

private:
    vector<int> parents;
    vector<int> size;
};



int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n;
    string s;
    cin >> n >> s;

    DJS djs(26);

    for(int i=0; i<=(n-1)>>1; i++){
        int a = s[i]-'a';
        int b = s[n-1-i]-'a';
        if(a != b){
            djs.Union(a, b);
        }
    }

    cout << djs.count() << '\n';

    return 0;
}