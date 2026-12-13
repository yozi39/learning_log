// https://codeforces.com/problemset/problem/1826/D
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
LL b[N],pre[N],suf[N];

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>b[i];

    pre[0] = -LINF;
    for(int i=1;i<=n;i++)pre[i] = max(pre[i-1],b[i]+i);     // 前 i 个里 b_l + l 的最大值

    suf[n+1] = -LINF;
    for(int i=n;i>=1;i--)suf[i] = max(suf[i+1],b[i]-i);    // 第 i 个到第 n 个里 b_r - r 的最大值

    LL ret = -LINF;
    for(int m=2;m<=n-1;m++)ret = max(ret,pre[m-1]+b[m]+suf[m+1]);   // 枚举中间那个
    cout<<ret<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}