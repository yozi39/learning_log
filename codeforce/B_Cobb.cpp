// https://codeforces.com/problemset/problem/1554/B
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
LL a[N];

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];

    LL origin = n*(n-1);
    LL i = n-1;
    for(;i>0;i--){
        if(origin - i*n > 2*n*k)break;
    }

    LL ret = -LINF;
    for(LL l=max(i,1ll);l<n;l++){
        for(LL r=l+1;r<=n;r++){
            ret = max(ret,(l*r-k*(a[l]|a[r])));
        }
    }

    cout<<ret<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}