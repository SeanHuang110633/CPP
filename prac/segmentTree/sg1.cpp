#include <iostream>
#include <vector>

using namespace std;

struct segmentTree{
    int n;
    vector<int> st;
    segmentTree(int size) : n(size), st(4*n){}

    void build(int idx, int l, int r, vector<int>& arr){
        if(l == r){
            st[idx] = arr[l];
            return;
        }
        int m= (l+r) >> 1;
        build(idx*2,l,m,arr);
        build(idx*2+1,m+1,r,arr);
        st[idx] = max(st[idx*2],st[idx*2+1]);
    }

    int dq(int val){
        return doDQ(1,0,n-1,val);
    }

    int doDQ(int idx, int l, int r, int val){
        if(val > st[idx]) return 0;
        if(l == r){
            st[idx]-= val;
            return l+1;
        }
        int m = (l+r) >> 1;
        int ans = 0;
        if(val <= st[idx*2]){
            ans = doDQ(idx*2, l, m, val);
        }else{
            ans = doDQ(idx*2+1, m+1, r, val);
        }
        st[idx] = max(st[idx*2], st[idx*2+1]);
        return ans;
    }
};

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n,m;
    cin >> n >> m;
    vector<int> depots(n);
    vector<int> ferries(m);
    for(int i=0; i<n;i++){
        cin>>depots[i];
    }

    for(int i=0; i<m;i++){
        cin>>ferries[i];
    }

    segmentTree st(n);
    st.build(1,0,n-1,depots);

    for(int i : ferries){
        int ans = st.dq(i);
        cout << ans << " "; 
    }

    return 0;
}
