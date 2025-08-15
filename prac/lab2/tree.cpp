#include <bits/stdc++.h>
using namespace std;

vector<int> pre;
vector<int> in;

unordered_map<int ,int> m;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int v) : val(v), left(nullptr), right(nullptr){}
};

TreeNode* build(int preL, int preR, int inL, int inR){
    if(preL >= preR) return nullptr;

    // build root index
    TreeNode* root = new TreeNode(pre[preL]);
    // find cut point
    int cut = m[pre[preL]];

    int len = cut-inL;

    // cut left
    int preLL = preL+1;
    int preLR = preLL + len;
    int inLL = inL;
    int inLR = inL+len;

    // cut right
    int preRL = preLR;
    int preRR = preR;
    int inRL = inLR+1;
    int inRR = inR;

    root->left = build(preLL,preLR, inLL,inLR);
    root->right = build(preRL,preRR, inRL, inRR);

    return root;
}

void post(TreeNode* root){
    if(root == nullptr){
        return;
    } 
    post(root->left);
    post(root->right);
    cout << root->val << " ";
}


int main(){
    int n;
    cin >> n;
    pre.resize(n);
    in.resize(n);

    for(int i=0; i<n; i++){
        cin >> pre[i];
    }

    for(int i=0; i<n; i++){
        cin >> in[i];
        m[in[i]] = i;
    }

    TreeNode* tree = build(0,pre.size(), 0, in.size());

    post(tree);
    
    return 0;
}