#include <bits/stdc++.h>
using namespace std;

int main(){

    

    int n ,q;
    cin >> n >> q;

    vector<vector<int>> v(n,vector<int>(n,0));

    vector<int> row(n);
    vector<int> col(n);

    while(q--){
        int r,c;
        cin >> r >> c;

        row[r-1] ^= 1;
        col[c-1] ^= 1;
    }


    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            cout << (row[i] ^ col[j]) << " ";
        }
        cout << '\n';
    }

    return 0;
}