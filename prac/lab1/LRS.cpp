#include <bits/stdc++.h>
using namespace std;

#define int long long

const int mod = 1e9 + 7;

struct matrix {
    int m[2][2];
    friend matrix operator *(const matrix& a, const matrix& b){
        matrix c;
        c.m[0][0] = 0;
        c.m[0][1] = 0;
        c.m[1][0] = 0;
        c.m[1][1] = 0;
        for(int i=0; i<2; i++){
            for(int j=0; j<2; j++){
                for(int k=0; k<2; k++){
                    c.m[i][j] = (c.m[i][j] + (a.m[i][k]*b.m[k][j] % mod)) % mod;
                }
            }
        }
        return c;
    }
};

matrix fast_pow(const matrix& m, int n){
    if(n == 1) return m;
    if(n % 2 != 0){
        return m * fast_pow(m,n-1);
    }else {
        matrix temp = fast_pow(m,n>>1);
        return  temp * temp;
    }
}

signed3 main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    // f(1), f(2)
    int arr[3] = {};
    cin >> arr[1] >> arr[2];

    int a,b,n;
    cin >> a >> b >> n;
    if(n <=2){
        cout << arr[n] << endl;
        return 0;
    }

    // transition matrix
    matrix base;
    base.m[0][0] = b;
    base.m[0][1] = a;
    base.m[1][0] = 1;
    base.m[1][1] = 0;

    // get final transition matrix
    matrix tm = fast_pow(base, n-2);

    int ans = ((tm.m[0][0] * arr[2]) % mod + (tm.m[0][1] * arr[1]) % mod) % mod;
    cout << ans << '\n';

    return 0;
}