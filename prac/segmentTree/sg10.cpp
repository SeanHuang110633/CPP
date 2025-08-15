#include <iostream>
#include <vector>
// #include <algorithm>

using namespace std;

struct SegmentTree{
    vector<int> t;
    vector<int> origin;
    int size;
    SegmentTree(const vector<int>& arr) {
        size = arr.size();
        t.resize(size*4);
        origin = arr;
        build(1,0,size-1);
    }

    void build(int idx, int l, int r){
        if(l == r){
            t[idx] = 1;
            return;
        }
        int m = (r+l) >> 1;
        build(idx*2, l,m);
        build(idx*2+1, m+1,r);
        t[idx] = t[idx*2]+t[idx*2+1]; 
    }

    void rm(int pos){
        qd(1,0,size-1,pos);
    }

    void qd(int idx, int l, int r, int pos){
        if(l == r){
            t[idx] = 0;
            return;
        }
        int m = (l+r) >> 1;
        if(pos <= m) qd(idx*2, l,m,pos);
        else qd(idx*2+1, m+1,r,pos);
        t[idx] = t[idx*2]+t[idx*2+1];
    }

    int kth(int idx, int l, int r, int k){
        if(l == r){
            return l;
        }
        int m = (l+r) >> 1;
        int left = t[idx*2];
        if(k <= left){
            return kth(idx*2, l,m,k);
        }else{
            return kth(idx*2+1,m+1,r,k-left);
        }
    }
};

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> arr(n);
    for(int i=0; i<n; i++){
        cin >> arr[i];
    }
    
    SegmentTree st(arr);
    vector<int> ans;
    for(int i=0; i<n; i++){
        int pos;
        cin >> pos;
        int idx = st.kth(1,0,n-1,pos);
        ans.push_back(arr[idx]);
        st.rm(idx);
    }

    for(int i : ans) cout << i << " ";
    return 0;
}