#include <bits/stdc++.h>
#include "../TreeNode.h"
using namespace std;

Node* connect(Node* root) {
    if(root == nullptr) return root;
    
    queue<Node*> q;
    q.push(root);
    while(!q.empty()){
        int i = q.size();
        Node* cur;
        while(i--){
            cur = q.front();
            q.pop();
            if(!q.empty()){
                cur->next = q.front();
            }
            
            if(cur->left != nullptr) q.push(cur->left);
            if(cur->right != nullptr) q.push(cur->right);
        }
        cur->next = nullptr;
    }
    return root;
}

int main(){
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->left = new Node(6);
    root->right->right = new Node(7);
    
    Node* ans = connect(root);

    Node* l = ans;
    while(l != nullptr){
        Node* p = l;
        while(p != nullptr){
            cout<< p->val << " ";
            p = p->next;
        }
        cout << '\n';
        l = l->left;
    }
}