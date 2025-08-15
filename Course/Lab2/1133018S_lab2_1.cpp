# include <bits/stdc++.h>
using namespace std;

unordered_map<int,int> m;

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v, TreeNode* l, TreeNode* r) : val(v), left(l), right(r){}
    TreeNode(int v) : val(v), left(nullptr), right(nullptr){}
};

TreeNode* builder(const vector<int>& pre, const vector<int>& in, int preL, int preR, int inL, int inR){
    // reach leaf nodes
    if(preL >= preR) return nullptr;

    // decide roots
    TreeNode* root = new TreeNode(pre[preL]);

    // cut in
    // 0. find root index in inorder
    int i = m[root->val];
    // 1. cut left
    int in_left_left = inL; // 2
    int in_left_right = i; // 0
    // 2. right
    int in_right_left = i+1; // 1 
    int in_right_right = inR; // 3

    // cut pre
    // 1. cut left
    int pre_left_left = preL+1;  // 4
    int pre_left_right = preL+1+(i-inL); // 2
    // 2. right
    int pre_right_left = preL+1+(i-inL); // 2
    int pre_right_right = preR;  // 4

    root->left = builder(pre,in, pre_left_left, pre_left_right, in_left_left, in_left_right);
    root->right = builder(pre,in, pre_right_left, pre_right_right, in_right_left, in_right_right);

    return root;
}

TreeNode* build(const vector<int>& pre, const vector<int>& in){
    if(pre.empty() && in.empty()){
        cout << "empty tree !";
        return nullptr;
    }

    if(pre.empty() || in.empty()){
        cout << "can not build a tree !";
        return nullptr;
    }
    
    if(pre.size() != in.size()){
        cout << "can not build a tree !";
        return nullptr;
    }

    TreeNode* res = builder(pre, in, 0, pre.size(), 0, in.size());
    return res;
}


// cout postorder
void postorder(TreeNode* tree){
    if(tree == nullptr){
        return;
    }
    postorder(tree->left);
    postorder(tree->right);
    cout << tree -> val << " ";
}

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector<int> preorder(n);
    vector<int> inorder(n);
    for(int i =0; i< n; i++){
        cin >> preorder[i];
    }

    // initialize map
    for(int i =0; i< n; i++){
        cin >> inorder[i];
        m[inorder[i]] = i;
    }

    TreeNode* tree = build(preorder, inorder);
    postorder(tree);
    return 0;
}