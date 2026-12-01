// https://codeforces.com/problemset/problem/2029/C
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 3e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n;
LL a[N],dp[N];

LL upd(LL x,LL v){ return x + (x<=v? (x<v):-1);}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];

    dp[0] = 0;
    for(int i=1;i<=n;i++) dp[i] = upd(dp[i-1],a[i]);

    LL pm = -LINF, g = -LINF;
    for(int i=1;i<=n;i++){                    // 每一圈：处理第 i 场
        pm = max(pm, dp[i-1]);                // 第 i 场之前的最高点
        if(g!=-LINF) g = upd(g,a[i]);         // ① 已经跳完的最好方案，照常打第 i 场
        g = max(g, pm);                       // ② 跳过那段正好在第 i 场结束
    }
    cout<<g<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}