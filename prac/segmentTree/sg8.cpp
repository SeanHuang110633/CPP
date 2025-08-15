// Range Update Queries
// correct
#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> leaf; // 葉子上的原始值
    vector<long long> lazy; // 每個節點對其整段的增量（lazy 加值）

    SegTree(const vector<long long>& a) : n((int)a.size()) {
        leaf.assign(4*n, 0);
        lazy.assign(4*n, 0);
        build(1, 0, n-1, a);
    }

    void build(int idx, int l, int r, const vector<long long>& a){
        if(l == r){
            leaf[idx] = a[l];
            return;
        }
        int m = (l + r) >> 1;
        build(idx<<1, l, m, a);
        build(idx<<1|1, m+1, r, a);
        // 內節點不用合併 leaf，因為我們只做點查
    }

    // 區間加 u 到 [ql, qr]
    void range_add(int idx, int l, int r, int ql, int qr, long long u){
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr){
            lazy[idx] += u; // 命中整段，累加 lazy
            return;
        }
        int m = (l + r) >> 1;
        range_add(idx<<1,   l,   m, ql, qr, u);
        range_add(idx<<1|1, m+1, r, ql, qr, u);
    }

    // 查詢位置 pos 的值（沿途累加 carry）
    long long point_query(int idx, int l, int r, int pos, long long carry){
        if(l == r){
            return leaf[idx] + carry + lazy[idx];
        }
        carry += lazy[idx];
        int m = (l + r) >> 1;
        if(pos <= m) return point_query(idx<<1, l, m, pos, carry);
        else         return point_query(idx<<1|1, m+1, r, pos, carry);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; 
    if(!(cin >> n >> q)) return 0;
    vector<long long> a(n);
    for(int i=0;i<n;i++) cin >> a[i];

    SegTree st(a);
    while(q--){
        int op; cin >> op;
        if(op == 1){
            int a1,b; long long u;
            cin >> a1 >> b >> u;
            --a1; --b;
            st.range_add(1, 0, n-1, a1, b, u);
        }else{ // op == 2
            int k; cin >> k; --k;
            cout << st.point_query(1, 0, n-1, k, 0) << '\n';
        }
    }
    return 0;
}
