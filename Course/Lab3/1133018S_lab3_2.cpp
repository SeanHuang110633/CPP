#include <bits/stdc++.h>
using namespace std;

/*
  MergeSortTree class
  - tree: 每個節點存一個 vector<int>，代表該節點區間內的所有元素，且已經排序
  - n: 原始陣列長度
*/
struct MergeSortTree {
    int n;
    vector<vector<int>> tree;

    // 建構子：傳入原始陣列 vec
    MergeSortTree(const vector<int>& vec) {
        n = vec.size();
        tree.resize(4 * n);            // 4n 保證足夠空間存整棵樹
        build(1, 0, n - 1, vec);       // 從根節點開始建樹
    }

    // build: 建立節點 idx 負責 [l, r] 這個區間
    void build(int idx, int l, int r, const vector<int>& vec) {
        if (l == r) {
            // 葉節點：只有一個元素，直接塞進 tree[idx]
            tree[idx] = { vec[l] };
            return;
        }
        int m = (l + r) >> 1;
        // 先遞迴建立左、右子樹
        build(idx<<1,     l,   m, vec);
        build(idx<<1|1, m+1,   r, vec);
        // 合併左右子樹已排序的陣列 → 產生此節點的排序陣列
        auto &L = tree[idx<<1], &R = tree[idx<<1|1];
        tree[idx].resize(L.size() + R.size());
        merge(L.begin(), L.end(),
              R.begin(), R.end(),
              tree[idx].begin());
    }

    // query 外部呼叫介面：詢問 [ql, qr] 中有多少元素 < x
    int query(int ql, int qr, int x) {
        return query(1, 0, n - 1, ql, qr, x);
    }

    // query 遞迴函式：節點 idx 管理 [l, r]
    int query(int idx, int l, int r,
              int ql, int qr, int x) {
        // 1) 沒交集
        if (qr < l || r < ql) return 0;
        // 2) 完全包含
        if (ql <= l && r <= qr) {
            // 在 tree[idx]（已排序）中找第一個 >= x 的位置
            // index = lower_bound(...) - begin
            // 這個 index 就是小於 x 的個數
            auto &v = tree[idx];
            return int(lower_bound(v.begin(), v.end(), x) - v.begin());
        }
        // 3) 部分重疊 → 拆成左右子樹詢問
        int m = (l + r) >> 1;
        return query(idx<<1,     l,   m, ql, qr, x)
             + query(idx<<1|1, m+1,   r, ql, qr, x);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> A(n);
    for(int i = 0; i < n; i++){
        cin >> A[i];
    }

    // 1. 建立 Merge Sort Tree
    MergeSortTree mst(A);

    // 2. 處理每個查詢並輸出
    //    注意：題目可能給 1-based 的 l,r，這裡假設輸入已經是 0-based
    while(q--){
        int l, r, x;
        cin >> l >> r >> x;
        // 如果是 1-based 輸入，請改成： l--, r--;
        int ans = mst.query(l, r, x);
        cout << ans << "\n";
    }
    return 0;
}
