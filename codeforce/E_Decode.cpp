// https://codeforces.com/problemset/problem/1996/E
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5,MOD = 1e9+7;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL cnt[N],b[N];

void solve(){
    string s;
    LL n;
    cin>>s;
    n = s.size();
    s = " "+s;

    cnt[0] = 0;
    b[0] = 0;
    for(int i=1;i<s.size();i++){
        cnt[i] = cnt[i-1]+(s[i]=='1');
        b[i] = 2*cnt[i]-i;
    }

    unordered_map<LL,LL> mp;
    mp[b[0]] = 1;
    LL ret = 0;
    for(int i=1;i<s.size();i++){
        if(mp.count(b[i])){
            ret = (ret + mp[b[i]]%MOD*(n-i+1))%MOD;
        }
        mp[b[i]] = (mp[b[i]] + i+1)%MOD;
    }

    cout<<ret%MOD<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}