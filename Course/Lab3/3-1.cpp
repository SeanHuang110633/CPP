#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>

using namespace std;

struct SegmmentTree {
    int n;
    vector<int> tree;

    SegmmentTree(int arr_size) : n(arr_size), tree(4 * arr_size,0) {}

    void update(int pos, int val){
         doUdpate(1,0,n-1,pos,val);
    }

    void doUdpate(int idx, int l, int r, int pos, int val){
        if(l == r){
            tree[idx] = val;
            return;
        }
        int m = (l+r) >> 1;
        if(pos <= m) doUdpate(idx*2, l, m, pos, val);
        else doUdpate(idx*2+1, m+1, r, pos, val);
        tree[idx] = tree[idx*2] + tree[idx*2+1];
    }

    int query(int ql, int qr){
        return doQuery(1,0,n-1,ql,qr);
    }

    int doQuery(int idx, int l, int r, int ql, int qr){
        // out of boundry
        if( l > qr || r < ql){
            return 0;
        }
        // totally inside
        if(ql <= l && r <= qr){
            return tree[idx];
        }
        int m = (l+r) >> 1;
        int left = doQuery(idx*2, l, m, ql, qr);
        int right = doQuery(idx*2+1, m+1, r, ql, qr);
        return left + right;
    }
};



int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, q;
    cin >> n >> q;

    vector<int> arr(n);
    for(int i=0; i< n; i++){
        cin >> arr[i];
    }


    vector<vector<pair<int, int>>> querys(n);
    unordered_map<int, int> r;
    vector<int> ans(q);

    for(int i = 0; i < q; i++){
        int l, r;
        cin >> l >> r;
        --l; --r;
        querys[l].push_back({r, i});
    }

    // int i = 0;
    // while(q--){
    //     int a, b;
    //     cin >> a >> b;

    //     // offline
    //     a--;
    //     b--;
    //     querys[a].push_back(pair<int, int>{b,i});
    //     i++;
    // }

    SegmmentTree st(arr.size());
    for(int i = n-1; i >= 0; i--){
        if(r.count(arr[i])){
            st.update(r[arr[i]],0);
        }
        st.update(i,1);
        r[arr[i]] = i;

        for(auto& q : querys[i]){
            int right = q.first;
            int qid = q.second;
            int res = st.query(i,right);
            ans[qid] = res;
        }
    }

    for(int i : ans){
        cout << i << '\n';
    }

    return 0;
}