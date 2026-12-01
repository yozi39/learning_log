// https://codeforces.com/problemset/problem/1851/e
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,k;
LL c[N],p[N];
vector<LL> need[N];
bool st[N];
LL dp[N];   // 获得药水 i 最少要多少钱

LL dfs(int i){
    if(st[i]) return dp[i];

    st[i] = true;
    dp[i] = c[i];
    if(!need[i].empty()){
        LL s = 0;
        for(auto e : need[i]) s += dfs(e);
        dp[i] = min(dp[i], s);
    }
    return dp[i];
}

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){cin>>c[i]; need[i].clear(); st[i] = false;}
    for(int i=1;i<=k;i++){cin>>p[i]; c[p[i]] = 0;}

    for(int i=1;i<=n;i++){
        int m;cin>>m;
        for(int j=1;j<=m;j++){int e;cin>>e; need[i].push_back(e);}
    }

    for(int i=1;i<=n;i++) cout<<dfs(i)<<' ';
    cout<<'\n';
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
}