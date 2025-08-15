#include <bits/stdc++.h>
using namespace std;

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v): val(v), left(nullptr), right(nullptr){}
    TreeNode(int v, TreeNode* l, TreeNode* r): val(v), left(l), right(r){}
};

// pre
void iterator_pre(TreeNode* root){
    // 用stack
    if(root == nullptr){
        return;
    }

    stack<TreeNode*> stack;
    stack.push(root);
    while(!stack.empty()){
        TreeNode* curr = stack.top();
        stack.pop();
        cout << curr->val << " ";
        if(curr->right){
            stack.push(curr->right);
        }
        if(curr->left){
            stack.push(curr->left);
        }
    }
}

// post
void iterator_post(TreeNode* root){
    // 用stack
    if(root == nullptr){
        return;
    }

    stack<TreeNode*> stack;
    stack.push(root);
    while(!stack.empty()){
        TreeNode* curr = stack.top();
        stack.pop();
        cout << curr->val << " ";
        if(curr->right){
            stack.push(curr->right);
        }
        if(curr->left){
            stack.push(curr->left);
        }
    }
}

// inorder
void iterator_in(TreeNode* root){
    if(root == nullptr) return;

    stack<TreeNode*> s;
    s.push(root);

    while(!s.empty()){
        TreeNode* cur = s.top();
        if(cur != nullptr){
            s.pop();

            if(cur->right != nullptr) s.push(cur->right);

            s.push(cur);
            s.push(nullptr);

            if(cur->left != nullptr) s.push(cur->left);
        }else{
            s.pop();
            TreeNode* node = s.top();
            s.pop();
            cout << node->val << " ";
        }
    }
}

void recurrsive(TreeNode* root){
    if(root == nullptr) return;

    cout << root->val;
    recurrsive(root->left);
    recurrsive(root->right);
}


// level order
void level_order(TreeNode* root){
    if(root == nullptr) return;

    deque<TreeNode*> q;
    q.push_back(root);
    while(!q.empty()){
        TreeNode* cur = q.front();
        q.pop_front();
        cout << cur->val << " ";
        if(cur->left != nullptr) q.push_back(cur->left);
        if(cur->right != nullptr) q.push_back(cur->right);
    }
}

vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> res;
    if(root == nullptr) return res;
    
    deque<TreeNode*> q ={root};
    while(!q.empty()){
        int i = q.size();
        vector<int> v;
        cout << "this level : " << i << '\n';
        while(i--){
            TreeNode* cur = q.front();
            q.pop_front();
            v.push_back(cur->val);
            if(cur->left != nullptr) q.push_back(cur->left); 
            if(cur->right != nullptr) q.push_back(cur->right); 
        }
        res.push_back(v);
    }
    // reverse(res.begin(), res.end());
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

    // iterator
    // iterator_pre(&root);
    // cout << '\n';
    // iterator_in(&root);


    // cout << '\n';
    // // recurrsive
    // recurrsive(&root);

    // cout << '\n';

    // // level
    // level_order(&root);

    vector<vector<int>> res = levelOrder(&root);

    for(vector<int> x : res){
        for(int y : x){
            cout << y << " ";
        }
        cout << '\n';
    }
    
}