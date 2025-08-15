#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int mod = 1e9+7;
const int p = 131;


long long substrHash(int l, int r, vector<long long>& power, vector<long long>& hash){
    long long mul = (hash[l]*power[r-l+1])%mod;
    long long res = (hash[r+1]-mul)%mod;
    if (res < 0) res += mod;
    return res;
}

int main(){
    string s;
    cin >> s;
    int n = s.size();

    vector<long long> power(n+1);
    vector<long long> h(n+1);
    vector<int> ans;

    power[0] = 1;
    for(int i=0; i<n; i++){
        power[i+1] = power[i]*p % mod;
        h[i+1] = (h[i]*p%mod+s[i]-'a'+1)%mod;
    }

   
    for(int i=1; i<n; i++){
        long long pre = substrHash(0,i-1,power,h);
        // cout << "pre: "<< pre << '\n';
        long long post = substrHash(n-i,n-1,power,h);
        // cout <<"post: "<< post << '\n';
        if(pre == post){
            ans.push_back(i);
        }
    }
    
    for(int i:ans){
        cout << i << " ";
    }

    return 0;
}
