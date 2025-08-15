#include <bits/stdc++.h>
#include "../TreeNode.h"
using namespace std;



vector<int> largestValues(TreeNode* root) {
    vector<int> res;
    if(root == nullptr) return res;
    
    deque<TreeNode*> q = {root};
    while(!q.empty()){
        int i = q.size();
        int max = INT_MIN;
        while(i--){
            TreeNode* cur = q.front();
            q.pop_front();

            max = cur->val > max ? cur-> val : max;

            if(cur->left != nullptr) q.push_back(cur->left);
            if(cur->right != nullptr) q.push_back(cur->right);
        }
        res.push_back(max);
    }

    return res;
}


int main(){
    TreeNode root(1);
    TreeNode left(2);
    TreeNode right(3);
    TreeNode left_right(4);
    TreeNode left_left(9);
    TreeNode right_left(5);

    left.right = &left_right;
    left.left = &left_left;
    right.left = &right_left;

    root.left = &left;
    root.right = &right;

    vector<int> res = largestValues(&root);
    for(int x : res){
        cout << x << " ";
    }
}