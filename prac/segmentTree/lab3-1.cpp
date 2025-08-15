#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

struct segmentTree {
    vector<int> st;
    int n;
    segmentTree(const vector<int> &arr){
        n = arr.size();
        st.resize(arr.size()*4);
    }

    void update(int idx, int l ,int r, int pos, int val){
        if(l == r){
            st[idx] = val;
            return;
        }

        int m = (l+r) >> 1;
        if(pos <= m) update(idx*2, l, m, pos, val);
        else update(idx*2+1, m+1, r, pos, val);
        st[idx] = st[idx*2] + st[idx*2+1];
    }

    int query(int idx, int l ,int r, int ql, int qr){
        if(l>qr || r < ql) return 0;
        if(ql <= l && r <= qr ) return st[idx];
        int m = (l+r) >> 1;
        return query(idx*2, l, m, ql, qr) + query(idx*2+1, m+1, r, ql, qr);
    }

    int doQuery(int ql, int qr){
        return query(1,0,n-1,ql,qr);
    }

    void doUpdate(int pos, int val){
        update(1,0,n-1,pos,val);
    }
};

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n,q;
    cin >> n >> q;

    vector<int> arr(n);
    vector<vector<pair<int,int>>> lefts(n);
    for(int i=0; i<n; i++){
        cin >> arr[i];
    }

    for(int i=0; i<q; i++){
        int l,r;
        cin >> l >> r;
        l--;
        r--;
        lefts[l].push_back({r,i});
    }

    unordered_map<int, int> record;
    vector<int> ans(q);

    segmentTree st(arr);

    for(int i=n-1; i>=0; i--){
        int cur = arr[i];
        if(record.count(cur)){
            st.doUpdate(record[cur],0);
        }
        record[cur] = i;
        st.doUpdate(i,1);

        for(auto& p : lefts[i]){
            int right = p.first;
            int index = p.second;
            int res = st.doQuery(i,right);
            ans[index] = res;
        }
    }

    for(int i : ans){
        cout << i << '\n';
    }

    return 0;
}