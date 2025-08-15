#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
using namespace std;
using int64 = long long;

const int p = 269;
const int mod = 1e9+7;
vector<int64> power;
vector<int64> hs;

bool check(vector<int>& n, vector<int>& h){
    for(int i=0; i<n.size(); i++){
        if(n[i] != h[i]) return false;
    }
    return true;
}

int64 getHash(int l, int r){
    if(l == 0) return hs[r];
    int64 res = (hs[r] - hs[l-1]*power[r-l+1])%mod;
    if(res < 0) res += mod;
    return res;
}

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    string needle, hay;
    cin >> needle >> hay;
    int len1 = needle.size();
    int len2 = hay.size();

    vector<int> needle_count(26);
    vector<int> hay_count(26);

    for(int i=0; i<len1; i++){
        needle_count[needle[i]-'a']++;
    }
    for(int i=0; i<len1; i++){
        hay_count[hay[i]-'a']++;
    }

    power.resize(len2);
    hs.resize(len2);

    power[0] = 1;
    for(int i=1; i<len2; i++){
        power[i] = power[i-1] * p % mod;
    }
    hs[0] = hay[0]-'a' + 1;
    for(int i=1; i<len2; i++){
        hs[i] = (hs[i-1] * p % mod + hay[i]-'a'+1) % mod;
    }

    unordered_set<int64> um;
    int count = 0;

    int l = 0;
    int r = len1-1;
    while(r != len2){
        bool same = check(needle_count, hay_count);
        
        if(same){
            int64 cur = getHash(l,r);
            um.insert(cur);
        }
        int getOut = hay[l]-'a';
        if(r == len2-1) break;
        int comeIn = hay[r+1]-'a';
        hay_count[getOut]--;
        hay_count[comeIn]++;
        l++;
        r++;
    }

    cout << um.size() << '\n';

    return 0;
}