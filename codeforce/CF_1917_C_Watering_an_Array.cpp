// https://www.luogu.com.cn/problem/CF1917C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e6 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k,d;
LL a[N],v[N];

void solve(){
    cin>>n>>k>>d;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=k;i++)cin>>v[i];

    LL ret = 0;
    for(int t=0; t<=min(2*n, d-1); t++){
        LL cnt = 0;
        for(int j=1;j<=n;j++) if(a[j]==j) cnt++;
        ret = max(ret, cnt + (d - t - 1) / 2);

        int len = v[t % k + 1];
        for(int j=1;j<=len;j++) a[j]++;
    }

    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}