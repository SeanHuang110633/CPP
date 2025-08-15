#include <iostream>
#include <vector>
using namespace std;

// avoid overflow
#define int long long

const int mod = 1e9+7;

// defined matrix structure and how the operator* work
struct matrix {
    vector<vector<int>> m;
    friend matrix operator *(matrix a, matrix b){
        matrix c;
        c.m = {{0,0},{0,0}};
        for(int i=0; i<2; i++){
            for(int j=0; j<2; j++){
                for(int k=0; k<2; k++){
                    c.m[i][j] = (c.m[i][j] + (a.m[i][k] * b.m[k][j]) % mod) % mod;
                }
            }
        }
        return c;
    } 
};

// fast pow
matrix fast_pow(matrix m, int n){
    matrix res;
    res.m = {{1,0},{0,1}};
    while(n > 0){
        if(n&1){
            res = res * m;
        }
        m = m*m;
        n/=2;
    }
    return res;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int x[3];
    cin >> x[1] >> x[2];
    int a, b, n;
    cin >> a >> b >> n;
    if(n <=2){
        cout << x[n] << endl;
        return 0;
    }

    // Define transition matrix
    matrix T;
    T.m = {{b,a},{1,0}};
    // Compute T^(n-2)
    matrix ans = fast_pow(T,n-2);

    // Use ans to compute f(n) based on f(2) and f(1)
    cout << (ans.m[0][0]*x[2] % mod + ans.m[0][1]*x[1] % mod) % mod << endl; 
}