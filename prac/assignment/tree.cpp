#include <bits/stdc++.h>
using namespace std;

unordered_map<string, int> m;

vector<string> pre;
vector<string> in;
vector<string> post;


bool check(int preL, int preR, int inL, int inR, int postL, int postR){
    if(preL >= preR){
        return true;
    }

    if(pre[preL] != post[postR-1]) return false;

    int cut = m[pre[preL]];

    int len = cut - inL;
    // left
    // pre
    int preLL = preL + 1;
    int preLR = preLL + len;
    // in 
    int inLL = inL;
    int inLR = inL + len;
    //post
    int postLL = postL;
    int postLR = postLL + len;

    // right
    // pre
    int preRL = preLR;
    int preRR = preR;
    // in 
    int inRL = inLR + 1;
    int inRR = inR;
    //post
    int postRL = postLR;
    int postRR = postR - 1;

    bool left = check(preLL,preLR,inLL,inLR,postLL,postLR);
    if(!left) return false;

    bool right = check(preRL,preRR,inRL,inRR,postRL,postRR);
    return right;
}

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;

        pre.resize(n);
        in.resize(n);
        post.resize(n);

        for(int i=0; i<n; i++){
            cin >> pre[i];
        }
        
        for(int i=0; i<n; i++){
            cin >> in[i];
        }
        
        for(int i=0; i<n; i++){
            cin >> post[i];
        }


        m.clear();
        for (int i = 0; i < n; i++) {
            m[in[i]] = i;
        }

        bool res = check(0,pre.size(),0,in.size(),0,post.size());
        
        if(res){
            cout << "yes" << '\n';
        }else{
            cout << "no" <<'\n';
        }
    }

    return 0;
}