// https://codeforces.com/problemset/problem/1941/D
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 1e3 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m,x;
struct node{
    char c;
    LL r;
}a[N];
bool dp[N][N];

LL go(LL p,LL d){ return ((p-1+d)%n+n)%n+1; }

void solve(){
    cin>>n>>m>>x;
    for(int i=1;i<=m;i++)cin>>a[i].r>>a[i].c;

    for(int i=0;i<=m;i++) for(int j=1;j<=n;j++) dp[j][i]=0;
    dp[x][0] = 1;
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            if(a[i].c!='1')dp[j][i] = dp[j][i] || dp[go(j,-a[i].r)][i-1];
            if(a[i].c!='0')dp[j][i] = dp[j][i] || dp[go(j, a[i].r)][i-1];
        }
    }
    
    vector<int> ans;
    for(int j=1;j<=n;j++) if(dp[j][m]) ans.push_back(j);
    cout<<ans.size()<<qp;
    for(auto v:ans) cout<<v<<' ';
    cout<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}