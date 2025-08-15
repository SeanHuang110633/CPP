#include <bits/stdc++.h>

using namespace std;



int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    int t;
    cin >> t;

    vector<int> row_record(n);
    vector<int> col_record(n);

    while(t--){
        int row, col;
        cin >> row >> col;

        // 紀錄每行每列的click次數
        row_record[row-1]++;
        col_record[col-1]++;
    }

    // 根據row_record建立martix
    vector<vector<int>> matrix;
    for (int i = 0; i < n; i++) {
        vector<int> rows(n);
        if (row_record[i] & 1) {
            fill(rows.begin(), rows.end(), 1);
        } else {
            fill(rows.begin(), rows.end(), 0);
        }
        matrix.push_back(rows);
    }

    // 根據col_record修改並打印
    for(int i =0; i<n; i++){
        for(int j =0; j<n; j++){
            if(col_record[j]&1){
                matrix[i][j] = matrix[i][j] == 1 ? 0 : 1;
                cout << matrix[i][j] << " ";
            }else{
                cout << matrix[i][j] << " ";
            }
        }
        cout << '\n'; 
    }

    return 0;
}