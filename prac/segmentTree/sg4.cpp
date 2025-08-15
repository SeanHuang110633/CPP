#include <iostream>
#include <vector>

using namespace std;

struct segT{
    vector<long long> t;
    int n;
    segT(int size) : t(size*4), n(size) {}

    void build(int idx, int l, int r, const vector<long long>& arr){
        if(l == r){
            t[idx] = arr[l];
            return;
        }
        int m = (l+r) >> 1;
        build(idx*2, l, m, arr);
        build(idx*2+1, m+1, r, arr);
        t[idx] = t[idx*2] + t[idx*2+1];
    }

    long long query(int idx, int l, int r, int ql, int qr){
        if(l>qr || r<ql) return 0;
        if(ql <= l && r <= qr) return t[idx];
        int m = (l+r) >> 1;
        long long left = query(idx*2, l, m, ql,qr);
        long long right = query(idx*2+1, m+1, r,ql,qr);
        return left + right;
    }

    void update(int idx, int l, int r, int pos, long long val){
        if(l == r){
            t[idx] = val;
            return;
        }
        int m = (l+r)>>1;
        if(pos <= m) update(idx*2, l, m, pos, val);
        else update(idx*2+1, m+1, r, pos, val);
        t[idx] = t[idx*2] + t[idx*2+1];
    }
};

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n,q;
    cin >> n >> q;
    vector<long long> arr(n);
    for(int i=0; i<n; i++){
        cin >> arr[i];
    } 
    segT st(n);
    st.build(1,0,n-1,arr);
    while(q--){
        int op;
        cin >> op;
        if(op == 1){
            int pos;
            long long val;
            cin >> pos >> val;
            pos--;
            st.update(1,0,n-1,pos,val);
        }else{
            int a,b;
            cin >> a >>b;
            a--;
            b--;
            cout << st.query(1,0,n-1,a,b) << '\n';
        }
    }
    return 0;
}
