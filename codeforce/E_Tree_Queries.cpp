#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,m;
vector<int> edge[N];
LL sz[N],dfn[N],rnk[N],dep[N],fa[N],top[N],son[N],idx;

void dfs1(int x,int f){
    sz[x] = 1;dep[x] = dep[f] + 1;fa[x] = f;
    for(auto y:edge[x]){
        if(y == f)continue;
        dfs1(y,x);
        sz[x] += sz[y];
        if(sz[y] >= sz[son[x]])son[x] = y;
    }
}

void dfs2(int x,int t){
    dfn[x] = ++idx;rnk[idx] = x;top[x] = t;
    if(son[x])dfs2(son[x],t);
    for(auto y:edge[x]){
        if(y == fa[x] || y == son[x])continue;
        dfs2(y,y);
    }
}

int main(){
    cin>>n>>m;
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }

    dfs1(1,0);
    dfs2(1,1);
    
    int k;vector<int> v;
    while(m--){
        int k;cin>>k;
        vector<int> v(k);          // 这次询问的 k 个点
        int deep = 1;              // 换成父亲以后，最深的那个点
        for(auto &x:v){
            cin>>x;
            if(x != 1) x = fa[x];  // 换成父亲；根没有父亲，保持不变
            if(dep[x] > dep[deep]) deep = x;
        }
        bool ok = true;
        for(auto x:v){
            // x 是 deep 的祖先：deep 落在 x 的子树对应的 dfn 区间里
            if(!(dfn[x] <= dfn[deep] && dfn[deep] <= dfn[x]+sz[x]-1)) ok = false;
        }
        cout<<(ok?"YES":"NO")<<qp;
    }
}