#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct tree {
    vector<vector<int>> t;
    int n;

    tree(int size){
        n = size;
        t.resize(size*4);
    }

    void build(int idx, int l, int r, vector<int>& arr){
        if(l==r){
            t[idx] = {arr[l]};
            return;
        }
        int m =(l+r) >> 1;
        build(idx*2, l, m, arr);
        build(idx*2+1, m+1, r, arr);
        vector<int>& left = t[idx*2];
        vector<int>& right = t[idx*2+1];
        t[idx].resize(left.size()+right.size());
        merge(left.begin(), left.end(),right.begin(),right.end(),t[idx].begin());
    }

    int query(int idx, int l, int r, int ql, int qr, int x){
        if(l>qr || ql>r) return 0;
        if(ql <= l && r <= qr){
            vector<int>& cur = t[idx];
            int res = int(lower_bound(cur.begin(), cur.end(),x) - cur.begin());
            return res;
        }
        int m = (l+r)>>1;
        return query(idx*2,l,m,ql,qr,x) + query(idx*2+1,m+1,r,ql,qr,x);
    }
};


int main(){
    int n,q;
    cin >> n >> q;

    vector<int> arr(n);
    for(int i=0; i<n; i++){
        cin >> arr[i];
    }

    tree st(n);
    st.build(1,0,n-1,arr);

    while(q--){
        int l, r, x;
        cin >> l >> r >> x;
        cout << st.query(1,0,n-1,l,r,x) << '\n';
    }

    return 0;
}