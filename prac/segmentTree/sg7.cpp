// Range Update Queries
// wrong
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
        // t[idx] = t[idx*2] + t[idx*2+1];
        t[idx] = 0;
    }

    long long query(int idx, int l, int r, int pos, int udv){
        if(l == r) {
            // cout << "add :" << udv <<'\n';
            // cout << "now :" << t[idx] <<'\n';
            return t[idx]+udv;
        }
        int m = (l+r) >> 1;
        udv = t[idx];
        if(pos <= m){
            return query(idx*2, l, m, pos,udv);
        }else{
            return query(idx*2+1, m+1, r,pos, udv);
        }
    }

    void update(int idx, int l, int r, int ul, int ur, long long val){
        if(r < ul || l>ur) return;
        if(l == r){
            // cout << "update single\n";
            // cout << "now : " << idx << " - val : " << t[idx] <<'\n';
            t[idx] += val;
            // cout << "after : " << idx << " - val : " << t[idx] <<'\n';
            return;
        }
        
        if(ul <= l && r <= ur){
            // cout << "update range\n"; 
            t[idx] = val;
            return;
        }
        int m = (l+r)>>1;
        update(idx*2, l, m, ul, ur, val);
        update(idx*2+1, m+1, r, ul, ur, val);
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
            int a,b;
            long long u;
            cin >> a >> b >> u;
            a--;
            b--;
            st.update(1,0,n-1,a,b,u);
        }else{
            int pos;
            cin >> pos;
            pos--;
            cout << st.query(1,0,n-1,pos,0) << '\n';
        }
    }
    return 0;
}
