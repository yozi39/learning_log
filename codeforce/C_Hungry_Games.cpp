// https://codeforces.com/problemset/problem/1994/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,x;
LL a[N],pre[N];
LL dp[N];

void solve(){
    cin>>n>>x;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i] = pre[i-1]+a[i];
    }

    dp[n+1] = dp[n+2] = 0;
    for(int l=n;l>=1;l--){
        LL r = upper_bound(pre+l, pre+n+1, pre[l-1]+x) - pre;
        dp[l] = (r-l) + dp[r+1];
    }
    LL ret = 0;
    for(int i=1;i<=n;i++)ret+=dp[i];
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}