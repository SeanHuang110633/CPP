#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n;
    cin >> n;
    
    // 紀錄翻轉
    vector<int> rowClick(n, 0); 
    vector<int> colClick(n, 0); 

    int t;
    cin >> t;
    while(t--){
        int r, c;
        cin >> r >> c;
        rowClick[r - 1] ^= 1;
        colClick[c - 1] ^= 1;
    }

    // 輸出
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            int val = rowClick[i] ^ colClick[j]; 
            cout << val << " " ;
        }
        cout << '\n';
    }

    return 0;
}
