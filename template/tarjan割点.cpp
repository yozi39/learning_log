// https://www.luogu.com.cn/problem/P3388
#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

LL n,m;

LL dfn[N],low[N],idx;
bool st[N],cut[N];
vector<LL> edge[N];
void dfs(LL u,LL fa){
    dfn[u] = low[u] = ++idx;
    st[u] = 1;
    LL child = 0;                                // 数 u 在 DFS 树里的孩子
    for(auto v:edge[u]){
        if(v == fa)continue;
        if(st[v]){
            low[u] = min(low[u],dfn[v]);         // 返祖边：和求桥一样
            continue;
        }
        dfs(v,u);
        child++;
        low[u] = min(low[u],low[v]);             // 和求桥一样
        if(fa!=0 && low[v]>=dfn[u]) cut[u] = 1;  // 非根：孩子最多爬回 u → 割点
    }
    if(fa==0 && child>=2) cut[u] = 1;            // 根：两个以上孩子才是割点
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

    for(int i=1;i<=n;i++)if(!st[i])dfs(i,0);

    LL cnt = 0;
    for(int i=1;i<=n;i++)if(cut[i])cnt++;
    cout<<cnt<<qp;
    for(int i=1;i<=n;i++)if(cut[i])cout<<i<<' ';
    cout<<qp;
}