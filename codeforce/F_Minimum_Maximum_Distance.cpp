// https://codeforces.com/problemset/problem/1881/F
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
LL a[N],mk[N];
vector<LL> edge[N];

LL ret,f[N];
void dfs(int x,int fa){
    f[x] = mk[x] ? 0 : -1e9;  
    for(auto y:edge[x]){
        if(y==fa)continue;
        dfs(y,x);

        ret = max(ret,f[x]+f[y]+1);
        f[x] = max(f[x],f[y]+1);
    }
}

void solve(){
    cin>>n>>k;
    ret = 0;
    memset(mk,0,sizeof mk);
    for(int i=1;i<=n;i++)edge[i].clear();
    for(int i=1;i<=k;i++){
        cin>>a[i];
        mk[a[i]] = 1;
    }
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }

    dfs(1,0);
    
    cout<<(ret+1)/2<<qp;
}

int main(){
    ios::sync_with_stdio(false);
    int t;cin>>t;
    while(t--)solve();
}