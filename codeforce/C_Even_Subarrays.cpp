// https://codeforces.com/problemset/problem/1731/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N],f[N];

LL mp[4*N];
vector<LL> fi;

void solve(){
    cin>>n;
    fi.clear();
    for(LL i=0;i*i<=2*n;i++) fi.push_back(i*i);
    for(int i=1;i<=n;i++)cin>>a[i];
    fill(f,f+1+n,0);
    for(int i=1;i<=n;i++) f[i] = f[i-1]^a[i];

    fill(mp,mp+4*n+5,0);
    LL cnt = 0;
    mp[0] = 1;
    for (int r = 1; r <= n; r++) {
        for (LL x : fi) cnt += mp[f[r] ^ x];
        mp[f[r]]++;
    }
    cout<<n*(n+1)/2-cnt<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}