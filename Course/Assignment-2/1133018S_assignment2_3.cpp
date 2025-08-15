#include <iostream>
#include <vector>
// #include <algorithm>

using namespace std;

struct SegmentTree{
    vector<int> tree;
    vector<int> origin;
    int size;
    SegmentTree(const vector<int>& arr) {
        size = arr.size();
        tree.resize(size*4);
        origin = arr;
        build(1,0,size-1);
    }

    void build(int idx, int l, int r){
        if(l == r){
            tree[idx] = origin[l];
            return;
        }
        int m = (r+l) >> 1;
        build(idx*2, l,m);
        build(idx*2+1, m+1,r);
        tree[idx] = max(tree[idx*2], tree[idx*2+1]);
    }

    int spot(int val){
        return qd(1,0,size-1,val);
    }

    int qd(int idx, int l, int r, int val){
        if(tree[idx] < val) return 0;

        if(l == r){
            tree[idx] = tree[idx]-val;
            return l+1;
        }

        int m = (l+r)>>1;
        int left = qd(idx*2, l,m,val);
        if(left == 0){
            int right = qd(idx*2+1, m+1,r,val);
            tree[idx] = max(tree[idx*2], tree[idx*2+1]);
            return right;
        }else{
            tree[idx] = max(tree[idx*2], tree[idx*2+1]);
            return left;
        }
    }
};

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<int> depots(n);
    for(int i=0; i<n; i++){
        cin >> depots[i];
    }
    vector<int> ferries(m);
    for(int i=0; i<m; i++){
        cin >> ferries[i];
    }

    SegmentTree st(depots);

    for(int i : ferries){
        cout << st.spot(i) << " ";
    }

    return 0;
}