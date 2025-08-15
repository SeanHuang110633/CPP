#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;
using int64  = long long;
const int p = 269;
const int mod = 1e9+7;
vector<int64> power;
vector<int64> hs;

int64 getSub(int l, int r){
    if(l == 0) return hs[r];
    int64 res = (hs[r]-hs[l-1]*power[r-l+1]%mod)%mod;
    if(res < 0) res += mod;
    return res;
}

int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    string n;
    int k;
    cin >> n >> k;
    int ln = n.size();

    // initialize 
    power.resize(ln);
    hs.resize(ln);
    power[0] = 1;
    for(int i=1; i<ln; i++){
        power[i] = power[i-1]*p%mod;
    }
    hs[0] = n[0]-'a'+1;
    for(int i=1; i<ln; i++){
        hs[i] = (hs[i-1]*p%mod + n[i]-'a'+1)%mod;
    }

    // patterns hash
    map<int, vector<pair<int64, int>>> pats;
    for(int i=0; i<k; i++){
        string pat;
        cin >> pat;
        int64 ph = 0;
        for(char c : pat){
            ph = (ph * p % mod + c-'a'+1)%mod;
        }
        pats[pat.size()].push_back({ph,i});   
    }

    cout << "========= pats ========== " << '\n';
    for(auto& ab : pats){
        cout << "length : " << ab.first << '\n'; 
        for(auto& hs : ab.second){
            cout << "hash value : " << hs.first << " ; idx : " << hs.second << '\n';
        }
    } 
    cout <<  '\n';

    vector<int> ans(k,-1);

    for(auto& kv : pats){
        int k = kv.first;
        vector<pair<int64,int>> v = kv.second;
        cout << "======= deal with length : "  << k << " ===========\n";
        cout << "======= map ===========\n";
        map<int64, vector<int>> mp;
        for(pair<int64, int>& p : v){
            mp[p.first].push_back(p.second);
        }

        for(auto& x : mp){
            int64 k = x.first;
            vector<int> v = x.second;
            cout << "hash : " << k << '\n';
            cout << "index : ";
            for(int i : v){
                cout << i << " ";
            }
            cout <<'\n';
        }

        int l=0;
        int r= k-1;
        while(r<ln && mp.size() > 0){
            cout << "===============================\n";
            cout << "substr : " << n.substr(l,k) << '\n';
            int64 cur = getSub(l,r);
            cout << "substr hash : " << cur << '\n';
            if(mp.count(cur) != 0){
                cout << "match!!!!!!!\n";
                for(int idx : mp[cur]){
                    ans[idx] = l+1;
                }
                auto it = mp.find(cur);
                mp.erase(it);
            }else{
                cout << "miss #@#@#$!$&(^^)!" << '\n';
            }
            l++;
            r++;
        }
    }
    
    for(int i : ans) cout << i << '\n';

    return 0;
}

