#include <bits/stdc++.h>
using namespace std;


vector<string> pre, inord, post;
unordered_map<string,int> inPos;


bool check(int preL, int preR, int inL, int inR, int postL, int postR) {
    // 終止條件
    if (preL > preR) return true;
    // preorder首個元素就是root
    string root = pre[preL];
    // 在inorder中找root的index
    int mid = inPos[root];
    //左子樹節點數(左子陣列長度)
    int leftSize  = mid - inL;
    // 右子樹節點數(右子陣列長度)  
    int rightSize = inR - mid;      

    // prune:左右子樹若非空，檢查preorder首元素與postorder尾元素是否相同，不同就不對
    if (leftSize > 0) {
        // preorder 左子樹首 = pre[preL+1]
        // postorder 左子樹尾 = post[postL + leftSize - 1]
        if (pre[preL+1] != post[postL + leftSize - 1])
            return false;
    }
    if (rightSize > 0) {
        // preorder 右子樹首 = pre[preL + leftSize + 1]
        // postorder 右子樹尾 = post[postR - 1]
        if (pre[preL + leftSize + 1] != post[postR - 1])
            return false;
    }

    // 遞迴檢查左子樹與右子樹
    bool leftOK = check(
        preL + 1,
        preL + leftSize,
        inL,
        mid - 1,
        postL,
        postL + leftSize - 1
    );

    if (!leftOK) return false;

    bool rightOK = check(
        preL + leftSize + 1,
        preR,
        mid + 1,
        inR,
        postL + leftSize,
        postR - 1
    );

    return rightOK;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        pre.resize(n);
        inord.resize(n);
        post.resize(n);
        for (int i = 0; i < n; i++) cin >> pre[i];
        for (int i = 0; i < n; i++) cin >> inord[i];
        for (int i = 0; i < n; i++) cin >> post[i];

        // 清空前一次的資料
        inPos.clear();
        inPos.reserve(n);
        for (int i = 0; i < n; i++) {
            inPos[inord[i]] = i;
        }

        bool ok = check(0, n-1, 0, n-1, 0, n-1);
        cout << (ok ? "yes\n" : "no\n");
    }
    return 0;
}
