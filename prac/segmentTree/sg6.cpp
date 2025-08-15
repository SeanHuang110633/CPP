#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> tree;
    SegTree(int n) : n(n), tree(4*n, 0) {}

    void update(int idx, int l, int r, int pos, int diff) {
        if (l == r) {
            tree[idx] += diff;
            return;
        }
        int mid = (l + r) / 2;
        if (pos <= mid) update(idx*2, l, mid, pos, diff);
        else update(idx*2+1, mid+1, r, pos, diff);
        tree[idx] = tree[idx*2] + tree[idx*2+1];
    }

    int query(int idx, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return tree[idx];
        int mid = (l + r) / 2;
        return query(idx*2, l, mid, ql, qr) +
               query(idx*2+1, mid+1, r, ql, qr);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> arr(n);
    vector<tuple<char,long long,long long>> queries; 
    vector<long long> allVals; 

    // 讀初始薪水
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        allVals.push_back(arr[i]);
    }

    // 讀查詢，並收集所有可能的值以便壓縮
    for (int i = 0; i < q; i++) {
        char op;
        long long a, b;
        cin >> op >> a >> b;
        queries.push_back({op, a, b});
        if (op == '!') {
            allVals.push_back(b); // 新薪水
        } else {
            allVals.push_back(a);
            allVals.push_back(b);
        }
    }

    // 值域壓縮
    sort(allVals.begin(), allVals.end());
    allVals.erase(unique(allVals.begin(), allVals.end()), allVals.end());

    auto getId = [&](long long x) {
        return int(lower_bound(allVals.begin(), allVals.end(), x) - allVals.begin()) + 1;
    };

    int M = allVals.size();
    SegTree st(M);

    // 初始化 Segment Tree
    for (int i = 0; i < n; i++) {
        int id = getId(arr[i]);
        st.update(1, 1, M, id, 1);
    }

    // 處理查詢
    for (auto &[op, a, b] : queries) {
        if (op == '!') {
            int pos = int(a) - 1; // 員工編號
            int oldId = getId(arr[pos]);
            int newId = getId(b);
            st.update(1, 1, M, oldId, -1);
            st.update(1, 1, M, newId, 1);
            arr[pos] = b;
        } else {
            int idL = getId(a);
            int idR = getId(b);
            cout << st.query(1, 1, M, idL, idR) << "\n";
        }
    }

    return 0;
}
