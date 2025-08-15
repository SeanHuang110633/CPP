#include <bits/stdc++.h>
using namespace std;

struct SegmentTree {
    int n;
    vector<int> st;
    SegmentTree(int _n): n(_n), st(4*_n, 0) {}

    // 在位置 pos 設為 val（0 或 1）
    void update(int idx, int l, int r, int pos, int val) {
        // 到達葉節點時
        if (l == r) {
            st[idx] = val;
            return;
        }
        int m = (l + r) >> 1;
        if (pos <= m) update(idx*2, l, m, pos, val);
        else          update(idx*2+1, m+1, r, pos, val);
        // 每次更新完左右子節點後，回到上層，把這個節點的值更新為左右子節點的總和。
        // 在這題中，這個總和代表「目前這個區間內有多少個不同的數字
        st[idx] = st[idx*2] + st[idx*2+1];
    }
    void update(int pos, int val) { update(1, 0, n-1, pos, val); }

    // 查詢區間 [ql, qr] 的總和
    int query(int idx, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        // 如果這個節點的區間 [l, r] 完全落在查詢區間 [ql, qr] 裡，
        // 說明你可以整段拿來用，
        // 不需要再拆開去子節點查詢，直接回傳 st[idx] 就好。
        if (ql <= l && r <= qr) return st[idx];
        int m = (l + r) >> 1;
        return query(idx*2,   l,   m, ql, qr)
             + query(idx*2+1, m+1, r, ql, qr);
    }
    int query(int l, int r) {
        if (l > r) return 0;
        return query(1, 0, n-1, l, r);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> arr(n);
    for(int i = 0; i < n; i++) 
        cin >> arr[i];

    // queries_by_left[i] 裡存所有左端點 = i 的查詢(右端點, 原始索引)
    vector<vector<pair<int,int>>> queries_by_left(n);
    for(int i = 0; i < q; i++){
        int l, r;
        cin >> l >> r;
        --l; --r;
        queries_by_left[l].push_back({r, i});
    }

    SegmentTree st(n);
    unordered_map<int,int> last_pos;
    vector<int> answer(q);

    // 從右往左掃描
    for(int i = n-1; i >= 0; i--){
        int v = arr[i];
        // 如果之前出現過，就把舊位置在線段樹上清掉
        if (last_pos.count(v)) {
            st.update(last_pos[v], 0);
        }
        // 把目前位置標記為「存在一個新值」
        last_pos[v] = i;
        st.update(i, 1);

        // 處理所有左端點為 i 的查詢
        for (auto &qr : queries_by_left[i]) {
            int r = qr.first, idx = qr.second;
            answer[idx] = st.query(i, r);
        }
    }

    // 輸出答案（保持原查詢順序）
    for(int i = 0; i < q; i++){
        cout << answer[i] << "\n";
    }
    return 0;
}
