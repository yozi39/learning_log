// https://codeforces.com/problemset/problem/1898/D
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
LL a[N],b[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=n;i++)cin>>b[i];

    LL sum = 0,mxl=-LINF,mnr = LINF;
    for(int i=1;i<=n;i++){
        LL l = min(a[i],b[i]),r = max(a[i],b[i]);
        sum += r-l;
        mxl = max(mxl,l);
        mnr = min(mnr,r);
    }

    cout<<sum + 2*max(0ll,mxl - mnr)<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}