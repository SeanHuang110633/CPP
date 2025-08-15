#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using uint = unsigned int;
using ll = long long;

const uint MOD1 = 1000000007u;
const uint MOD2 = 1000000009u;
const uint BASE = 911382323u % 1000000000u + 131; // 隨機化一點的 base

// compute prefix hashes and powers for both mods
void build_hashes(const string &s, vector<uint> &h1, vector<uint> &h2, vector<uint> &p1, vector<uint> &p2) {
    int n = s.size();
    h1.assign(n+1, 0);
    h2.assign(n+1, 0);
    p1.assign(n+1, 1);
    p2.assign(n+1, 1);
    for (int i = 1; i <= n; ++i) {
        uint c = (uint)(s[i-1] - 'a' + 1);
        h1[i] = ( ( (uint64_t)h1[i-1] * BASE ) + c ) % MOD1;
        h2[i] = ( ( (uint64_t)h2[i-1] * BASE ) + c ) % MOD2;
        p1[i] = ( (uint64_t)p1[i-1] * BASE ) % MOD1;
        p2[i] = ( (uint64_t)p2[i-1] * BASE ) % MOD2;
    }
}

// get pair-hash for substring [l, r] (0-indexed)
inline ull get_pair_hash(const vector<uint> &h1, const vector<uint> &h2, 
                         const vector<uint> &p1, const vector<uint> &p2,
                         int l, int r) {
    // use prefix arrays with 1-based indexing
    uint x1 = h1[r+1];
    uint x2 = h2[r+1];
    uint y1 = (uint)(( (uint64_t)h1[l] * p1[r-l+1] ) % MOD1);
    uint y2 = (uint)(( (uint64_t)h2[l] * p2[r-l+1] ) % MOD2);
    uint res1 = x1 >= y1 ? x1 - y1 : x1 + MOD1 - y1;
    uint res2 = x2 >= y2 ? x2 - y2 : x2 + MOD2 - y2;
    // combine two 32-bit into one 64-bit key
    return ( (ull)res1 << 32 ) | (ull)res2;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int k; cin >> k;
    vector<string> pats(k);
    int maxLen = 0;
    for (int i = 0; i < k; ++i) {
        cin >> pats[i];
        if ((int)pats[i].size() > maxLen) maxLen = pats[i].size();
    }
    int n = s.size();
    if (maxLen > n) maxLen = n; // 長度超過主字串的可以忽略（不會出現）

    // group patterns by length: for each length L, map hash -> list of pattern indices
    vector< unordered_map<ull, vector<int>> > byLen(maxLen+1);
    for (int i = 0; i < k; ++i) {
        int L = pats[i].size();
        if (L > n) continue; // 不可能出現
        // compute hash of pattern
        vector<uint> ph1(L+1,0), ph2(L+1,0), pp1(L+1,1), pp2(L+1,1);
        // we can compute hash quickly inline:
        uint hh1 = 0, hh2 = 0;
        for (char ch : pats[i]) {
            uint c = (uint)(ch - 'a' + 1);
            hh1 = ( ( (uint64_t)hh1 * BASE ) + c ) % MOD1;
            hh2 = ( ( (uint64_t)hh2 * BASE ) + c ) % MOD2;
        }
        ull key = ( (ull)hh1 << 32 ) | (ull)hh2;
        // reserve small to reduce rehashing
        if (byLen[L].bucket_count() == 0) byLen[L].reserve(64);
        byLen[L][key].push_back(i);
    }

    // precompute text prefix-hashes and powers once
    vector<uint> h1, h2, p1, p2;
    build_hashes(s, h1, h2, p1, p2);

    vector<long long> ans(k, 0);

    // count distinct lengths (for optional diagnostics)
    int distinct_lengths = 0;
    for (int L = 1; L <= maxLen; ++L) if (!byLen[L].empty()) ++distinct_lengths;

    // iterate lengths that have patterns
    for (int L = 1; L <= maxLen; ++L) {
        if (byLen[L].empty()) continue;
        // iterate all substrings of length L
        int limit = n - L + 1;
        for (int st = 0; st < limit; ++st) {
            ull key = get_pair_hash(h1,h2,p1,p2, st, st+L-1);
            auto it = byLen[L].find(key);
            if (it != byLen[L].end()) {
                // 對每個 pattern index +1 （修正你原來的 bug）
                for (int idx : it->second) ans[idx] += 1;
            }
        }
    }

    // output
    for (int i = 0; i < k; ++i) cout << ans[i] << '\n';
    return 0;
}
