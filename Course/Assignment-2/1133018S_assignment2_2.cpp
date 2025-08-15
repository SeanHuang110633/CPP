#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;
using int64 = long long;

const int mod = 1e9+7;
const int p = 269;

bool match(vector<int>& n, vector<int>& h){
    for(int i=0; i<26; i++){
        if(n[i] != h[i]){
            return false;
        }
    }
    return true;
}

int64 subHash(int l, int r, vector<int64>& power, vector<int64>& hashes){
    int64 res = (hashes[r+1] - hashes[l]*power[r-l+1])%mod;
    if(res < 0) res+=mod;
    return res;
}

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    string n,h;
    cin >> n >> h;

    vector<int> window_n(26);
    vector<int> silde_n(26);
    unordered_set<int64> us;
    
    for(char c : n){
        window_n[c-'a']++;
    }

    
    int l =0;
    int r = n.size()-1;
    for(int i = l;i <= r; i++){
        silde_n[h[i]-'a']++;
    }

    vector<int64> power(h.size()+1);
    vector<int64> hashes(h.size()+1);
    power[0] = 1;
    hashes[0] = 0;
    for(int i=0; i< h.size(); i++){
        power[i+1] = power[i] * p % mod;
        hashes[i+1] = (hashes[i] * p + (h[i]-'a'+1)) % mod;
    }

    while(r < h.size()){
        bool bingo = match(window_n, silde_n);
        if(bingo){
            int64 hashedVal = subHash(l,r,power,hashes);
            us.insert(hashedVal);
        }
        int idx_remove = h[l]-'a';
        if(r == h.size()-1) break;
        int idx_add = h[r+1] - 'a';
        silde_n[idx_remove]--;
        silde_n[idx_add] ++;
        l++;
        r++;
    }

    cout << us.size() << '\n';

    return 0;
}