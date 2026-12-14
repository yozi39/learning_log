// https://codeforces.com/problemset/problem/2013/D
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
LL a[N],pre[N];

void solve(){
    cin>>n;
    pre[0] = 0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1]+a[i];
    }
    
    LL mn=LINF,mx=-LINF;
    for(int l=1;l<=n;l++){
        mn=min(mn,pre[l]/l);
        mx=max(mx,(pre[n]-pre[l-1]+n-l)/(n-l+1));
    }
    cout<<mx-mn<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}