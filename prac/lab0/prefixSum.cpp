#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int n, q;
    cin >> n >> q;

    vector<int> arr(n);
    vector<long long> record = {0};

    long long sum = 0;
    for(int i=0; i<n ;i++){
        cin >> arr[i];
        sum += arr[i];
        // create prefix sum
        record.push_back(sum);
    }

    while(q--){
        int l,r;
        cin >> l >> r;
        cout << record[r] - record[l-1] << "\n";
    }

    return 0;

}