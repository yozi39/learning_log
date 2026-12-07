// https://codeforces.com/contest/2285/problem/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5,MOD = 1e9+7;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N];
map<LL,LL> mp;

LL qpow(LL a,LL b){
    LL ret = 1;
    while(b){
        if(1&b)ret = ret*a%MOD;
        b >>= 1;
        a = a*a%MOD;
    }
    return ret%MOD;
}

void solve(){
    cin>>n;
    mp.clear();
    LL mx = 0,lim = 1;

    for(int i=1;i<=n;i++){
        cin>>a[i];
        mx = max(mx,a[i]);

        mp[a[i]]++;
        if(mp[a[i]]>1){
            lim = max(lim,a[i]);
        }
    }

    sort(a+1,a+n+1);

    LL ret = 0;
    for(LL i=lim;i<=mx;){
        auto pos = lower_bound(a+1,a+n+1,i);
        int cnt = (a+n+1)-pos;

        if(*pos==i){
            cnt -= mp[i];
            ret = (ret+qpow(i,cnt))%MOD;
            i++;
        } else {
            LL r = *pos-1;
            LL add = (qpow(r,cnt)-qpow(i-1,cnt)+MOD)%MOD;
            ret = (ret+add)%MOD;
            i = r+1;
        }
    }

    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}