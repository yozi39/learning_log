// Tarjan 求桥：low[v] > dfn[u] 则 u-v 是桥
// 本版按父亲点跳过，有重边时要改成按边号跳过
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e4 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;
vector<LL> edge[N];

LL dfn[N],low[N],idx;
bool st[N];
vector<PLL> bridge;
void dfs(LL u,LL fa){
    dfn[u] = low[u] = ++idx;
    st[u] = 1;

    for(auto v:edge[u]){
        if(v == fa)continue;
        if(st[v]){
            low[u] = min(low[u],dfn[v]);       // 取 dfn[v]
            continue;
        }

        dfs(v,u);
        low[u] = min(low[u],low[v]);            // 孩子能爬到的，我也能
        if(low[v]>dfn[u]) bridge.push_back({min(u,v),max(u,v)}); // 改：小号在前
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;
    for(int i=1;i<=m;i++){
        LL u,v;cin>>u>>v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }

    for(int i=1;i<=n;i++)if(!st[i])dfs(i,0);   // 图可能不连通

    sort(bridge.begin(),bridge.end());

    for(auto v:bridge){
        cout<<v.first<<' '<<v.second<<qp;
    }
}