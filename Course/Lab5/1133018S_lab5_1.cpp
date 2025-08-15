#include <iostream>
#include <string>
#include <vector>
using namespace std;


struct hashedString {
    int len;
    long long hash;
};


const int MAX = 5005;
const int mod = 1e9 + 7;
const int p = 131;

vector<hashedString> strs;
vector<long long> power(MAX);


long long doHash(const string& s){
    long long res = 0;
    int len = s.size();
    for(int i=0; i<len; i++){
        long long temp = (s[i]-'a' + 1)*power[len-1-i] % mod;
        res = (res + temp) % mod;
    } 
    return res;
}


int main(){
    ios :: sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    power[0] = 1;
    for(int i=1;i<MAX;i++){
        power[i] = power[i-1]*p % mod;
    }


    while(n--){
        string s;
        cin >> s;
        hashedString hs;
        hs.len = s.size();
        hs.hash = doHash(s);
        strs.push_back(hs);
    }

    while(q--){
        char op;
        int si, sj;
        cin >> op >> si >> sj; 
        si--;
        sj--;
        if(op=='E'){
            if(strs[si].hash == strs[sj].hash){
                cout << 'Y' << '\n';
            }else{
                cout << 'N' << '\n';
            }
        }else if(op=='C'){
            long long t = ((strs[si].hash*power[strs[sj].len])%mod + strs[sj].hash)%mod;
            strs[si].hash = t;
            strs[si].len = strs[si].len + strs[sj].len;
        }
    }
    

    return 0;
}