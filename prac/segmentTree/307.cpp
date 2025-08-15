#include <iostream>
#include <vector>
using namespace std;

class NumArray {
public:
    NumArray(vector<int>& nums) {
        n = nums.size();
        tree.resize(n*4);
        build(nums,1,0,n-1);
    }
    
    void update(int index, int val) {
        
        doUpdate(1, 0, n-1, index, val);
    }
    
    int sumRange(int left, int right) {
        return doSumRange(1,0,n-1,left,right);
    }

    void show(){
        for(int i : tree) cout << i << " ";
    }
private:
    int n;
    vector<int> tree;

    
    void doUpdate(int t_index, int l, int r, int index, int val){
        if(l == r){
            tree[t_index] = val;
            return;
        } 
        int m = (l+r)>>1;
        if(index <= m) doUpdate(t_index*2, l, m, index, val);
        else doUpdate(t_index*2+1, m+1, r, index, val);
        tree[t_index] = tree[t_index*2]+tree[t_index*2+1];
    }

    int doSumRange(int t_index, int l, int r, int ql, int qr){
        if(r < ql || l > qr) return 0;
        if(ql <= l && r <= qr) return tree[t_index];
        int m = (l+r) >> 1;
        return doSumRange(t_index*2, l, m, ql, qr) + doSumRange(t_index*2+1, m+1, r, ql, qr);
    }

    void build(const vector<int>& arr, int idx, int l, int r){
        if(l == r){
            tree[idx] = arr[l];
            return;
        }  
        int m = (l+r) >> 1;
        build(arr, idx*2, l, m);
        build(arr, idx*2+1, m+1, r);
        tree[idx] = tree[idx*2] + tree[idx*2+1];
    }

    
};


int main(){

    vector<int> arr = {1,3,5};

    NumArray a(arr);

    a.show();

    cout << endl;

    cout <<" range : "<< a.sumRange(0,2) << '\n';

    a.update(1,2);

    a.show();

    cout << endl;

    cout <<" range : "<< a.sumRange(0,2) << '\n';

    return 0;

}