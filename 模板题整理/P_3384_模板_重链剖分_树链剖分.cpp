#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PLL;
typedef pair<int,int> PII;

#define qp '\n'
#define lc p<<1
#define rc p<<1|1

const LL N = 2e5 + 5;
const LL LINF = 0x3f3f3f3f3f3f3f3f;
const int INF = 0x3f3f3f3f;

int n,m,r,MOD;
LL a[N];
vector<int> edge[N];
LL dep[N],fa[N],sz[N],dfn[N],rnk[N],idx,son[N],top[N];
struct node{
    int l,r;
    LL sum,add;
}tr[N<<2];

void dfs1(int x,int f){
    fa[x] = f;dep[x] = dep[f]+1;sz[x] = 1;
    for(auto y:edge[x]){
        if(y==f)continue;
        dfs1(y,x);
        sz[x] += sz[y];
        if(sz[y]>sz[son[x]])son[x] = y;
    }
}

void dfs2(int x,int t){
    top[x] = t;dfn[x] = ++idx;rnk[idx] = x;
    if(son[x])dfs2(son[x],t);
    for(auto y:edge[x]){
        if(y == fa[x] || y == son[x])continue;
        dfs2(y,y);
    }
}

void pushup(int p){
    tr[p].sum=(tr[lc].sum+tr[rc].sum)%MOD;
}

void build(int p,int l,int r){
    tr[p]={l,r,a[rnk[l]]%MOD,0};
    if(l == r)return;

    int mid = (l+r)>>1;
    build(lc,l,mid);
    build(rc,mid+1,r);
    pushup(p);
}

void lazy(int p,LL k){
    tr[p].sum=(tr[p].sum+k*(tr[p].r-tr[p].l+1))%MOD;
    tr[p].add=(tr[p].add+k)%MOD;
}

void pushdown(int p){
    if(tr[p].add){
        LL add = tr[p].add;
        lazy(lc,add);
        lazy(rc,add);
        tr[p].add = 0;
    }
}

void modify(int p,int x,int y,LL k){
    int l = tr[p].l,r = tr[p].r;
    if(x<=l && y>=r){
        lazy(p,k);
        return;
    }

    pushdown(p);
    int mid = (l+r)>>1;
    if(x<=mid)modify(lc,x,y,k);
    if(y>mid)modify(rc,x,y,k);
    pushup(p);
}

LL query(int p,int x,int y){
    int l = tr[p].l,r = tr[p].r;
    if(x<=l && y>=r){
        return tr[p].sum;
    }

    pushdown(p);
    LL sum = 0;
    int mid = (l+r)>>1;
    if(x<=mid)sum += query(lc,x,y);
    if(y>mid)sum += query(rc,x,y);
    return sum%MOD;
}

void modify_path(int x,int y,LL k){
    while (top[x] != top[y]){
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        modify(1,dfn[top[x]],dfn[x],k);
        x = fa[top[x]];
    }
    if(dep[x]>dep[y])swap(x,y);
    modify(1,dfn[x],dfn[y],k);
    //return x   LCA
}

void modify_tree(int x,LL k){
    int l = dfn[x],r = dfn[x]+sz[x]-1;
    modify(1,l,r,k);
}

LL query_path(int x,int y){
    LL sum = 0;
    while(top[x] != top[y]){
        if(dep[top[x]] < dep[top[y]])swap(x,y);
        sum += query(1,dfn[top[x]],dfn[x]);
        x = fa[top[x]];
    }
    if(dep[x] > dep[y])swap(x,y);
    sum += query(1,dfn[x],dfn[y]);
    return sum%MOD;
}

LL query_tree(int x){
    int l = dfn[x],r = dfn[x]+sz[x]-1;
    return query(1,l,r);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m>>r>>MOD;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<n;i++){
        int a,b;cin>>a>>b;
        edge[a].push_back(b);edge[b].push_back(a);
    }

    dfs1(r,0);
    dfs2(r,r);
    build(1,1,n);

    int op,x,y,z;
    while(m--){
        cin>>op>>x;
        switch(op){
            case 1:
                cin>>y>>z;
                modify_path(x,y,z);
                break;
            case 2:
                cin>>y;
                cout<<query_path(x,y)<<qp;
                break;
            case 3:
                cin>>z;
                modify_tree(x,z);
                break;
            case 4:
                cout<<query_tree(x)<<qp;
                break;
        }
    }
}