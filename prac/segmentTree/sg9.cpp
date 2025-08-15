// Distinct Values Queries 
#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>

using namespace std;
using int64 = long long;

struct segTree{
    vector<int64> t;
    int n;
    segTree(int size) : t(size*4), n(size) {}

    int query(int idx, int l ,int r, int ql, int qr){
        if(qr< l || r < ql) return 0;
        if(ql <= l && r <= qr) {
            return t[idx];
        }
        int m =(l+r)>>1;
        int left = query(idx*2,l,m,ql,qr);
        int right = query(idx*2+1,m+1,r,ql,qr);
        return left + right;
    }

    void update(int idx, int l, int r, int pos, int val){
        if(l == r){
            t[idx] = val;
            return;
        }
        int m =(l+r)>>1;
        if(pos <=m) update(idx*2,l,m,pos,val);
        else update(idx*2+1,m+1,r,pos,val);
        t[idx] = t[idx*2]+t[idx*2+1];
    }
};


int main(){
    int n, q;
    cin >> n >> q;
    vector<int64> arr(n);
    for(int i=0; i<n;i++){
        cin >> arr[i];
    }

    map<int,vector<pair<int,int>>> off;
    for(int i=0; i<q; i++){
        int a, b;
        cin >> a >> b;
        a--,b--;
        off[a].push_back({b,i});
    }

    vector<int> ans(q);
    unordered_map<int, int> um;

    segTree st(arr.size());

    for(int i=n-1; i>=0; i--){
        int cur = arr[i];
        if(um.count(cur) != 0){
            st.update(1,0,n-1,um[cur],0);
        }
        um[cur] = i;
        st.update(1,0,n-1,i,1);

        if(off.count(i) != 0){
            vector<pair<int, int>>& q = off[i];
            for(auto& qq : q){
                int res = st.query(1,0,n-1,i,qq.first);
                ans[qq.second] = res;
            }
        }
    }

    for(int i : ans) cout << i << '\n';

    return 0;
}


