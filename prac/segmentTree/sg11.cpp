#include <iostream>
#include <vector>

using namespace std;

struct segTree{
    vector<int> t;
    int n;
    segTree(int size):t(size*4), n(size){}

    void build(int idx, int l, int r, vector<int>& arr){
        if(l == r){
            t[idx] = arr[l];
            return;
        }
        int m = (l+r)>>1;
        build(idx*2, l, m, arr);
        build(idx*2+1, m+1, r, arr);
        t[idx] = max(t[idx*2] , t[idx*2+1]);
    }

    int dp(int idx, int l, int r, int val){
        if(t[idx] < val) return 0;

        if(l == r){
            t[idx]-=val;
            return l+1;
        }

        int m = (l+r) >> 1;
        int leftRooms = t[idx*2];
        int res = 0;
        if(val <= leftRooms) res = dp(idx*2, l, m, val);
        else res = dp(idx*2+1, m+1, r, val);
        t[idx] = max(t[idx*2] , t[idx*2+1]);
        return res;
    }
};


int main(){

    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n,m;
    cin >> n >> m;
    vector<int> ht(n);
    vector<int> gu(n);
    for(int i=0; i<n; i++){
        cin >> ht[i];
    }
    for(int i=0; i<m; i++){
        cin >> gu[i];
    }

    segTree st(n);
    st.build(1,0,n-1,ht);
    for(int i=0; i<m ;i++){
        int need = gu[i];
        int find = st.dp(1,0,n-1,need);
        cout << find << " ";
    }

}