# include <iostream>
using namespace std;
long long fast(int x, int n){
    long long res = 1;

    while (n > 0) {
        if (n % 2 == 1){
            // 如果 n 是奇數
            res = res * x;
        }
        // 如果 n 是偶數
        x = x * x;          // 將底數平方
        n = n / 2;          // 指數除以 2
        cout << "x for now : " << x << '\n';
        cout << "n for now : " << n << '\n';
        cout << "res for now : " << res << '\n';
    }

    return res;
}

int main(){
    int x = 2;
    int n = 10;
    cout << fast(2,10) << '\n';
}
