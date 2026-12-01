// https://codeforces.com/problemset/problem/1957/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5,MOD = 1e9+7;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
LL cnt = 0;
LL f[N];

void solve(){
    cin>>n>>k;
    cnt = 0;
    for(int i=1;i<=k;i++){
        LL a,b;cin>>a>>b;
        if(a == b)cnt-=1;
        cnt+=2;
    }

    cout<<f[n-cnt]<<qp;
}

int main(){
    ios::sync_with_stdio(false);

    f[0] = 1; f[1] = 1;
    for(int m=2;m<=300000;m++)
        f[m] = (f[m-1] + 2*(m-1)%MOD * f[m-2]) % MOD;

    int t;cin>>t;
    while(t--)solve();
}