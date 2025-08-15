#include <bits/stdc++.h>
using namespace std;

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v): val(v), left(nullptr), right(nullptr){}
    TreeNode(int v, TreeNode* l, TreeNode* r): val(v), left(l), right(r){}
};

vector<int> rightSideView(TreeNode* root) {
    vector<int> res;
    if(root == nullptr) return res;
    
    deque<TreeNode*> q = {root};
    while(!q.empty()){
        int i = q.size();
        TreeNode* leftSide;
        while(i--){
            leftSide = q.front();
            q.pop_front();
            if(leftSide->left != nullptr) q.push_back(leftSide->left);
            if(leftSide->right != nullptr) q.push_back(leftSide->right);
        }
        res.push_back(leftSide->val);
    }

    return res;
}


int main(){
    TreeNode root(1);
    TreeNode left(2);
    TreeNode right(3);
    TreeNode left_right(4);
    TreeNode right_left(5);

    left.right = &left_right;
    right.left = &right_left;

    root.left = &left;
    root.right = &right;

    vector<int> res = rightSideView(&root);
    for(int x : res){
        cout << x << " ";
    }
}