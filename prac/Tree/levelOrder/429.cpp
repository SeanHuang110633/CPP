# include <bits/stdc++.h>

using namespace std;

class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}

    Node(int _val) {
        val = _val;
    }

    Node(int _val, vector<Node*> _children) {
        val = _val;
        children = _children;
    }
};


vector<vector<int>> levelOrder(Node* root) {
    vector<vector<int>> res;
    if(root == nullptr) return res;
    
    deque<Node*> q = {root};
    while(!q.empty()){
        int i = q.size();
        vector<int> v;
        while(i--){
            Node* cur = q.front();
            q.pop_front();
            v.push_back(cur->val);
            for(Node* n : cur->children){
                q.push_back(n);
            }
        }
        res.push_back(v);
    }
    return res;
}


int main(){
    
}