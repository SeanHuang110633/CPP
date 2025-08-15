#include <iostream>
#include <vector>
#include <map>
#include <string>

using namespace std;
using int64  = long long;

const int p = 998244353;
const int mod = 1e9+7;

vector<int64> power;
vector<int64> hashes;

int64 getSub(int l, int r){
    if(l == 0) return hashes[r];
    int64 res = (hashes[r]-hashes[l-1]*power[r-l+1])%mod;
    if(res<0) res+=mod;
    return res;
}

int main(){
    string s;
    cin >> s;
    int k;
    cin >> k;
    int slen = s.size();

    // deal with patterns
    map<int, vector<pair<int64,int>>> pats;
    for(int i=0; i<k; i++){
        string pat;
        cin >> pat;
        int64 ph  = 0;
        int len = pat.size();
        for(char c : pat){
            ph = (ph*p%mod+c-'a'+1)%mod;
        }
        pats[len].push_back({ph,i});
    }

    // power and hashes
    power.resize(slen);
    hashes.resize(slen);
    power[0] = 1;
    hashes[0] = s[0]-'a'+1;
    for(int i=1; i<slen ; i++){
        power[i] = power[i-1]*p % mod;
        hashes[i] = (hashes[i-1]*p%mod+s[i]-'a'+1)%mod;
    }


    vector<int> ans(k);

    for(auto& kv : pats){
        int len = kv.first;
        vector<pair<int64, int>> arr = kv.second;
        map<int64,vector<int>> mp;
        for(auto& e : arr){
            mp[e.first].push_back(e.second);
        }

        int l = 0;
        int r = len-1;
        while(r < slen){
            int64 cur  = getSub(l,r);
            if(mp.count(cur)){
                for(int idx : mp[cur]){
                    ans[idx]++;
                }
            }
            l++;
            r++;
        }
    }

    for(int i=0; i<k; i++) cout << ans[i] << '\n';

    return 0;
}

