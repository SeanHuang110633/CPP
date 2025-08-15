# include <iostream>
using namespace std;

const int MAXN = 100005;

// define the array and initialize all elements as 0
int arr[MAXN] = {};
// define the prefix sum array and initialize all elements as 0
long long prefix_sum[MAXN] = {};

int main() {
    int n, q;
    cin >> n >> q;

    // initialize arr and prefix_sum
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        prefix_sum[i] = prefix_sum[i - 1] + arr[i];
    }

    // do queries
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << prefix_sum[r] - prefix_sum[l - 1] << endl;
    }

    return 0;
}
