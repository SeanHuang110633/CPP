#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;

struct segT{
    vector<vector<long long>> t;
    int n;
    segT(int size) : t(size*4), n(size) {}

    void build(int idx, int l, int r, const vector<long long>& arr){
        if(l == r){
            t[idx] = {arr[l]};
            return;
        }
        int m = (l+r) >> 1;
        build(idx*2, l, m, arr);
        build(idx*2+1, m+1, r, arr);
        vector<long long> left = t[idx*2];
        vector<long long> right = t[idx*2+1];
        t[idx].resize(left.size()+right.size());
        merge(left.begin(), left.end(), right.begin(), right.end(),t[idx].begin());
    }

    long long query(int idx, int l, int r, int low, int up){
        if(l == r) {
            // cout << "to the bottom\n";
            long long cur = t[idx][0];
            if(cur<low || up<cur){
                // cout << "miss !! range is " << low << " and " <<up << " but now is " << cur << '\n';
                return 0;
            }else{
                // cout << "bingo !! range is " << low << " and " <<up <<" and now is " << cur << '\n';
                return 1;
            }
        }
        long long cur_low = *t[idx].begin();
        long long cur_up = *(t[idx].end()-1);
        if(cur_up<low || up<cur_low) return  0;
        // cout << "cur_low : " << cur_low <<'\n';
        // cout << "cur_up : " << cur_up <<'\n';
        if(low <= cur_low && cur_up <= up) {
            long long count_in_node = upper_bound(t[idx].begin(), t[idx].end(), up)
              - lower_bound(t[idx].begin(), t[idx].end(), low);
            return count_in_node;
        }
        int m = (l+r) >> 1;
        long long left = query(idx*2, l, m, low,up);
        long long right = query(idx*2+1, m+1, r,low,up);
        return left + right;
    }

    void update(int idx, int l, int r, int pos, long long val){
        if(l == r){
            t[idx][0] = val;
            return;
        }
        int m = (l+r)>>1;
        if(pos <= m) update(idx*2, l, m, pos, val);
        else update(idx*2+1, m+1, r, pos, val);
        vector<long long> left = t[idx*2];
        vector<long long> right = t[idx*2+1];
        merge(left.begin(), left.end(), right.begin(), right.end(),t[idx].begin());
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
        char op;
        cin >> op;
        if(op == '!'){
            int pos;
            long long val;
            cin >> pos >> val;
            pos--;
            st.update(1,0,n-1,pos,val);
        }else{
            int a,b;
            cin >> a >>b;
            cout <<st.query(1,0,n-1,a,b) << '\n';
        }
    }
    return 0;
}
